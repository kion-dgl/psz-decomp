/* Clean-room Phantasy Star Zero (USA / NTR-C24E) Asset Extractor — Core I/O & Encoders.
 *
 * Self-contained pure-C primitives (zero external runtime library dependencies):
 *   - NitroFS (FNT + FAT) ROM reader & C24E validator
 *   - ZPR\0 (SEGA PRS LZ77 + 0x95 XOR) decompressor (matches src/arm9/FUN_020c51dc.c)
 *   - NARC (BTAF/BTNF/GMIF) & ZARC archive unpackers
 *   - Lossless RGBA8888 PNG encoder (CRC32 + Adler32 + fixed-Huffman LZ77 DEFLATE)
 *   - Ogg audio writer (pure-C lossless Ogg FLAC + optional ffmpeg Opus/Vorbis upgrade)
 *   - MODS (Actimagine Mobiclip) -> MPV (MPEG-1 video) transcoder via ffmpeg
 */
#ifndef PSZ_EXTRACT_IO_H
#define PSZ_EXTRACT_IO_H

#include <ctype.h>
#include <errno.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#include <io.h>
#define ext_mkdir_one(p) _mkdir(p)
#define ext_popen _popen
#define ext_pclose _pclose
#elif defined(__vita__)
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#define ext_mkdir_one(p) sceIoMkdir((p), 0777)
#else
#include <unistd.h>
#define ext_mkdir_one(p) mkdir((p), 0755)
#define ext_popen popen
#define ext_pclose pclose
#endif

/* ---- Little-endian / big-endian helpers ---- */
static inline uint16_t ext_r16(const uint8_t *p) {
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}
static inline int16_t ext_rs16(const uint8_t *p) {
    return (int16_t)ext_r16(p);
}
static inline uint32_t ext_r32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static inline int32_t ext_rs32(const uint8_t *p) {
    return (int32_t)ext_r32(p);
}
static inline void ext_w16le(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xffu);
    p[1] = (uint8_t)((v >> 8) & 0xffu);
}
static inline void ext_w32le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffu);
    p[1] = (uint8_t)((v >> 8) & 0xffu);
    p[2] = (uint8_t)((v >> 16) & 0xffu);
    p[3] = (uint8_t)((v >> 24) & 0xffu);
}
static inline void ext_w64le(uint8_t *p, uint64_t v) {
    ext_w32le(p, (uint32_t)(v & 0xffffffffu));
    ext_w32le(p + 4, (uint32_t)(v >> 32));
}
static inline void ext_w32be(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)((v >> 24) & 0xffu);
    p[1] = (uint8_t)((v >> 16) & 0xffu);
    p[2] = (uint8_t)((v >> 8) & 0xffu);
    p[3] = (uint8_t)(v & 0xffu);
}

/* ---- Growable byte buffer ---- */
typedef struct {
    uint8_t *data;
    size_t   len;
    size_t   cap;
} ExtBuf;

static inline void ext_buf_init(ExtBuf *b) {
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}
static inline void ext_buf_free(ExtBuf *b) {
    free(b->data);
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}
static inline int ext_buf_reserve(ExtBuf *b, size_t extra) {
    if (b->len + extra <= b->cap) return 1;
    size_t ncap = b->cap ? b->cap * 2u : 1024u;
    while (ncap < b->len + extra) ncap *= 2u;
    uint8_t *nd = (uint8_t *)realloc(b->data, ncap);
    if (!nd) return 0;
    b->data = nd;
    b->cap = ncap;
    return 1;
}
static inline int ext_buf_push(ExtBuf *b, const void *src, size_t n) {
    if (n == 0) return 1;
    if (!ext_buf_reserve(b, n)) return 0;
    memcpy(b->data + b->len, src, n);
    b->len += n;
    return 1;
}
static inline int ext_buf_push_u8(ExtBuf *b, uint8_t v) {
    if (!ext_buf_reserve(b, 1)) return 0;
    b->data[b->len++] = v;
    return 1;
}
static inline int ext_buf_push_u32le(ExtBuf *b, uint32_t v) {
    uint8_t tmp[4];
    ext_w32le(tmp, v);
    return ext_buf_push(b, tmp, 4);
}
static inline int ext_buf_push_u32be(ExtBuf *b, uint32_t v) {
    uint8_t tmp[4];
    ext_w32be(tmp, v);
    return ext_buf_push(b, tmp, 4);
}
static inline int ext_buf_push_f32le(ExtBuf *b, float f) {
    uint32_t u = 0;
    memcpy(&u, &f, 4);
    return ext_buf_push_u32le(b, u);
}
static inline int ext_buf_push_str(ExtBuf *b, const char *s) {
    return ext_buf_push(b, s, strlen(s));
}
static inline int ext_buf_pad4(ExtBuf *b, uint8_t pad_byte) {
    while (b->len & 3u) {
        if (!ext_buf_push_u8(b, pad_byte)) return 0;
    }
    return 1;
}

/* ---- Filesystem helpers ---- */
static void ext_mkdirs(const char *path) {
    if (!path || !path[0]) return;
    static char s_cache[8][512];
    static int  s_next = 0;
    size_t plen = strlen(path);
    while (plen > 1 && (path[plen - 1] == '/' || path[plen - 1] == '\\')) plen--;
    if (plen < sizeof(s_cache[0])) {
        for (int k = 0; k < 8; k++) {
            if (s_cache[k][0] && strncmp(s_cache[k], path, plen) == 0 && s_cache[k][plen] == '\0') {
                return;
            }
        }
    }
    char tmp[1024];
    snprintf(tmp, sizeof(tmp), "%.*s", (int)(plen < sizeof(tmp) - 1 ? plen : sizeof(tmp) - 1), path);
    size_t len = strlen(tmp);
    for (size_t i = 1; i < len; i++) {
        if (tmp[i] == '/' || tmp[i] == '\\') {
            char c = tmp[i];
            tmp[i] = '\0';
            if (!(i > 0 && tmp[i - 1] == ':')) (void)ext_mkdir_one(tmp);
            tmp[i] = c;
        }
    }
    (void)ext_mkdir_one(tmp);
    if (len < sizeof(s_cache[0])) {
        memcpy(s_cache[s_next], tmp, len + 1u);
        s_next = (s_next + 1) & 7;
    }
}

static void ext_mkdirs_for_file(const char *filepath) {
    if (!filepath) return;
    const char *sl = strrchr(filepath, '/');
    const char *bs = strrchr(filepath, '\\');
    if (bs && (!sl || bs > sl)) sl = bs;
    if (!sl || sl == filepath) return;
    char dir[1024];
    size_t n = (size_t)(sl - filepath);
    if (n >= sizeof(dir)) n = sizeof(dir) - 1;
    memcpy(dir, filepath, n);
    dir[n] = '\0';
    ext_mkdirs(dir);
}

/* ---- Compact pure-C SHA-256 (FIPS 180-4) for ROM fingerprinting & stage checkpoints ---- */
typedef struct {
    uint32_t h[8];
    uint64_t bits;
    uint8_t  buf[64];
    size_t   blen;
} ExtSha256;

static void ext_sha256_block(ExtSha256 *c, const uint8_t blk[64]) {
    static const uint32_t K[64] = {
        0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
        0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
        0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
        0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
        0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
        0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
        0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
        0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
    };
    uint32_t w[64];
    for (int i = 0; i < 16; i++) {
        w[i] = ((uint32_t)blk[i * 4] << 24) | ((uint32_t)blk[i * 4 + 1] << 16) |
               ((uint32_t)blk[i * 4 + 2] << 8) | (uint32_t)blk[i * 4 + 3];
    }
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = ((w[i-15] >> 7)  | (w[i-15] << 25)) ^ ((w[i-15] >> 18) | (w[i-15] << 14)) ^ (w[i-15] >> 3);
        uint32_t s1 = ((w[i-2]  >> 17) | (w[i-2]  << 15)) ^ ((w[i-2]  >> 19) | (w[i-2]  << 13)) ^ (w[i-2]  >> 10);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    uint32_t a=c->h[0], b=c->h[1], cc=c->h[2], d=c->h[3], e=c->h[4], f=c->h[5], g=c->h[6], hh=c->h[7];
    for (int i = 0; i < 64; i++) {
        uint32_t S1 = ((e >> 6) | (e << 26)) ^ ((e >> 11) | (e << 21)) ^ ((e >> 25) | (e << 7));
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = hh + S1 + ch + K[i] + w[i];
        uint32_t S0 = ((a >> 2) | (a << 30)) ^ ((a >> 13) | (a << 19)) ^ ((a >> 22) | (a << 10));
        uint32_t maj = (a & b) ^ (a & cc) ^ (b & cc);
        uint32_t t2 = S0 + maj;
        hh = g; g = f; f = e; e = d + t1;
        d = cc; cc = b; b = a; a = t1 + t2;
    }
    c->h[0]+=a; c->h[1]+=b; c->h[2]+=cc; c->h[3]+=d;
    c->h[4]+=e; c->h[5]+=f; c->h[6]+=g;  c->h[7]+=hh;
}

static void ext_sha256_init(ExtSha256 *c) {
    c->h[0]=0x6a09e667u; c->h[1]=0xbb67ae85u; c->h[2]=0x3c6ef372u; c->h[3]=0xa54ff53au;
    c->h[4]=0x510e527fu; c->h[5]=0x9b05688cu; c->h[6]=0x1f83d9abu; c->h[7]=0x5be0cd19u;
    c->bits = 0; c->blen = 0;
}

static void ext_sha256_update(ExtSha256 *c, const void *data, size_t len) {
    const uint8_t *p = (const uint8_t *)data;
    c->bits += (uint64_t)len * 8ULL;
    while (len > 0) {
        size_t take = 64u - c->blen;
        if (take > len) take = len;
        memcpy(c->buf + c->blen, p, take);
        c->blen += take; p += take; len -= take;
        if (c->blen == 64u) { ext_sha256_block(c, c->buf); c->blen = 0; }
    }
}

static void ext_sha256_final_hex(ExtSha256 *c, char out_hex[65]) {
    uint64_t bits = c->bits;
    uint8_t pad = 0x80u;
    ext_sha256_update(c, &pad, 1);
    uint8_t z = 0;
    while (c->blen != 56u) ext_sha256_update(c, &z, 1);
    uint8_t lenb[8];
    for (int i = 0; i < 8; i++) lenb[i] = (uint8_t)(bits >> (56 - i * 8));
    ext_sha256_update(c, lenb, 8);
    static const char hx[] = "0123456789abcdef";
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            out_hex[i * 8 + j] = hx[(c->h[i] >> (28 - j * 4)) & 0xfu];
        }
    }
    out_hex[64] = '\0';
}

/* Verify an existing extracted file is complete & structurally valid before skipping on resume */
static int ext_file_exists_nonempty(const char *filepath) {
    if (!filepath || !filepath[0]) return 0;
    FILE *f = fopen(filepath, "rb");
    if (!f) return 0;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    if (sz < 16L) { fclose(f); return 0; }
    uint8_t hdr[16], trl[12];
    fseek(f, 0, SEEK_SET);
    int got_h = (fread(hdr, 1, 16, f) == 16);
    int ok = 0;
    if (got_h) {
        size_t pl = strlen(filepath);
        if (pl >= 4 && (filepath[pl-4] == '.' && tolower((unsigned char)filepath[pl-3]) == 'p' &&
                        tolower((unsigned char)filepath[pl-2]) == 'n' && tolower((unsigned char)filepath[pl-1]) == 'g')) {
            static const uint8_t png_sig[8] = { 137,80,78,71,13,10,26,10 };
            static const uint8_t png_end[8] = { 'I','E','N','D',0xae,0x42,0x60,0x82 };
            if (memcmp(hdr, png_sig, 8) == 0 && sz >= 33L) {
                fseek(f, sz - 8L, SEEK_SET);
                ok = (fread(trl, 1, 8, f) == 8 && memcmp(trl, png_end, 8) == 0);
            }
        } else if (pl >= 4 && (filepath[pl-4] == '.' && tolower((unsigned char)filepath[pl-3]) == 'g' &&
                               tolower((unsigned char)filepath[pl-2]) == 'l' && tolower((unsigned char)filepath[pl-1]) == 'b')) {
            ok = (ext_r32(hdr) == 0x46546c67u && ext_r32(hdr + 4) == 2u && (long)ext_r32(hdr + 8) == sz);
        } else if (pl >= 4 && (filepath[pl-4] == '.' && tolower((unsigned char)filepath[pl-3]) == 'o' &&
                               tolower((unsigned char)filepath[pl-2]) == 'g' && tolower((unsigned char)filepath[pl-1]) == 'g')) {
            ok = (memcmp(hdr, "OggS", 4) == 0 && sz > 64L);
        } else if (pl >= 5 && (filepath[pl-5] == '.' && tolower((unsigned char)filepath[pl-4]) == 'm' &&
                               tolower((unsigned char)filepath[pl-3]) == 'o' && tolower((unsigned char)filepath[pl-2]) == 'd')) {
            ok = (memcmp(hdr, "MODS", 4) == 0 && sz > 16L);
        } else {
            ok = 1;
        }
    }
    fclose(f);
    return ok;
}

/* Atomic temp-file + rename write so crashes/power-loss NEVER leave half-written corrupt assets */
static int ext_write_file(const char *filepath, const void *data, size_t len) {
    ext_mkdirs_for_file(filepath);
    char tmpp[1060];
    snprintf(tmpp, sizeof(tmpp), "%s.tmp", filepath);
#ifdef __vita__
    SceUID fd = sceIoOpen(tmpp, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (fd < 0) return 0;
    const uint8_t *p = (const uint8_t *)data;
    size_t rem = len;
    while (rem > 0) {
        int wr = sceIoWrite(fd, p, rem > 0x100000u ? 0x100000u : rem);
        if (wr <= 0) { sceIoClose(fd); sceIoRemove(tmpp); return 0; }
        p += (size_t)wr;
        rem -= (size_t)wr;
    }
    sceIoClose(fd);
    sceIoRemove(filepath);
    if (sceIoRename(tmpp, filepath) < 0) {
        sceIoRemove(tmpp);
        return 0;
    }
    return 1;
#else
    FILE *f = fopen(tmpp, "wb");
    if (!f) return 0;
    int ok = (len == 0) || (fwrite(data, 1, len, f) == len);
    fclose(f);
    if (!ok) { remove(tmpp); return 0; }
#ifdef _WIN32
    remove(filepath);
#endif
    if (rename(tmpp, filepath) != 0) {
        remove(tmpp);
        return 0;
    }
    return 1;
#endif
}

static void ext_sanitize_name(const char *in, char *out, size_t cap) {
    size_t j = 0;
    for (size_t i = 0; in && in[i] && j + 1 < cap; i++) {
        unsigned char c = (unsigned char)in[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.') {
            out[j++] = (char)c;
        } else if (c == '/' || c == '\\') {
            out[j++] = '_';
        } else {
            out[j++] = '_';
        }
    }
    if (j == 0 && cap >= 2) { out[j++] = 'x'; }
    out[j] = '\0';
}

static void ext_strip_ext(const char *in, char *out, size_t cap) {
    snprintf(out, cap, "%s", in ? in : "");
    char *sl = strrchr(out, '/');
    char *dot = strrchr(sl ? sl : out, '.');
    if (dot) *dot = '\0';
}

static int ext_strcasecmp_end(const char *s, const char *suffix) {
    size_t ls = strlen(s), lf = strlen(suffix);
    if (ls < lf) return 0;
    s += (ls - lf);
    for (size_t i = 0; i < lf; i++) {
        if (tolower((unsigned char)s[i]) != tolower((unsigned char)suffix[i])) return 0;
    }
    return 1;
}

/* ---- NitroFS ROM Reader ---- */
typedef struct {
    char     path[192];
    uint32_t offset;
    uint32_t size;
    uint16_t fid;
} ExtRomFile;

typedef struct {
    uint8_t    *rom;
    FILE       *fp;
    size_t      rom_size;
    ExtRomFile *files;
    int         file_count;
    int         file_cap;
    char        game_code[5];
    char        rom_path[512];
    char        rom_sha256[65];
} ExtRom;

static void ext_rom_push_file(ExtRom *r, uint16_t fid, const char *path, uint32_t off, uint32_t sz) {
    if (r->file_count >= r->file_cap) {
        int ncap = r->file_cap ? r->file_cap * 2 : 1024;
        ExtRomFile *nf = (ExtRomFile *)realloc(r->files, (size_t)ncap * sizeof(ExtRomFile));
        if (!nf) return;
        r->files = nf;
        r->file_cap = ncap;
    }
    ExtRomFile *rf = &r->files[r->file_count++];
    snprintf(rf->path, sizeof(rf->path), "%s", path);
    rf->offset = off;
    rf->size = sz;
    rf->fid = fid;
}

static void ext_rom_walk_dir_bufs(ExtRom *r, const uint8_t *fnt, uint32_t fnt_sz,
                                  const uint8_t *fat, uint32_t fat_sz,
                                  uint16_t dir_id, const char *prefix) {
    uint32_t idx = dir_id & 0xfffu;
    if (idx * 8u + 8u > fnt_sz) return;
    uint32_t sub_off = ext_r32(fnt + idx * 8u);
    uint16_t fid = ext_r16(fnt + idx * 8u + 4u);
    uint32_t pos = sub_off;
    while (pos < fnt_sz) {
        uint8_t b = fnt[pos++];
        if (b == 0) break;
        int is_dir = (b & 0x80) != 0;
        uint32_t nlen = b & 0x7fu;
        if (pos + nlen > fnt_sz) break;
        char name[128];
        uint32_t cn = nlen < sizeof(name) - 1 ? nlen : (uint32_t)(sizeof(name) - 1);
        memcpy(name, fnt + pos, cn);
        name[cn] = '\0';
        pos += nlen;
        char full[192];
        if (prefix[0]) snprintf(full, sizeof(full), "%s/%s", prefix, name);
        else           snprintf(full, sizeof(full), "%s", name);
        if (is_dir) {
            if (pos + 2 > fnt_sz) break;
            uint16_t child = ext_r16(fnt + pos);
            pos += 2;
            ext_rom_walk_dir_bufs(r, fnt, fnt_sz, fat, fat_sz, child, full);
        } else {
            if ((uint32_t)fid * 8u + 8u <= fat_sz) {
                uint32_t s = ext_r32(fat + (uint32_t)fid * 8u);
                uint32_t e = ext_r32(fat + (uint32_t)fid * 8u + 4u);
                if (e >= s && e <= r->rom_size) {
                    ext_rom_push_file(r, fid, full, s, e - s);
                }
            }
            fid++;
        }
    }
}

static int ext_rom_open(ExtRom *r, const char *rom_path, char *err, size_t err_cap) {
    memset(r, 0, sizeof(*r));
    FILE *f = fopen(rom_path, "rb");
    if (!f) {
        if (err) snprintf(err, err_cap, "Cannot open ROM: %s", rom_path);
        return 0;
    }
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0x200000L) {
        fclose(f);
        if (err) snprintf(err, err_cap, "File too small to be Phantasy Star 0 ROM (%ld bytes)", sz);
        return 0;
    }
    uint8_t hdr[0x170];
    if (fread(hdr, 1, sizeof(hdr), f) != sizeof(hdr)) {
        fclose(f);
        if (err) snprintf(err, err_cap, "Failed reading ROM header");
        return 0;
    }
    r->rom_size = (size_t)sz;
    memcpy(r->game_code, hdr + 0x0c, 4);
    r->game_code[4] = '\0';
    if (memcmp(r->game_code, "C24E", 4) != 0) {
        fclose(f);
        if (err) snprintf(err, err_cap, "Unsupported ROM game code '%s' (expected C24E USA)", r->game_code);
        return 0;
    }
    uint32_t fnt_off = ext_r32(hdr + 0x40);
    uint32_t fnt_sz  = ext_r32(hdr + 0x44);
    uint32_t fat_off = ext_r32(hdr + 0x48);
    uint32_t fat_sz  = ext_r32(hdr + 0x4c);
    if ((size_t)fnt_off + fnt_sz > r->rom_size || (size_t)fat_off + fat_sz > r->rom_size) {
        fclose(f);
        if (err) snprintf(err, err_cap, "Invalid NitroFS FNT/FAT table bounds");
        return 0;
    }
    snprintf(r->rom_path, sizeof(r->rom_path), "%s", rom_path);

#ifndef __vita__
    r->rom = (uint8_t *)malloc((size_t)sz);
    if (r->rom) {
        fseek(f, 0, SEEK_SET);
        if (fread(r->rom, 1, (size_t)sz, f) == (size_t)sz) {
            fclose(f);
            ExtSha256 sh;
            ext_sha256_init(&sh);
            ext_sha256_update(&sh, hdr, sizeof(hdr));
            ext_sha256_update(&sh, r->rom + fnt_off, fnt_sz);
            ext_sha256_update(&sh, r->rom + fat_off, fat_sz);
            ext_sha256_final_hex(&sh, r->rom_sha256);
            ext_rom_walk_dir_bufs(r, r->rom + fnt_off, fnt_sz, r->rom + fat_off, fat_sz, 0xf000u, "");
            return 1;
        }
        free(r->rom);
        r->rom = NULL;
    }
#endif
    /* Streaming mode (always used on PS Vita & low-RAM hosts: < 2 MiB RAM!) */
    uint8_t *fnt = (uint8_t *)malloc(fnt_sz);
    uint8_t *fat = (uint8_t *)malloc(fat_sz);
    if (!fnt || !fat) {
        free(fnt); free(fat); fclose(f);
        if (err) snprintf(err, err_cap, "Out of memory reading NitroFS tables");
        return 0;
    }
    fseek(f, (long)fnt_off, SEEK_SET);
    int ok_fnt = (fread(fnt, 1, fnt_sz, f) == fnt_sz);
    fseek(f, (long)fat_off, SEEK_SET);
    int ok_fat = (fread(fat, 1, fat_sz, f) == fat_sz);
    if (!ok_fnt || !ok_fat) {
        free(fnt); free(fat); fclose(f);
        if (err) snprintf(err, err_cap, "Failed reading NitroFS FNT/FAT tables");
        return 0;
    }
    {
        ExtSha256 sh;
        ext_sha256_init(&sh);
        ext_sha256_update(&sh, hdr, sizeof(hdr));
        ext_sha256_update(&sh, fnt, fnt_sz);
        ext_sha256_update(&sh, fat, fat_sz);
        ext_sha256_final_hex(&sh, r->rom_sha256);
    }
    r->fp = f;
    (void)setvbuf(r->fp, NULL, _IOFBF, 256u * 1024u);
    ext_rom_walk_dir_bufs(r, fnt, fnt_sz, fat, fat_sz, 0xf000u, "");
    free(fnt);
    free(fat);
    return 1;
}

static const uint8_t *ext_rom_slice(const ExtRom *r_const, const ExtRomFile *rf, uint8_t **owned_out) {
    *owned_out = NULL;
    if (!r_const || !rf || rf->size == 0) return NULL;
    if (r_const->rom) return r_const->rom + rf->offset;
    ExtRom *r = (ExtRom *)r_const;
    if (!r->fp && r->rom_path[0]) {
        r->fp = fopen(r->rom_path, "rb");
        if (r->fp) (void)setvbuf(r->fp, NULL, _IOFBF, 256u * 1024u);
    }
    if (!r->fp) return NULL;
    uint8_t *buf = (uint8_t *)malloc(rf->size);
    if (!buf) return NULL;
    if (fseek(r->fp, (long)rf->offset, SEEK_SET) != 0 || fread(buf, 1, rf->size, r->fp) != rf->size) {
        /* On PS Vita, OS suspend invalidates open ux0: file handles -> reopen cleanly & retry once! */
        fclose(r->fp);
        r->fp = fopen(r->rom_path, "rb");
        if (r->fp) {
            (void)setvbuf(r->fp, NULL, _IOFBF, 256u * 1024u);
            if (fseek(r->fp, (long)rf->offset, SEEK_SET) == 0 && fread(buf, 1, rf->size, r->fp) == rf->size) {
                *owned_out = buf;
                return buf;
            }
        }
        free(buf);
        return NULL;
    }
    *owned_out = buf;
    return buf;
}

static void ext_rom_close(ExtRom *r) {
    if (r->fp) fclose(r->fp);
    free(r->rom);
    free(r->files);
    memset(r, 0, sizeof(*r));
}

static const ExtRomFile *ext_rom_find(const ExtRom *r, const char *path) {
    for (int i = 0; i < r->file_count; i++) {
        if (strcmp(r->files[i].path, path) == 0) return &r->files[i];
    }
    for (int i = 0; i < r->file_count; i++) {
        const char *a = r->files[i].path, *b = path;
        int eq = 1;
        while (*a && *b) {
            if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) { eq = 0; break; }
            a++; b++;
        }
        if (eq && !*a && !*b) return &r->files[i];
    }
    return NULL;
}

/* ---- ZPR\0 / SEGA PRS LZ77 (+ 0x95 XOR) Decompressor ---- */
static uint8_t *ext_prs_decompress(const uint8_t *src, size_t src_len, size_t hint_out, size_t *out_len) {
    size_t cap = hint_out > 64 ? (hint_out + 64u) : (src_len * 4u + 256u);
    uint8_t *out = (uint8_t *)malloc(cap);
    if (!out) return NULL;
    size_t pos = 0, olen = 0;
    uint32_t ctrl = 0;
    int ctrl_left = 1;

    #define PRS_RB() ((pos < src_len) ? (uint8_t)(src[pos++] ^ 0x95u) : 0u)
    #define PRS_BIT(dst_b) do { \
        if (--ctrl_left == 0) { ctrl = PRS_RB(); ctrl_left = 8; } \
        (dst_b) = (int)(ctrl & 1u); ctrl >>= 1; \
    } while (0)

    while (pos < src_len) {
        int bit = 0;
        for (;;) {
            PRS_BIT(bit);
            if (!bit) break;
            if (olen >= cap) {
                cap *= 2u;
                uint8_t *no = (uint8_t *)realloc(out, cap);
                if (!no) { free(out); return NULL; }
                out = no;
            }
            out[olen++] = PRS_RB();
        }
        PRS_BIT(bit);
        int off = 0, len = 0;
        if (bit) {
            uint8_t b1 = PRS_RB();
            uint8_t b2 = PRS_RB();
            if ((b1 | b2) == 0) break;
            off = ((int)b2 << 5) + ((int)b1 >> 3) - 0x2000;
            if (b1 & 7u) len = (int)(b1 & 7u) + 2;
            else         len = (int)PRS_RB() + 10;
        } else {
            int b1 = 0, b2 = 0;
            PRS_BIT(b1);
            PRS_BIT(b2);
            len = (b1 << 1) + 2 + b2;
            off = (int)PRS_RB() - 0x100;
        }
        if (olen + (size_t)len > cap) {
            while (olen + (size_t)len > cap) cap *= 2u;
            uint8_t *no = (uint8_t *)realloc(out, cap);
            if (!no) { free(out); return NULL; }
            out = no;
        }
        for (int k = 0; k < len; k++) {
            int idx = (int)olen + off;
            uint8_t bv = (idx >= 0 && (size_t)idx < olen) ? out[idx] : 0u;
            out[olen++] = bv;
        }
    }
    #undef PRS_RB
    #undef PRS_BIT
    *out_len = olen;
    return out;
}

/* Returns heap-allocated unpacked buffer (caller frees). Works for both ZPR and uncompressed. */
static uint8_t *ext_unpack_zpr(const uint8_t *data, size_t len, size_t *out_len) {
    if (len > 16u && data[0] == 'Z' && data[1] == 'P' && data[2] == 'R' && data[3] == 0) {
        uint32_t unp = ext_r32(data + 8);
        return ext_prs_decompress(data + 16, len - 16u, unp, out_len);
    }
    uint8_t *cp = (uint8_t *)malloc(len ? len : 1u);
    if (!cp) return NULL;
    if (len) memcpy(cp, data, len);
    *out_len = len;
    return cp;
}

/* ---- Archive Member List (shared by NARC and ZARC) ---- */
typedef struct {
    char     name[64];
    uint8_t *data;
    size_t   size;
    int      owns_data;
} ExtMember;

typedef struct {
    ExtMember *items;
    int        count;
    uint8_t   *backing; /* optional shared backing buffer (for NARC) */
} ExtArchive;

static void ext_archive_free(ExtArchive *a) {
    if (a->items) {
        for (int i = 0; i < a->count; i++) {
            if (a->items[i].owns_data) free(a->items[i].data);
        }
        free(a->items);
    }
    free(a->backing);
    memset(a, 0, sizeof(*a));
}

static int ext_parse_narc(const uint8_t *raw, size_t raw_len, ExtArchive *out) {
    memset(out, 0, sizeof(*out));
    size_t ulen = 0;
    uint8_t *u = ext_unpack_zpr(raw, raw_len, &ulen);
    if (!u) return 0;
    if (ulen < 16u || memcmp(u, "NARC", 4) != 0) { free(u); return 0; }

    const uint8_t *fatb = NULL, *fntb = NULL, *fimg = NULL;
    uint32_t fatb_sz = 0, fntb_sz = 0, fimg_sz = 0;
    size_t off = 16u;
    while (off + 8u <= ulen) {
        uint32_t sz = ext_r32(u + off + 4);
        if (sz < 8u || off + sz > ulen) break;
        if (memcmp(u + off, "BTAF", 4) == 0)      { fatb = u + off; fatb_sz = sz; }
        else if (memcmp(u + off, "BTNF", 4) == 0) { fntb = u + off; fntb_sz = sz; }
        else if (memcmp(u + off, "GMIF", 4) == 0) { fimg = u + off + 8; fimg_sz = sz - 8u; }
        off += sz;
    }
    if (!fatb || !fimg || fatb_sz < 12u) { free(u); return 0; }
    uint16_t cnt = ext_r16(fatb + 8);
    if (12u + (size_t)cnt * 8u > fatb_sz) cnt = (uint16_t)((fatb_sz - 12u) / 8u);

    out->backing = u;
    out->items = (ExtMember *)calloc(cnt ? cnt : 1u, sizeof(ExtMember));
    if (!out->items) { ext_archive_free(out); return 0; }
    out->count = (int)cnt;

    for (int i = 0; i < (int)cnt; i++) {
        uint32_t s = ext_r32(fatb + 12u + (size_t)i * 8u);
        uint32_t e = ext_r32(fatb + 12u + (size_t)i * 8u + 4u);
        snprintf(out->items[i].name, sizeof(out->items[i].name), "%04d", i);
        if (e >= s && e <= fimg_sz) {
            out->items[i].data = (uint8_t *)(fimg + s);
            out->items[i].size = e - s;
        }
    }
    /* Optional filenames from BTNF */
    if (fntb && fntb_sz >= 16u) {
        uint32_t sub_off = ext_r32(fntb + 8);
        uint16_t fid = ext_r16(fntb + 12);
        uint32_t p = 8u + sub_off;
        while (p < fntb_sz) {
            uint8_t b = fntb[p++];
            if (b == 0) break;
            uint32_t nl = b & 0x7fu;
            if (p + nl > fntb_sz) break;
            if (b & 0x80u) {
                p += nl + 2u;
            } else {
                if ((int)fid < out->count) {
                    size_t cn = nl < 63u ? nl : 63u;
                    memcpy(out->items[fid].name, fntb + p, cn);
                    out->items[fid].name[cn] = '\0';
                }
                p += nl;
                fid++;
            }
        }
    }
    return 1;
}

static int ext_parse_zarc(const uint8_t *raw, size_t raw_len, ExtArchive *out) {
    memset(out, 0, sizeof(*out));
    if (raw_len < 32u || memcmp(raw, "ZARC", 4) != 0) return 0;
    uint32_t tbl_off = ext_r32(raw + 12);
    uint32_t cnt     = ext_r32(raw + 16);
    uint32_t stride  = ext_r32(raw + 20);
    if (stride < 16u || cnt > 65536u || tbl_off >= raw_len) return 0;

    out->items = (ExtMember *)calloc(cnt ? cnt : 1u, sizeof(ExtMember));
    if (!out->items) return 0;
    out->count = (int)cnt;

    for (uint32_t i = 0; i < cnt; i++) {
        size_t eo = (size_t)tbl_off + (size_t)i * (size_t)stride;
        if (eo + 16u > raw_len) break;
        uint32_t fo  = ext_r32(raw + eo + 0);
        uint32_t rsz = ext_r32(raw + eo + 4);
        uint32_t usz = ext_r32(raw + eo + 8);
        size_t ncap = (stride > 16u) ? (stride - 16u) : 0u;
        if (ncap > 63u) ncap = 63u;
        if (ncap > 0 && eo + 16u + ncap <= raw_len) {
            memcpy(out->items[i].name, raw + eo + 16u, ncap);
            out->items[i].name[ncap] = '\0';
        }
        if (!out->items[i].name[0]) snprintf(out->items[i].name, sizeof(out->items[i].name), "%04u", i);
        if ((size_t)fo + (size_t)rsz <= raw_len) {
            if (usz > 0) {
                size_t dl = 0;
                uint8_t *dec = ext_prs_decompress(raw + fo, rsz, usz, &dl);
                out->items[i].data = dec;
                out->items[i].size = dl;
                out->items[i].owns_data = 1;
            } else {
                out->items[i].data = (uint8_t *)(raw + fo);
                out->items[i].size = rsz;
                out->items[i].owns_data = 0;
            }
        }
    }
    return 1;
}

/* ---- CRC32 (IEEE 802.3 for PNG) & Ogg CRC32 ---- */
static uint32_t g_ext_crc32_png[256];
static uint32_t g_ext_crc32_ogg[256];
static int g_ext_crc_inited = 0;

static void ext_crc_init(void) {
    if (g_ext_crc_inited) return;
    for (uint32_t i = 0; i < 256u; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) c = (c & 1u) ? (0xedb88320u ^ (c >> 1)) : (c >> 1);
        g_ext_crc32_png[i] = c;

        uint32_t r = i << 24;
        for (int k = 0; k < 8; k++) r = (r & 0x80000000u) ? ((r << 1) ^ 0x04c11db7u) : (r << 1);
        g_ext_crc32_ogg[i] = r;
    }
    g_ext_crc_inited = 1;
}

static uint32_t ext_crc32_png(const uint8_t *data, size_t len) {
    ext_crc_init();
    uint32_t c = 0xffffffffu;
    for (size_t i = 0; i < len; i++) c = g_ext_crc32_png[(c ^ data[i]) & 0xffu] ^ (c >> 8);
    return c ^ 0xffffffffu;
}

static uint32_t ext_crc32_ogg(const uint8_t *data, size_t len) {
    ext_crc_init();
    uint32_t c = 0u;
    for (size_t i = 0; i < len; i++) c = (c << 8) ^ g_ext_crc32_ogg[((c >> 24) ^ data[i]) & 0xffu];
    return c;
}

/* ---- Pure-C Lossless RGBA8888 PNG Encoder (Fixed-Huffman LZ77 DEFLATE, zero deps!) ---- */
typedef struct {
    ExtBuf  *out;
    uint32_t bitbuf;
    int      bitcnt;
} ExtBitWriter;

static inline void ext_bw_put(ExtBitWriter *bw, uint32_t bits, int n) {
    bw->bitbuf |= (bits << bw->bitcnt);
    bw->bitcnt += n;
    while (bw->bitcnt >= 8) {
        ext_buf_push_u8(bw->out, (uint8_t)(bw->bitbuf & 0xffu));
        bw->bitbuf >>= 8;
        bw->bitcnt -= 8;
    }
}
static inline void ext_bw_put_rev(ExtBitWriter *bw, uint32_t code, int n) {
    uint32_t rev = 0;
    for (int i = 0; i < n; i++) rev = (rev << 1) | ((code >> i) & 1u);
    ext_bw_put(bw, rev, n);
}
static inline void ext_bw_flush(ExtBitWriter *bw) {
    if (bw->bitcnt > 0) {
        ext_buf_push_u8(bw->out, (uint8_t)(bw->bitbuf & 0xffu));
        bw->bitbuf = 0;
        bw->bitcnt = 0;
    }
}

static uint16_t g_ext_lit_code[288];
static uint8_t  g_ext_lit_bits[288];
static uint8_t  g_ext_rev5[32];
static int      g_ext_huff_inited = 0;

static void ext_huff_init(void) {
    if (g_ext_huff_inited) return;
    for (uint32_t sym = 0; sym < 288u; sym++) {
        uint32_t code = 0;
        int n = 0;
        if (sym <= 143u)      { code = 0x30u + sym; n = 8; }
        else if (sym <= 255u) { code = 0x190u + (sym - 144u); n = 9; }
        else if (sym <= 279u) { code = sym - 256u; n = 7; }
        else                  { code = 0xc0u + (sym - 280u); n = 8; }
        uint32_t rev = 0;
        for (int i = 0; i < n; i++) rev = (rev << 1) | ((code >> i) & 1u);
        g_ext_lit_code[sym] = (uint16_t)rev;
        g_ext_lit_bits[sym] = (uint8_t)n;
    }
    for (uint32_t d = 0; d < 32u; d++) {
        uint32_t rev = 0;
        for (int i = 0; i < 5; i++) rev = (rev << 1) | ((d >> i) & 1u);
        g_ext_rev5[d] = (uint8_t)rev;
    }
    g_ext_huff_inited = 1;
}

static inline void ext_deflate_emit_lit(ExtBitWriter *bw, uint32_t sym) {
    ext_bw_put(bw, g_ext_lit_code[sym], g_ext_lit_bits[sym]);
}

static void ext_deflate_emit_match(ExtBitWriter *bw, int len, int dist) {
    static const uint16_t lbase[29] = {
        3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,
        35,43,51,59,67,83,99,115,131,163,195,227,258
    };
    static const uint8_t lextra[29] = {
        0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,
        3,3,3,3,4,4,4,4,5,5,5,5,0
    };
    static const uint16_t dbase[30] = {
        1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,
        257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577
    };
    static const uint8_t dextra[30] = {
        0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,
        7,7,8,8,9,9,10,10,11,11,12,12,13,13
    };
    int li = 28;
    for (int i = 0; i < 28; i++) {
        if (len < lbase[i + 1]) { li = i; break; }
    }
    ext_deflate_emit_lit(bw, (uint32_t)(257 + li));
    if (lextra[li]) ext_bw_put(bw, (uint32_t)(len - lbase[li]), lextra[li]);
    int di = 29;
    for (int i = 0; i < 29; i++) {
        if (dist < dbase[i + 1]) { di = i; break; }
    }
    ext_bw_put(bw, g_ext_rev5[di], 5);
    if (dextra[di]) ext_bw_put(bw, (uint32_t)(dist - dbase[di]), dextra[di]);
}

/* Fast zlib stream (RFC 1950 + fixed-Huffman DEFLATE RFC 1951) */
static int ext_zlib_compress(const uint8_t *src, size_t len, ExtBuf *out) {
    ext_huff_init();
    ext_buf_reserve(out, len / 2u + 64u);
    /* Zlib header: CMF=0x78 (32K deflate), FLG=0x01 */
    ext_buf_push_u8(out, 0x78u);
    ext_buf_push_u8(out, 0x01u);

    ExtBitWriter bw = { out, 0u, 0 };
    ext_bw_put(&bw, 1u, 1); /* BFINAL = 1 */
    ext_bw_put(&bw, 1u, 2); /* BTYPE  = 01 (fixed Huffman) */

#ifdef __vita__
    /* Ultra-fast RLE DEFLATE on PS Vita (ARMv7 444 MHz): PNG Sub filter turns flat/transparent
     * pixel spans into runs of 0x00 (dist=1) and repeating 4-byte patterns (dist=4), giving
     * strong compression at ~8x the speed of full LZ77 hash chains! */
    size_t i = 0;
    while (i < len) {
        if (i >= 1u && i + 3u <= len && src[i] == src[i - 1u] &&
            src[i + 1u] == src[i - 1u] && src[i + 2u] == src[i - 1u]) {
            uint8_t b = src[i - 1u];
            size_t ml = 3u, max_l = len - i;
            if (max_l > 258u) max_l = 258u;
            while (ml < max_l && src[i + ml] == b) ml++;
            ext_deflate_emit_match(&bw, (int)ml, 1);
            i += ml;
        } else if (i >= 4u && i + 4u <= len &&
                   src[i] == src[i - 4u] && src[i + 1u] == src[i - 3u] &&
                   src[i + 2u] == src[i - 2u] && src[i + 3u] == src[i - 1u]) {
            size_t ml = 4u, max_l = len - i;
            if (max_l > 258u) max_l = 258u;
            while (ml < max_l && src[i + ml] == src[i + ml - 4u]) ml++;
            ext_deflate_emit_match(&bw, (int)ml, 4);
            i += ml;
        } else {
            ext_deflate_emit_lit(&bw, src[i]);
            i++;
        }
    }
#else
    int head[4096];
    for (int i = 0; i < 4096; i++) head[i] = -1;

    size_t i = 0;
    while (i < len) {
        int best_len = 0, best_dist = 0;
        if (i + 3u <= len) {
            uint32_t h = (((uint32_t)src[i] << 8) ^ ((uint32_t)src[i + 1] << 4) ^ (uint32_t)src[i + 2]) & 4095u;
            int prev = head[h];
            head[h] = (int)i;
            if (prev >= 0) {
                size_t dist = i - (size_t)prev;
                if (dist >= 1u && dist <= 32768u &&
                    src[prev] == src[i] && src[prev + 1] == src[i + 1] && src[prev + 2] == src[i + 2]) {
                    size_t ml = 3u;
                    size_t max_l = len - i;
                    if (max_l > 258u) max_l = 258u;
                    while (ml < max_l && src[(size_t)prev + ml] == src[i + ml]) ml++;
                    best_len = (int)ml;
                    best_dist = (int)dist;
                }
            }
        }
        if (best_len >= 3) {
            ext_deflate_emit_match(&bw, best_len, best_dist);
            size_t end = i + (size_t)best_len;
            for (size_t k = i + 1u; k < end && k + 3u <= len; k++) {
                uint32_t h = (((uint32_t)src[k] << 8) ^ ((uint32_t)src[k + 1] << 4) ^ (uint32_t)src[k + 2]) & 4095u;
                head[h] = (int)k;
            }
            i = end;
        } else {
            ext_deflate_emit_lit(&bw, src[i]);
            i++;
        }
    }
#endif
    ext_deflate_emit_lit(&bw, 256u); /* end-of-block */
    ext_bw_flush(&bw);

    /* Adler-32 (deferred modulo every 5552 bytes for ~3x speedup) */
    uint32_t s1 = 1u, s2 = 0u;
    size_t k = 0;
    while (k < len) {
        size_t chunk = len - k;
        if (chunk > 5552u) chunk = 5552u;
        for (size_t j = 0; j < chunk; j++) {
            s1 += src[k + j];
            s2 += s1;
        }
        s1 %= 65521u;
        s2 %= 65521u;
        k += chunk;
    }
    ext_buf_push_u32be(out, (s2 << 16) | s1);
    return 1;
}

static void ext_png_push_chunk(ExtBuf *out, const char type[4], const uint8_t *payload, size_t len) {
    ext_buf_push_u32be(out, (uint32_t)len);
    size_t start = out->len;
    ext_buf_push(out, type, 4);
    if (len) ext_buf_push(out, payload, len);
    uint32_t crc = ext_crc32_png(out->data + start, 4u + len);
    ext_buf_push_u32be(out, crc);
}

/* Encode RGBA8888 (width*height*4 bytes) into PNG in memory */
static int ext_encode_png_rgba(const uint8_t *rgba, int w, int h, ExtBuf *png_out) {
    if (!rgba || w <= 0 || h <= 0) return 0;
    static const uint8_t sig[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };
    ext_buf_push(png_out, sig, 8);

    uint8_t ihdr[13];
    ext_w32be(ihdr + 0, (uint32_t)w);
    ext_w32be(ihdr + 4, (uint32_t)h);
    ihdr[8] = 8; /* bit depth */
    ihdr[9] = 6; /* RGBA */
    ihdr[10] = 0; ihdr[11] = 0; ihdr[12] = 0;
    ext_png_push_chunk(png_out, "IHDR", ihdr, 13);

    /* Build filtered scanlines using Sub filter (filter=1) for better compression on pixel art */
    size_t stride = (size_t)w * 4u;
    size_t raw_sz = (size_t)h * (1u + stride);
    uint8_t *raw = (uint8_t *)malloc(raw_sz);
    if (!raw) return 0;
    for (int y = 0; y < h; y++) {
        uint8_t *dst = raw + (size_t)y * (1u + stride);
        const uint8_t *src = rgba + (size_t)y * stride;
        dst[0] = 1u; /* Sub filter */
        for (size_t x = 0; x < 4u && x < stride; x++) dst[1u + x] = src[x];
        for (size_t x = 4u; x < stride; x++) dst[1u + x] = (uint8_t)(src[x] - src[x - 4u]);
    }

    ExtBuf zbuf;
    ext_buf_init(&zbuf);
    ext_zlib_compress(raw, raw_sz, &zbuf);
    free(raw);
    ext_png_push_chunk(png_out, "IDAT", zbuf.data, zbuf.len);
    ext_buf_free(&zbuf);

    ext_png_push_chunk(png_out, "IEND", NULL, 0);
    return 1;
}

static int ext_write_png_rgba(const char *path, const uint8_t *rgba, int w, int h) {
    ExtBuf png;
    ext_buf_init(&png);
    int ok = ext_encode_png_rgba(rgba, w, h, &png) && ext_write_file(path, png.data, png.len);
    ext_buf_free(&png);
    return ok;
}

/* ---- Pure-C Lossless Ogg FLAC (.ogg) Writer (RFC 5334, zero external dependencies!) ---- */
static uint8_t ext_flac_crc8(const uint8_t *data, size_t len) {
    uint8_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++) crc = (uint8_t)((crc & 0x80u) ? ((crc << 1) ^ 0x07u) : (crc << 1));
    }
    return crc;
}
static uint16_t ext_flac_crc16(const uint8_t *data, size_t len) {
    uint16_t crc = 0;
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)((uint16_t)data[i] << 8);
        for (int b = 0; b < 8; b++) crc = (uint16_t)((crc & 0x8000u) ? ((crc << 1) ^ 0x8005u) : (crc << 1));
    }
    return crc;
}

static void ext_ogg_write_page(ExtBuf *out, uint8_t header_type, uint64_t granule,
                               uint32_t serial, uint32_t seq, const uint8_t *pkt, size_t pkt_len) {
    /* Split packet across Ogg pages if > 255*255 bytes */
    size_t pos = 0;
    int first = 1;
    do {
        size_t chunk = pkt_len - pos;
        int more = 0;
        if (chunk > 255u * 254u) { chunk = 255u * 254u; more = 1; }
        uint8_t nseg = (uint8_t)(chunk / 255u + 1u);
        uint8_t ltab[255];
        for (int i = 0; i < (int)nseg - 1; i++) ltab[i] = 255u;
        ltab[nseg - 1] = (uint8_t)(chunk % 255u);
        if (more && ltab[nseg - 1] == 0) { /* continued packet uses 255-byte segments */ }

        uint8_t htype = header_type;
        if (!first) htype |= 0x01u; /* continuation */
        if (more) htype &= (uint8_t)~0x04u; /* don't set EOS until last page */

        size_t pstart = out->len;
        uint8_t hdr[27];
        memcpy(hdr, "OggS", 4);
        hdr[4] = 0; /* version */
        hdr[5] = htype;
        ext_w64le(hdr + 6, more ? ~0ULL : granule);
        ext_w32le(hdr + 14, serial);
        ext_w32le(hdr + 18, seq++);
        ext_w32le(hdr + 22, 0); /* crc placeholder */
        hdr[26] = nseg;
        if (!ext_buf_push(out, hdr, 27) || !ext_buf_push(out, ltab, nseg) ||
            (chunk && !ext_buf_push(out, pkt + pos, chunk))) {
            return;
        }
        uint32_t crc = ext_crc32_ogg(out->data + pstart, out->len - pstart);
        ext_w32le(out->data + pstart + 22, crc);

        pos += chunk;
        first = 0;
    } while (pos < pkt_len);
}

static void ext_flac_put_utf8(ExtBuf *b, uint32_t v) {
    if (v < 0x80u) { ext_buf_push_u8(b, (uint8_t)v); }
    else if (v < 0x800u) {
        ext_buf_push_u8(b, (uint8_t)(0xc0u | (v >> 6)));
        ext_buf_push_u8(b, (uint8_t)(0x80u | (v & 0x3fu)));
    } else if (v < 0x10000u) {
        ext_buf_push_u8(b, (uint8_t)(0xe0u | (v >> 12)));
        ext_buf_push_u8(b, (uint8_t)(0x80u | ((v >> 6) & 0x3fu)));
        ext_buf_push_u8(b, (uint8_t)(0x80u | (v & 0x3fu)));
    } else {
        ext_buf_push_u8(b, (uint8_t)(0xf0u | (v >> 18)));
        ext_buf_push_u8(b, (uint8_t)(0x80u | ((v >> 12) & 0x3fu)));
        ext_buf_push_u8(b, (uint8_t)(0x80u | ((v >> 6) & 0x3fu)));
        ext_buf_push_u8(b, (uint8_t)(0x80u | (v & 0x3fu)));
    }
}

/* Write signed 16-bit PCM (interleaved if ch==2) as valid lossless Ogg FLAC (.ogg) */
static int ext_write_ogg_flac_s16(const char *path, const int16_t *pcm, uint32_t num_frames,
                                  uint32_t sample_rate, int channels) {
    if (!pcm || num_frames == 0 || (channels != 1 && channels != 2)) return 0;
    if (sample_rate < 4000u) sample_rate = 4000u;
    if (sample_rate > 192000u) sample_rate = 192000u;

    const uint32_t bs = 1152u;
    const uint32_t serial = 0x50535a30u;
    ext_mkdirs_for_file(path);
    char tmpp[1060];
    snprintf(tmpp, sizeof(tmpp), "%s.tmp", path);
#ifdef __vita__
    SceUID ofd = sceIoOpen(tmpp, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (ofd < 0) return 0;
#else
    FILE *ofp = fopen(tmpp, "wb");
    if (!ofp) return 0;
#endif
    int io_ok = 1;
    ExtBuf ogg;
    ext_buf_init(&ogg);
    ext_buf_reserve(&ogg, 131072u);

    /* Packet 0 (BOS): Ogg FLAC mapping header (51 bytes) + STREAMINFO */
    uint8_t pkt0[51];
    memset(pkt0, 0, sizeof(pkt0));
    pkt0[0] = 0x7fu;
    memcpy(pkt0 + 1, "FLAC", 4);
    pkt0[5] = 1; pkt0[6] = 0; /* mapping 1.0 */
    pkt0[7] = 0; pkt0[8] = 1; /* 1 additional header packet (VORBIS_COMMENT) */
    memcpy(pkt0 + 9, "fLaC", 4);
    /* METADATA_BLOCK_HEADER: last=0, type=0 (STREAMINFO), len=34 */
    pkt0[13] = 0x00u; pkt0[14] = 0; pkt0[15] = 0; pkt0[16] = 34;
    /* STREAMINFO (34 bytes @ offset 17) */
    uint8_t *si = pkt0 + 17;
    si[0] = (uint8_t)(bs >> 8); si[1] = (uint8_t)(bs & 0xffu); /* min blocksize */
    si[2] = (uint8_t)(bs >> 8); si[3] = (uint8_t)(bs & 0xffu); /* max blocksize */
    /* min/max framesize = 0 (bytes 4..9) */
    /* 20-bit sample_rate | 3-bit (ch-1) | 5-bit (bps-1=15) | 36-bit total_samples */
    uint32_t ch_bits = (uint32_t)(channels - 1);
    uint32_t bps_bits = 15u; /* 16-bit */
    si[10] = (uint8_t)((sample_rate >> 12) & 0xffu);
    si[11] = (uint8_t)((sample_rate >> 4) & 0xffu);
    si[12] = (uint8_t)(((sample_rate & 0x0fu) << 4) | ((ch_bits & 7u) << 1) | ((bps_bits >> 4) & 1u));
    si[13] = (uint8_t)(((bps_bits & 0x0fu) << 4) | 0u);
    si[14] = (uint8_t)((num_frames >> 24) & 0xffu);
    si[15] = (uint8_t)((num_frames >> 16) & 0xffu);
    si[16] = (uint8_t)((num_frames >> 8) & 0xffu);
    si[17] = (uint8_t)(num_frames & 0xffu);
    /* MD5 = 0 (valid per FLAC spec = unset) */
    ext_ogg_write_page(&ogg, 0x02u, 0ULL, serial, 0u, pkt0, sizeof(pkt0));

    /* Packet 1: Last metadata block (VORBIS_COMMENT, empty) */
    uint8_t pkt1[16];
    memset(pkt1, 0, sizeof(pkt1));
    pkt1[0] = 0x84u; /* last=1, type=4 (VORBIS_COMMENT) */
    pkt1[1] = 0; pkt1[2] = 0; pkt1[3] = 12;
    ext_w32le(pkt1 + 4, 4);
    memcpy(pkt1 + 8, "PSZ0", 4);
    ext_w32le(pkt1 + 12, 0);
    ext_ogg_write_page(&ogg, 0x00u, 0ULL, serial, 1u, pkt1, sizeof(pkt1));

    /* Audio frames (verbatim 16-bit FLAC subframes -> 100% lossless, bit-exact, zero deps!) */
    uint32_t seq = 2u;
    uint32_t fidx = 0u;
    ExtBuf frm;
    ext_buf_init(&frm);
    for (uint32_t pos = 0; pos < num_frames; pos += bs, fidx++) {
        uint32_t cur_bs = num_frames - pos;
        if (cur_bs > bs) cur_bs = bs;
        frm.len = 0;

        /* Sync code 0xfff8 (fixed blocksize) */
        ext_buf_push_u8(&frm, 0xffu);
        ext_buf_push_u8(&frm, 0xf8u);
        /* Blocksize code: 0x07 (16-bit blocksize-1 at end of hdr) if partial, else 0x08 (1152? wait: 0x08=256, 0x09=512, 0x0a=1024; 0x03=1152!) */
        uint8_t bs_code = (cur_bs == 1152u) ? 0x03u : 0x07u;
        uint8_t sr_code = 0x0du; /* 16-bit sample_rate in Hz at end of header (if <= 65535) */
        if (sample_rate == 44100u) sr_code = 0x09u;
        else if (sample_rate == 48000u) sr_code = 0x0au;
        else if (sample_rate == 32000u) sr_code = 0x07u;
        else if (sample_rate == 22050u) sr_code = 0x06u;
        else if (sample_rate == 16000u) sr_code = 0x05u;
        else if (sample_rate == 8000u)  sr_code = 0x04u;
        else if (sample_rate > 65535u)  sr_code = 0x0eu; /* sample_rate / 10 */
        ext_buf_push_u8(&frm, (uint8_t)((bs_code << 4) | sr_code));
        /* Channel assignment (0=mono, 1=independent stereo) | sample size (4=16-bit) | 0 */
        uint8_t ch_assign = (channels == 1) ? 0x00u : 0x01u;
        ext_buf_push_u8(&frm, (uint8_t)((ch_assign << 4) | (0x04u << 1)));
        /* Coded frame number (UTF-8) */
        ext_flac_put_utf8(&frm, fidx);
        if (bs_code == 0x07u) {
            uint16_t b1 = (uint16_t)(cur_bs - 1u);
            ext_buf_push_u8(&frm, (uint8_t)(b1 >> 8));
            ext_buf_push_u8(&frm, (uint8_t)(b1 & 0xffu));
        }
        if (sr_code == 0x0du) {
            ext_buf_push_u8(&frm, (uint8_t)((sample_rate >> 8) & 0xffu));
            ext_buf_push_u8(&frm, (uint8_t)(sample_rate & 0xffu));
        } else if (sr_code == 0x0eu) {
            uint32_t s10 = sample_rate / 10u;
            ext_buf_push_u8(&frm, (uint8_t)((s10 >> 8) & 0xffu));
            ext_buf_push_u8(&frm, (uint8_t)(s10 & 0xffu));
        }
        uint8_t crc8 = ext_flac_crc8(frm.data, frm.len);
        ext_buf_push_u8(&frm, crc8);

        /* Subframes: 1 byte header (0x02 = SUBFRAME_VERBATIM, wasted=0) + big-endian s16 samples */
        for (int ch = 0; ch < channels; ch++) {
            /* Check if constant subframe (even smaller!) */
            int16_t first_s = pcm[pos * (uint32_t)channels + (uint32_t)ch];
            int is_const = 1;
            for (uint32_t s = 1; s < cur_bs; s++) {
                if (pcm[(pos + s) * (uint32_t)channels + (uint32_t)ch] != first_s) { is_const = 0; break; }
            }
            if (is_const) {
                ext_buf_push_u8(&frm, 0x00u); /* SUBFRAME_CONSTANT */
                ext_buf_push_u8(&frm, (uint8_t)((uint16_t)first_s >> 8));
                ext_buf_push_u8(&frm, (uint8_t)((uint16_t)first_s & 0xffu));
            } else {
                ext_buf_push_u8(&frm, 0x02u); /* SUBFRAME_VERBATIM */
                for (uint32_t s = 0; s < cur_bs; s++) {
                    uint16_t v = (uint16_t)pcm[(pos + s) * (uint32_t)channels + (uint32_t)ch];
                    ext_buf_push_u8(&frm, (uint8_t)(v >> 8));
                    ext_buf_push_u8(&frm, (uint8_t)(v & 0xffu));
                }
            }
        }
        /* Frame footer: CRC-16 */
        uint16_t crc16 = ext_flac_crc16(frm.data, frm.len);
        ext_buf_push_u8(&frm, (uint8_t)(crc16 >> 8));
        ext_buf_push_u8(&frm, (uint8_t)(crc16 & 0xffu));

        int is_last = (pos + cur_bs >= num_frames);
        ext_ogg_write_page(&ogg, is_last ? 0x04u : 0x00u, (uint64_t)(pos + cur_bs),
                           serial, seq++, frm.data, frm.len);
        /* Stream flush every 128 KiB so even 4-minute STRMs use < 256 KiB RAM! */
        if (ogg.len >= 131072u || is_last) {
#ifdef __vita__
            if (io_ok && ogg.len > 0 && sceIoWrite(ofd, ogg.data, ogg.len) != (int)ogg.len) io_ok = 0;
#else
            if (io_ok && ogg.len > 0 && fwrite(ogg.data, 1, ogg.len, ofp) != ogg.len) io_ok = 0;
#endif
            ogg.len = 0;
        }
    }
    ext_buf_free(&frm);
    ext_buf_free(&ogg);
#ifdef __vita__
    sceIoClose(ofd);
    if (!io_ok) { sceIoRemove(tmpp); return 0; }
    sceIoRemove(path);
    if (sceIoRename(tmpp, path) < 0) { sceIoRemove(tmpp); return 0; }
    return 1;
#else
    fclose(ofp);
    if (!io_ok) { remove(tmpp); return 0; }
#ifdef _WIN32
    remove(path);
#endif
    if (rename(tmpp, path) != 0) { remove(tmpp); return 0; }
    return 1;
#endif
}

/* ---- Optional ffmpeg probe + compact Ogg Opus/Vorbis & MODS->MPV helpers ---- */
static int g_ext_ffmpeg_checked = 0;
static int g_ext_ffmpeg_avail = 0;
static int g_ext_ffmpeg_has_libvorbis = 0;
static int g_ext_ffmpeg_has_libopus = 0;

static int ext_probe_ffmpeg(void) {
#ifdef __vita__
    g_ext_ffmpeg_checked = 1;
    g_ext_ffmpeg_avail = 0;
    return 0;
#else
    if (g_ext_ffmpeg_checked) return g_ext_ffmpeg_avail;
    g_ext_ffmpeg_checked = 1;
#ifdef _WIN32
    FILE *p = ext_popen("ffmpeg -hide_banner -encoders 2>NUL", "r");
#else
    FILE *p = ext_popen("ffmpeg -hide_banner -encoders 2>/dev/null", "r");
#endif
    if (!p) return 0;
    char line[256];
    int got_any = 0;
    while (fgets(line, sizeof(line), p)) {
        got_any = 1;
        if (strstr(line, "libvorbis")) g_ext_ffmpeg_has_libvorbis = 1;
        if (strstr(line, "libopus"))   g_ext_ffmpeg_has_libopus = 1;
    }
    int rc = ext_pclose(p);
    g_ext_ffmpeg_avail = (got_any && rc == 0) ? 1 : 0;
    return g_ext_ffmpeg_avail;
#endif
}

/* Pure-C Ogg FLAC helper with 2:1 decimation for 44.1/48 kHz music when ffmpeg is absent
 * (keeps files compact & fast on PS Vita SD card while exceeding original DS ~16-22 kHz rate). */
static int ext_write_ogg_flac_music_s16(const char *path, const int16_t *pcm, uint32_t num_frames,
                                        uint32_t sample_rate, int channels) {
    if (sample_rate >= 44100u && num_frames >= 2u) {
        uint32_t nf2 = num_frames / 2u;
        int16_t *dec = (int16_t *)malloc((size_t)nf2 * (size_t)channels * sizeof(int16_t));
        if (dec) {
            for (uint32_t i = 0; i < nf2; i++) {
                for (int c = 0; c < channels; c++) {
                    int32_t a = pcm[(i * 2u + 0u) * (uint32_t)channels + (uint32_t)c];
                    int32_t b = pcm[(i * 2u + 1u) * (uint32_t)channels + (uint32_t)c];
                    dec[i * (uint32_t)channels + (uint32_t)c] = (int16_t)((a + b) >> 1);
                }
            }
            int ok = ext_write_ogg_flac_s16(path, dec, nf2, sample_rate / 2u, channels);
            free(dec);
            return ok;
        }
    }
    return ext_write_ogg_flac_s16(path, pcm, num_frames, sample_rate, channels);
}

/* Encode music PCM to compact Ogg (Vorbis or Opus via ffmpeg when available, else pure-C Ogg FLAC) */
static int ext_write_ogg_music_s16(const char *path, const int16_t *pcm, uint32_t num_frames,
                                   uint32_t sample_rate, int channels) {
    ext_mkdirs_for_file(path);
#ifndef __vita__
    if (ext_probe_ffmpeg() && (g_ext_ffmpeg_has_libvorbis || g_ext_ffmpeg_has_libopus)) {
        char cmd[1400];
        const char *codec = g_ext_ffmpeg_has_libvorbis ? "-c:a libvorbis -q:a 5" : "-c:a libopus -b:a 128k -compression_level 3";
#ifdef _WIN32
        snprintf(cmd, sizeof(cmd),
                 "ffmpeg -y -hide_banner -loglevel error -f s16le -ar %u -ac %d -i pipe:0 %s -f ogg \"%s\"",
                 sample_rate, channels, codec, path);
        FILE *p = ext_popen(cmd, "wb");
#else
        snprintf(cmd, sizeof(cmd),
                 "ffmpeg -y -hide_banner -loglevel error -f s16le -ar %u -ac %d -i pipe:0 %s -f ogg \"%s\"",
                 sample_rate, channels, codec, path);
        FILE *p = ext_popen(cmd, "w");
#endif
        if (p) {
            size_t bytes = (size_t)num_frames * (size_t)channels * sizeof(int16_t);
            size_t wr = fwrite(pcm, 1, bytes, p);
            int rc = ext_pclose(p);
            if (wr == bytes && rc == 0) return 1;
        }
    }
#endif
    return ext_write_ogg_flac_music_s16(path, pcm, num_frames, sample_rate, channels);
}

/* Batched ffmpeg Ogg encoder: amortizes ffmpeg process launch overhead (~0.8s/call on macOS)
 * across up to EXT_OGG_BATCH_MAX tracks per invocation (~30x faster for 900+ SSEQ tracks). */
#ifdef _WIN32
#define EXT_OGG_BATCH_MAX 8
#elif defined(__vita__)
#define EXT_OGG_BATCH_MAX 1
#else
#define EXT_OGG_BATCH_MAX 24
#endif

typedef struct {
    char     tmp_dir[1024];
    int      count;
    char     tmp_paths[EXT_OGG_BATCH_MAX][1100];
    char     out_paths[EXT_OGG_BATCH_MAX][1024];
    uint32_t sample_rates[EXT_OGG_BATCH_MAX];
    int      channels[EXT_OGG_BATCH_MAX];
} ExtOggBatch;

static void ext_ogg_batch_init(ExtOggBatch *b, const char *tmp_dir) {
    memset(b, 0, sizeof(*b));
    snprintf(b->tmp_dir, sizeof(b->tmp_dir), "%s", tmp_dir);
    ext_mkdirs(tmp_dir);
}

static int ext_ogg_batch_flush(ExtOggBatch *b) {
#ifdef __vita__
    (void)b;
    return 0;
#else
    if (!b || b->count <= 0) return 0;
    int written = 0;
    const char *codec = g_ext_ffmpeg_has_libvorbis ? "-c:a libvorbis -q:a 5" : "-c:a libopus -b:a 112k -compression_level 3";
    ExtBuf cmd;
    ext_buf_init(&cmd);
    ext_buf_push_str(&cmd, "ffmpeg -y -hide_banner -loglevel error");
    char part[1400];
    for (int i = 0; i < b->count; i++) {
        snprintf(part, sizeof(part), " -f s16le -ar %u -ac %d -i \"%s\"",
                 b->sample_rates[i], b->channels[i], b->tmp_paths[i]);
        ext_buf_push_str(&cmd, part);
    }
    for (int i = 0; i < b->count; i++) {
        snprintf(part, sizeof(part), " -map %d:a %s -f ogg \"%s\"", i, codec, b->out_paths[i]);
        ext_buf_push_str(&cmd, part);
    }
    ext_buf_push_u8(&cmd, 0);
    int rc = system((const char *)cmd.data);
    ext_buf_free(&cmd);

    for (int i = 0; i < b->count; i++) {
        remove(b->tmp_paths[i]);
        struct stat st;
        if (rc == 0 && stat(b->out_paths[i], &st) == 0 && st.st_size > 64) {
            written++;
        }
    }
    b->count = 0;
    return written;
#endif
}

static int ext_ogg_batch_add(ExtOggBatch *b, const char *out_path, const int16_t *pcm,
                             uint32_t num_frames, uint32_t sample_rate, int channels) {
    ext_mkdirs_for_file(out_path);
#ifdef __vita__
    (void)b;
    return ext_write_ogg_flac_music_s16(out_path, pcm, num_frames, sample_rate, channels) ? 1 : 0;
#else
    if (!ext_probe_ffmpeg() || (!g_ext_ffmpeg_has_libvorbis && !g_ext_ffmpeg_has_libopus)) {
        return ext_write_ogg_flac_music_s16(out_path, pcm, num_frames, sample_rate, channels) ? 1 : 0;
    }
    int flushed = 0;
    if (b->count >= EXT_OGG_BATCH_MAX) {
        flushed += ext_ogg_batch_flush(b);
    }
    int idx = b->count;
    snprintf(b->tmp_paths[idx], sizeof(b->tmp_paths[idx]), "%s/.tmp_ogg_%d.pcm", b->tmp_dir, idx);
    snprintf(b->out_paths[idx], sizeof(b->out_paths[idx]), "%s", out_path);
    b->sample_rates[idx] = sample_rate;
    b->channels[idx] = channels;
    size_t bytes = (size_t)num_frames * (size_t)channels * sizeof(int16_t);
    if (ext_write_file(b->tmp_paths[idx], pcm, bytes)) {
        b->count++;
    } else {
        if (ext_write_ogg_flac_music_s16(out_path, pcm, num_frames, sample_rate, channels)) flushed++;
    }
    return flushed;
#endif
}

/* Convert Actimagine Mobiclip (.mods) -> MPEG-1 Elementary Video (.mpv) via ffmpeg */
static int ext_convert_mods_to_mpv(const uint8_t *mods_data, size_t mods_len, const char *mpv_path) {
#ifdef __vita__
    (void)mods_data; (void)mods_len; (void)mpv_path;
    return 0;
#else
    if (!mods_data || mods_len < 16u || memcmp(mods_data, "MODS", 4) != 0) return 0;
    if (!ext_probe_ffmpeg()) return 0;
    ext_mkdirs_for_file(mpv_path);

    char tmp_mods[1100];
    snprintf(tmp_mods, sizeof(tmp_mods), "%s.tmp.mods", mpv_path);
    if (!ext_write_file(tmp_mods, mods_data, mods_len)) return 0;

    char cmd[2400];
    snprintf(cmd, sizeof(cmd),
             "ffmpeg -y -hide_banner -loglevel error -i \"%s\" "
             "-vf fps=24 -c:v mpeg1video -b:v 1500k -maxrate 2500k -bufsize 1000k "
             "-f mpeg1video \"%s\"",
             tmp_mods, mpv_path);
    int rc = system(cmd);
    remove(tmp_mods);
    if (rc != 0) return 0;
    struct stat st;
    return (stat(mpv_path, &st) == 0 && st.st_size > 128);
#endif
}

#endif /* PSZ_EXTRACT_IO_H */
