/* Shared pure-C runtime ROM decoders for Phantasy Star Zero original DS artwork & pixel-art icons.
 * Used across macOS, Windows, Linux, Web, Android, and PS Vita hosts (zero SDL/OS dependencies).
 * Clean-room compliant: decodes directly from the user's retail ROM at runtime.
 */
#ifndef PSZ_ROM_ICONS_H
#define PSZ_ROM_ICONS_H

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef uint8_t *(*psz_rom_read_fn)(void *ctx, const char *rel_path, size_t *out_len);

static inline uint16_t psz_ri_rd16(const uint8_t *p, size_t off) {
    return (uint16_t)((uint16_t)p[off] | ((uint16_t)p[off + 1] << 8));
}

static inline uint32_t psz_ri_rd32(const uint8_t *p, size_t off) {
    return (uint32_t)p[off] | ((uint32_t)p[off + 1] << 8) |
           ((uint32_t)p[off + 2] << 16) | ((uint32_t)p[off + 3] << 24);
}

static inline uint32_t psz_ri_rgb555_to_argb(uint16_t c) {
    uint32_t r = (uint32_t)(c & 31u);
    uint32_t g = (uint32_t)((c >> 5) & 31u);
    uint32_t b = (uint32_t)((c >> 10) & 31u);
    r = (r << 3) | (r >> 2);
    g = (g << 3) | (g >> 2);
    b = (b << 3) | (b >> 2);
    return 0xff000000u | (r << 16) | (g << 8) | b;
}

/* Convert ARGB8888 (0xAARRGGBB) to little-endian RGBA byte order (0xAABBGGRR) for Web Canvas / GL / Vita */
static inline void psz_rom_argb_to_abgr(uint32_t *px, size_t count) {
    if (!px) return;
    for (size_t i = 0; i < count; i++) {
        uint32_t v = px[i];
        px[i] = (v & 0xff00ff00u) | ((v & 0x00ff0000u) >> 16) | ((v & 0x000000ffu) << 16);
    }
}

/* Decompress PSZ ZPR-wrapped SEGA PRS buffer (XOR 0x95, matches src/arm9/FUN_020c51dc.c) */
static uint8_t *psz_rom_zpr_decompress(const uint8_t *src, size_t src_len, size_t *out_len) {
    if (out_len) *out_len = 0;
    if (!src || src_len < 16 || memcmp(src, "ZPR", 3) != 0) return NULL;
    uint32_t cap = psz_ri_rd32(src, 8);
    if (cap == 0 || cap > 4u * 1024u * 1024u) return NULL;
    uint8_t *out = (uint8_t *)malloc(cap);
    if (!out) return NULL;
    size_t pos = 16, n = 0;
    unsigned bits = 1;
    for (;;) {
        if (bits == 1) {
            if (pos >= src_len) break;
            bits = 256u + (unsigned)(src[pos++] ^ 0x95u);
        }
        int b0 = (int)(bits & 1u);
        bits >>= 1;
        if (b0) {
            if (pos >= src_len || n >= cap) break;
            out[n++] = (uint8_t)(src[pos++] ^ 0x95u);
            continue;
        }
        if (bits == 1) {
            if (pos >= src_len) break;
            bits = 256u + (unsigned)(src[pos++] ^ 0x95u);
        }
        int b1 = (int)(bits & 1u);
        bits >>= 1;
        size_t dist = 0, run = 0;
        if (b1) {
            if (pos + 2 > src_len) break;
            unsigned lo = (unsigned)(src[pos++] ^ 0x95u);
            unsigned hi = (unsigned)(src[pos++] ^ 0x95u);
            unsigned word = lo | (hi << 8);
            if (!word) break;
            dist = 8192u - (word >> 3);
            if (word & 7u) {
                run = 2u + (word & 7u);
            } else {
                if (pos >= src_len) break;
                run = 10u + (unsigned)(src[pos++] ^ 0x95u);
            }
        } else {
            if (bits == 1) {
                if (pos >= src_len) break;
                bits = 256u + (unsigned)(src[pos++] ^ 0x95u);
            }
            int r0 = (int)(bits & 1u); bits >>= 1;
            if (bits == 1) {
                if (pos >= src_len) break;
                bits = 256u + (unsigned)(src[pos++] ^ 0x95u);
            }
            int r1 = (int)(bits & 1u); bits >>= 1;
            if (pos >= src_len) break;
            run = 2u + (size_t)(r0 * 2 + r1);
            dist = 256u - (size_t)(src[pos++] ^ 0x95u);
        }
        if (dist == 0 || dist > n || n + run > cap) break;
        while (run--) {
            out[n] = out[n - dist];
            n++;
        }
    }
    if (out_len) *out_len = n;
    return out;
}

static uint8_t *psz_rom_read_zpr(psz_rom_read_fn read_fn, void *ctx, const char *path, size_t *out_len) {
    if (out_len) *out_len = 0;
    if (!read_fn || !path) return NULL;
    size_t raw_len = 0;
    uint8_t *raw = read_fn(ctx, path, &raw_len);
    if (!raw) return NULL;
    if (raw_len >= 16 && memcmp(raw, "ZPR", 3) == 0) {
        uint8_t *dec = psz_rom_zpr_decompress(raw, raw_len, out_len);
        free(raw);
        return dec;
    }
    if (out_len) *out_len = raw_len;
    return raw;
}

static int psz_rom_load_nclr_pal256(psz_rom_read_fn read_fn, void *ctx, const char *path, uint32_t pal[256]) {
    memset(pal, 0, 256u * sizeof(uint32_t));
    size_t nclr_len = 0;
    uint8_t *nclr = psz_rom_read_zpr(read_fn, ctx, path, &nclr_len);
    if (!nclr || nclr_len < 40) { free(nclr); return 0; }
    size_t ttlp = 0;
    for (size_t i = 0; i + 24 <= nclr_len; i++) {
        if (memcmp(nclr + i, "TTLP", 4) == 0) { ttlp = i; break; }
    }
    if (!ttlp) { free(nclr); return 0; }
    uint32_t pltt_sz  = psz_ri_rd32(nclr, ttlp + 16);
    uint32_t pltt_off = psz_ri_rd32(nclr, ttlp + 20);
    size_t pal_start = ttlp + 8 + (size_t)pltt_off;
    if (pal_start + pltt_sz > nclr_len) { free(nclr); return 0; }
    size_t ncols = pltt_sz / 2;
    if (ncols > 256) ncols = 256;
    for (size_t i = 0; i < ncols; i++) {
        uint16_t c15 = psz_ri_rd16(nclr, pal_start + i * 2);
        pal[i] = (i == 0) ? 0x00000000u : psz_ri_rgb555_to_argb(c15);
    }
    free(nclr);
    return 1;
}

static void psz_rom_blit_ncer_cell_16(uint32_t *strip_argb, int strip_w, int dst_slot,
                                      const uint8_t *ncgr, size_t ncgr_len,
                                      const uint8_t *ncer, size_t ncer_len,
                                      const uint32_t pal[256], int cell_idx) {
    if (!strip_argb || !ncgr || !ncer || cell_idx < 0) return;
    size_t rahc = 0, kbec = 0;
    for (size_t i = 0; i + 32 <= ncgr_len; i++) {
        if (memcmp(ncgr + i, "RAHC", 4) == 0) { rahc = i; break; }
    }
    for (size_t i = 0; i + 24 <= ncer_len; i++) {
        if (memcmp(ncer + i, "KBEC", 4) == 0) { kbec = i; break; }
    }
    if (!rahc || !kbec) return;
    uint32_t tile_off = psz_ri_rd32(ncgr, rahc + 28);
    size_t pix_start = rahc + 8 + (size_t)tile_off;
    if (pix_start >= ncgr_len) return;
    const uint8_t *pix = ncgr + pix_start;
    size_t pix_len = ncgr_len - pix_start;

    uint16_t ncells = psz_ri_rd16(ncer, kbec + 8);
    uint16_t bank_attr = psz_ri_rd16(ncer, kbec + 10);
    uint32_t cell_off = psz_ri_rd32(ncer, kbec + 12);
    uint32_t map_shift = psz_ri_rd32(ncer, kbec + 16);
    if ((uint16_t)cell_idx >= ncells) return;

    size_t cell_stride = (bank_attr & 1u) ? 16u : 8u;
    size_t cells_base = kbec + 8 + (size_t)cell_off;
    size_t oam_base = cells_base + (size_t)ncells * cell_stride;
    size_t cpos = cells_base + (size_t)cell_idx * cell_stride;
    if (cpos + 8 > ncer_len) return;

    uint16_t noam = psz_ri_rd16(ncer, cpos);
    uint32_t ooff = psz_ri_rd32(ncer, cpos + 4);
    static const uint8_t kOamW[4][4] = {
        { 8, 16, 32, 64 }, { 16, 32, 32, 64 }, { 8, 8, 16, 32 }, { 8, 8, 8, 8 }
    };
    static const uint8_t kOamH[4][4] = {
        { 8, 16, 32, 64 }, { 8, 8, 16, 32 }, { 16, 32, 32, 64 }, { 8, 8, 8, 8 }
    };
    for (int oi = (int)noam - 1; oi >= 0; oi--) {
        size_t opos = oam_base + (size_t)ooff + (size_t)oi * 6u;
        if (opos + 6 > ncer_len) continue;
        uint16_t a0 = psz_ri_rd16(ncer, opos);
        uint16_t a1 = psz_ri_rd16(ncer, opos + 2);
        uint16_t a2 = psz_ri_rd16(ncer, opos + 4);
        int oy = (int)(a0 & 0xffu); if (oy >= 128) oy -= 256;
        int ox = (int)(a1 & 0x1ffu); if (ox >= 256) ox -= 512;
        int shape = (a0 >> 14) & 3;
        int sz = (a1 >> 14) & 3;
        int ow = kOamW[shape][sz], oh = kOamH[shape][sz];
        int hflip = (a1 >> 12) & 1;
        int vflip = (a1 >> 13) & 1;
        size_t t_byte = (size_t)((a2 & 0x3ffu) << map_shift) * 32u;
        int tw = ow / 8, th = oh / 8;
        for (int ty = 0; ty < th; ty++) {
            for (int tx = 0; tx < tw; tx++) {
                size_t to = t_byte + (size_t)(ty * tw + tx) * 64u;
                for (int py = 0; py < 8; py++) {
                    for (int px = 0; px < 8; px++) {
                        size_t bo = to + (size_t)(py * 8 + px);
                        if (bo >= pix_len) continue;
                        uint8_t cidx = pix[bo];
                        if (cidx == 0) continue;
                        int lx = tx * 8 + px;
                        int ly = ty * 8 + py;
                        if (hflip) lx = ow - 1 - lx;
                        if (vflip) ly = oh - 1 - ly;
                        int dx = ox + lx;
                        int dy = oy + ly;
                        if (dx >= 0 && dx < 16 && dy >= 0 && dy < 16) {
                            strip_argb[dy * strip_w + dst_slot * 16 + dx] = pal[cidx];
                        }
                    }
                }
            }
        }
    }
}

/* Decode 3x official panoramic Race group illustrations (252x116 ARGB8888 each, caller frees out[r]). */
static int psz_rom_decode_race_art(psz_rom_read_fn read_fn, void *ctx, uint32_t *out_art[3]) {
    out_art[0] = out_art[1] = out_art[2] = NULL;
    size_t pal_len = 0, dec_len = 0;
    uint8_t *pal_buf = read_fn(ctx, "titleseq/chara_create/race/race.ntfp", &pal_len);
    uint8_t *img_buf = psz_rom_read_zpr(read_fn, ctx, "titleseq/chara_create/race/race.ntft", &dec_len);
    if (!pal_buf || pal_len < 1536 || !img_buf || dec_len < 3u * 256u * 256u) {
        free(pal_buf); free(img_buf);
        return 0;
    }
    const int crop_x0 = 2, crop_w = 252, crop_y0 = 26, crop_h = 116;
    for (int r = 0; r < 3; r++) {
        uint32_t *rgba = (uint32_t *)malloc((size_t)(crop_w * crop_h) * sizeof(uint32_t));
        if (!rgba) continue;
        const uint8_t *p = pal_buf + r * 512;
        const uint8_t *pix = img_buf + (size_t)r * 65536u;
        for (int y = 0; y < crop_h; y++) {
            const uint8_t *row = pix + (size_t)(crop_y0 + y) * 256u + (size_t)crop_x0;
            uint32_t alpha = (y >= crop_h - 12) ? (uint32_t)(((crop_h - y) * 255) / 12) : 255u;
            for (int x = 0; x < crop_w; x++) {
                uint8_t idx = row[x];
                uint16_t c15 = (uint16_t)(p[idx * 2] | (p[idx * 2 + 1] << 8));
                uint32_t c32 = psz_ri_rgb555_to_argb(c15);
                uint32_t rr = (c32 >> 16) & 0xffu, gg = (c32 >> 8) & 0xffu, bb = c32 & 0xffu;
                if (rr >= 240u && gg <= 16u && bb >= 240u) {
                    rgba[y * crop_w + x] = 0x00f0f6fcu;
                } else {
                    rgba[y * crop_w + x] = (alpha << 24) | (c32 & 0x00ffffffu);
                }
            }
        }
        out_art[r] = rgba;
    }
    free(pal_buf);
    free(img_buf);
    return (out_art[0] != NULL) ? 1 : 0;
}

/* Decode original DS 24x24 Action & Technique pixel-art icons (bank 0=obs_btlap2a, 1=obs_btlap2b).
 * Returns ARGB8888 buffer (strip_w x 24), caller frees. */
static uint32_t *psz_rom_decode_act_icons(psz_rom_read_fn read_fn, void *ctx, int bank,
                                          int *out_w, int *out_h) {
    if (out_w) *out_w = 0;
    if (out_h) *out_h = 0;
    if (bank < 0 || bank > 1) return NULL;
    uint32_t pal[256];
    if (!psz_rom_load_nclr_pal256(read_fn, ctx, "sprite/mainmenu/obs_btlcom.NCLR", pal)) {
        if (!psz_rom_load_nclr_pal256(read_fn, ctx, "sprite/obs_btlcom.NCLR", pal)) return NULL;
    }
    static const char *const kBanks[2] = {
        "sprite/actplt/obs_btlap2a.NCGR",
        "sprite/actplt/obs_btlap2b.NCGR"
    };
    size_t ncgr_len = 0;
    uint8_t *ncgr = psz_rom_read_zpr(read_fn, ctx, kBanks[bank], &ncgr_len);
    if (!ncgr || ncgr_len < 40) { free(ncgr); return NULL; }
    size_t rahc = 0;
    for (size_t i = 0; i + 32 <= ncgr_len; i++) {
        if (memcmp(ncgr + i, "RAHC", 4) == 0) { rahc = i; break; }
    }
    if (!rahc) { free(ncgr); return NULL; }
    uint32_t tile_sz  = psz_ri_rd32(ncgr, rahc + 24);
    uint32_t tile_off = psz_ri_rd32(ncgr, rahc + 28);
    size_t tstart = rahc + 8 + (size_t)tile_off;
    if (tstart + tile_sz > ncgr_len || tile_sz < 1024u) { free(ncgr); return NULL; }

    int ncells = (int)(tile_sz / 1024u);
    int strip_w = ncells * 24;
    uint32_t *rgba = (uint32_t *)calloc((size_t)strip_w * 24u, sizeof(uint32_t));
    if (rgba) {
        const uint8_t *tiles = ncgr + tstart;
        for (int ci = 0; ci < ncells; ci++) {
            const uint8_t *cell = tiles + (size_t)ci * 1024u;
            for (int tyi = 0; tyi < 3; tyi++) {
                for (int txi = 0; txi < 3; txi++) {
                    const uint8_t *tile = cell + (size_t)(tyi * 4 + txi) * 64u;
                    for (int py = 0; py < 8; py++) {
                        int dy = tyi * 8 + py;
                        uint32_t *dst_row = rgba + (size_t)dy * (size_t)strip_w + (size_t)(ci * 24 + txi * 8);
                        for (int px = 0; px < 8; px++) {
                            uint8_t cidx = tile[py * 8 + px];
                            dst_row[px] = (cidx == 0) ? 0x00000000u : pal[cidx];
                        }
                    }
                }
            }
        }
        if (out_w) *out_w = strip_w;
        if (out_h) *out_h = 24;
    }
    free(ncgr);
    return rgba;
}

/* Decode 27-slot 16x16 Equip / Item / Badge / Star / Class Compatibility pixel-art icon strip (432x16 ARGB8888):
 *   0..8:   obs_btlcom cells 32..40 (Sword, Gun, Wand, Armor, Unit, Mag, Consumable, Special, Meseta)
 *   9..12:  obs_menucom cells 56..59 (Fortified red Sword, Gun, Wand, Armor)
 *   13..14: obs_menulr cells 45..46 (Blue [E] equipped, Red [X] cannot equip/use)
 *   15..17: obs_menulr cells 40..42 (Gold star, Dark star, Red 6-7* star)
 *   18:     obs_menulr cell 76 (Disabled class badge)
 *   19..25: obs_menulr cells 77..83 (HH, NH, CH, HR, CR, HF, NF class badges)
 *   26:     obs_menulr cell 92 (Active-player blue class highlight frame) */
static uint32_t *psz_rom_decode_menu_icons(psz_rom_read_fn read_fn, void *ctx,
                                           int *out_w, int *out_h) {
    if (out_w) *out_w = 0;
    if (out_h) *out_h = 0;
    uint32_t pal[256];
    if (!psz_rom_load_nclr_pal256(read_fn, ctx, "sprite/obs_btlcom.NCLR", pal)) return NULL;

    const int nslots = 27;
    const int strip_w = nslots * 16;
    uint32_t *rgba = (uint32_t *)calloc((size_t)strip_w * 16u, sizeof(uint32_t));
    if (!rgba) return NULL;

    {
        size_t gl = 0, cl = 0;
        uint8_t *g = psz_rom_read_zpr(read_fn, ctx, "sprite/obs_btlcom.NCGR", &gl);
        uint8_t *c = psz_rom_read_zpr(read_fn, ctx, "sprite/obs_btlcom.NCER", &cl);
        if (g && c) {
            for (int i = 0; i < 9; i++) psz_rom_blit_ncer_cell_16(rgba, strip_w, i, g, gl, c, cl, pal, 32 + i);
        }
        free(g); free(c);
    }
    {
        size_t gl = 0, cl = 0;
        uint8_t *g = psz_rom_read_zpr(read_fn, ctx, "sprite/obs_menucom.NCGR", &gl);
        uint8_t *c = psz_rom_read_zpr(read_fn, ctx, "sprite/obs_menucom.NCER", &cl);
        if (g && c) {
            for (int i = 0; i < 4; i++) psz_rom_blit_ncer_cell_16(rgba, strip_w, 9 + i, g, gl, c, cl, pal, 56 + i);
        }
        free(g); free(c);
    }
    {
        size_t gl = 0, cl = 0;
        uint8_t *g = psz_rom_read_zpr(read_fn, ctx, "sprite/menu/obs_menulr.NCGR", &gl);
        uint8_t *c = psz_rom_read_zpr(read_fn, ctx, "sprite/menu/obs_menulr.NCER", &cl);
        if (g && c) {
            static const int kLrCells[14] = { 45, 46, 40, 41, 42, 76, 77, 78, 79, 80, 81, 82, 83, 92 };
            for (int i = 0; i < 14; i++) psz_rom_blit_ncer_cell_16(rgba, strip_w, 13 + i, g, gl, c, cl, pal, kLrCells[i]);
        }
        free(g); free(c);
    }
    if (out_w) *out_w = strip_w;
    if (out_h) *out_h = 16;
    return rgba;
}

#endif /* PSZ_ROM_ICONS_H */
