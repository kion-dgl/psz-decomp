/* Clean-room Phantasy Star Zero Asset Extractor — 2D & 3D Texture Decoders -> PNG.
 *
 * Supports:
 *   - NSBTX (BTX0) & embedded NSBMD (TEX0): all 7 Nintendo DS VRAM texture formats
 *     (A3I5, 4-color, 16-color, 256-color, 4x4-texel compressed, A5I3, Direct 16-bit)
 *   - NCGR + NCLR + NSCR: 2D tiled/linear graphics, palettes, and composed screens
 *   - NTFT + NTFP: 2D event backgrounds, character portraits, title & char-create art
 *   - NFTR: DS bitmap font glyph atlas
 */
#ifndef PSZ_EXTRACT_TEX_H
#define PSZ_EXTRACT_TEX_H

#include "psz_extract_io.h"

static inline void ext_rgb555_to_rgba(uint16_t c, uint8_t a, uint8_t out[4]) {
    uint32_t r = (c & 0x1fu);
    uint32_t g = ((c >> 5) & 0x1fu);
    uint32_t b = ((c >> 10) & 0x1fu);
    out[0] = (uint8_t)((r << 3) | (r >> 2));
    out[1] = (uint8_t)((g << 3) | (g >> 2));
    out[2] = (uint8_t)((b << 3) | (b >> 2));
    out[3] = a;
}

/* ---- Nitro 3D Dictionary Reader (used by TEX0, MDL0, JNT0) ---- */
typedef struct {
    int            count;
    uint16_t       entry_size;
    const uint8_t *entries;
    const uint8_t *names; /* count * 16 bytes */
} ExtN3dDict;

static int ext_parse_n3d_dict(const uint8_t *base, size_t max_len, ExtN3dDict *d) {
    memset(d, 0, sizeof(*d));
    if (!base || max_len < 12u) return 0;
    uint8_t count = base[1];
    uint16_t ofs_entries = ext_r16(base + 6);
    if ((size_t)ofs_entries + 4u > max_len) return 0;
    uint16_t entry_size = ext_r16(base + ofs_entries + 0);
    uint16_t ofs_names  = ext_r16(base + ofs_entries + 2);
    size_t entries_off = (size_t)ofs_entries + 4u;
    size_t names_off   = (size_t)ofs_entries + (size_t)ofs_names;
    if (entries_off + (size_t)count * (size_t)entry_size > max_len) return 0;
    if (names_off + (size_t)count * 16u > max_len) return 0;
    d->count = (int)count;
    d->entry_size = entry_size;
    d->entries = base + entries_off;
    d->names = base + names_off;
    return 1;
}

static void ext_n3d_dict_name(const ExtN3dDict *d, int i, char out[17]) {
    memcpy(out, d->names + (size_t)i * 16u, 16);
    out[16] = '\0';
    for (int k = 15; k >= 0; k--) {
        if (out[k] == ' ' || out[k] == '\0') out[k] = '\0';
        else break;
    }
}

/* ---- TEX0 / BTX0 Bank ---- */
typedef struct {
    char     name[17];
    uint32_t tex_param;
    int      width;
    int      height;
    int      fmt;
    int      color0_trans;
    uint32_t data_off;
} ExtTexEntry;

typedef struct {
    char     name[17];
    uint32_t data_off;
    uint16_t flag;
} ExtPalEntry;

typedef struct {
    const uint8_t *tex0;
    size_t         tex0_len;
    const uint8_t *tex_data;
    size_t         tex_data_len;
    const uint8_t *tex4x4_data;
    size_t         tex4x4_data_len;
    const uint8_t *tex4x4_idx;
    size_t         tex4x4_idx_len;
    const uint8_t *pal_data;
    size_t         pal_data_len;
    ExtTexEntry   *textures;
    int            tex_count;
    ExtPalEntry   *palettes;
    int            pal_count;
} ExtTexBank;

static void ext_tex_bank_free(ExtTexBank *b) {
    free(b->textures);
    free(b->palettes);
    memset(b, 0, sizeof(*b));
}

static int ext_parse_tex0_block(const uint8_t *tex0, size_t tex0_len, ExtTexBank *out) {
    memset(out, 0, sizeof(*out));
    if (!tex0 || tex0_len < 0x3cu || memcmp(tex0, "TEX0", 4) != 0) return 0;
    uint32_t bsz = ext_r32(tex0 + 4);
    if (bsz > 0 && bsz < tex0_len) tex0_len = bsz;

    uint16_t tex_info_off    = ext_r16(tex0 + 0x0e);
    uint32_t tex_data_off    = ext_r32(tex0 + 0x14);
    uint32_t tex4x4_data_off = ext_r32(tex0 + 0x24);
    uint32_t tex4x4_idx_off  = ext_r32(tex0 + 0x28);
    uint32_t pal_info_off    = ext_r32(tex0 + 0x34);
    uint32_t pal_data_off    = ext_r32(tex0 + 0x38);

    out->tex0 = tex0;
    out->tex0_len = tex0_len;
    if (tex_data_off < tex0_len)    { out->tex_data = tex0 + tex_data_off;       out->tex_data_len = tex0_len - tex_data_off; }
    if (tex4x4_data_off < tex0_len) { out->tex4x4_data = tex0 + tex4x4_data_off; out->tex4x4_data_len = tex0_len - tex4x4_data_off; }
    if (tex4x4_idx_off < tex0_len)  { out->tex4x4_idx = tex0 + tex4x4_idx_off;   out->tex4x4_idx_len = tex0_len - tex4x4_idx_off; }
    if (pal_data_off < tex0_len)    { out->pal_data = tex0 + pal_data_off;       out->pal_data_len = tex0_len - pal_data_off; }

    ExtN3dDict td;
    if (tex_info_off < tex0_len && ext_parse_n3d_dict(tex0 + tex_info_off, tex0_len - tex_info_off, &td) && td.entry_size >= 8) {
        out->textures = (ExtTexEntry *)calloc((size_t)(td.count ? td.count : 1), sizeof(ExtTexEntry));
        if (!out->textures) return 0;
        out->tex_count = td.count;
        for (int i = 0; i < td.count; i++) {
            ExtTexEntry *te = &out->textures[i];
            ext_n3d_dict_name(&td, i, te->name);
            uint32_t tp = ext_r32(td.entries + (size_t)i * td.entry_size);
            te->tex_param = tp;
            te->data_off = (tp & 0xffffu) << 3;
            te->width = 8 << ((tp >> 20) & 7u);
            te->height = 8 << ((tp >> 23) & 7u);
            te->fmt = (int)((tp >> 26) & 7u);
            te->color0_trans = (int)((tp >> 29) & 1u);
        }
    }

    ExtN3dDict pd;
    if (pal_info_off < tex0_len && ext_parse_n3d_dict(tex0 + pal_info_off, tex0_len - pal_info_off, &pd) && pd.entry_size >= 4) {
        out->palettes = (ExtPalEntry *)calloc((size_t)(pd.count ? pd.count : 1), sizeof(ExtPalEntry));
        if (!out->palettes) { ext_tex_bank_free(out); return 0; }
        out->pal_count = pd.count;
        for (int i = 0; i < pd.count; i++) {
            ExtPalEntry *pe = &out->palettes[i];
            ext_n3d_dict_name(&pd, i, pe->name);
            pe->data_off = (uint32_t)ext_r16(pd.entries + (size_t)i * pd.entry_size + 0) << 3;
            pe->flag = ext_r16(pd.entries + (size_t)i * pd.entry_size + 2);
        }
    }
    return out->tex_count > 0;
}

static int ext_parse_btx0(const uint8_t *btx, size_t btx_len, ExtTexBank *out) {
    memset(out, 0, sizeof(*out));
    if (!btx || btx_len < 20u) return 0;
    if (memcmp(btx, "BTX0", 4) == 0) {
        uint16_t nblk = ext_r16(btx + 14);
        if (nblk < 1 || 16u + (size_t)nblk * 4u > btx_len) return 0;
        for (int i = 0; i < (int)nblk; i++) {
            uint32_t bo = ext_r32(btx + 16u + (size_t)i * 4u);
            if (bo + 8u <= btx_len && memcmp(btx + bo, "TEX0", 4) == 0) {
                return ext_parse_tex0_block(btx + bo, btx_len - bo, out);
            }
        }
    } else if (memcmp(btx, "BMD0", 4) == 0) {
        uint16_t nblk = ext_r16(btx + 14);
        if (nblk >= 2 && 16u + (size_t)nblk * 4u <= btx_len) {
            for (int i = 0; i < (int)nblk; i++) {
                uint32_t bo = ext_r32(btx + 16u + (size_t)i * 4u);
                if (bo + 8u <= btx_len && memcmp(btx + bo, "TEX0", 4) == 0) {
                    return ext_parse_tex0_block(btx + bo, btx_len - bo, out);
                }
            }
        }
    }
    return 0;
}

static int ext_tex_bank_find_tex(const ExtTexBank *b, const char *name) {
    if (!b || !name || !name[0]) return -1;
    for (int i = 0; i < b->tex_count; i++) {
        if (strcmp(b->textures[i].name, name) == 0) return i;
    }
    return -1;
}

static int ext_tex_bank_find_pal(const ExtTexBank *b, const char *pal_name, const char *tex_name) {
    if (!b || b->pal_count <= 0) return -1;
    if (pal_name && pal_name[0]) {
        for (int i = 0; i < b->pal_count; i++) {
            if (strcmp(b->palettes[i].name, pal_name) == 0) return i;
        }
    }
    if (tex_name && tex_name[0]) {
        /* 1. Exact match with tex_name or tex_name + "_pl" */
        char cand[24];
        snprintf(cand, sizeof(cand), "%s_pl", tex_name);
        for (int i = 0; i < b->pal_count; i++) {
            if (strcmp(b->palettes[i].name, tex_name) == 0 || strcmp(b->palettes[i].name, cand) == 0) return i;
        }
        /* 2. Prefix match */
        size_t tl = strlen(tex_name);
        int best = -1, best_len = 0;
        for (int i = 0; i < b->pal_count; i++) {
            size_t pl = strlen(b->palettes[i].name);
            int k = 0;
            while ((size_t)k < tl && (size_t)k < pl && tex_name[k] == b->palettes[i].name[k]) k++;
            if (k > best_len) { best_len = k; best = i; }
        }
        if (best >= 0 && best_len >= 3) return best;
    }
    return 0;
}

static inline uint16_t ext_pal_u16(const ExtTexBank *b, uint32_t byte_off) {
    if (!b->pal_data || byte_off + 2u > b->pal_data_len) return 0;
    return ext_r16(b->pal_data + byte_off);
}

/* Decode texture `ti` with palette `pi` (ignored for format 7) into newly allocated RGBA8888 buffer */
static uint8_t *ext_btx_decode_rgba(const ExtTexBank *b, int ti, int pi, int *out_w, int *out_h) {
    if (!b || ti < 0 || ti >= b->tex_count) return NULL;
    const ExtTexEntry *te = &b->textures[ti];
    int w = te->width, h = te->height;
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024) return NULL;
    uint8_t *rgba = (uint8_t *)calloc((size_t)w * (size_t)h * 4u, 1);
    if (!rgba) return NULL;

    uint32_t pal_off = (pi >= 0 && pi < b->pal_count) ? b->palettes[pi].data_off : 0u;
    int npix = w * h;

    switch (te->fmt) {
    case 1: /* A3I5 (8-bit: low 5 = color index 0..31, high 3 = alpha 0..7) */
        for (int i = 0; i < npix; i++) {
            uint32_t ao = te->data_off + (uint32_t)i;
            uint8_t v = (b->tex_data && ao < b->tex_data_len) ? b->tex_data[ao] : 0u;
            uint32_t ci = v & 31u;
            uint8_t a3 = (uint8_t)(v >> 5);
            uint8_t a8 = (uint8_t)((a3 << 5) | (a3 << 2) | (a3 >> 1));
            ext_rgb555_to_rgba(ext_pal_u16(b, pal_off + ci * 2u), a8, rgba + (size_t)i * 4u);
        }
        break;
    case 2: /* 4-color (2bpp) */
        for (int i = 0; i < npix; i++) {
            uint32_t ao = te->data_off + (uint32_t)(i >> 2);
            uint8_t v = (b->tex_data && ao < b->tex_data_len) ? b->tex_data[ao] : 0u;
            uint32_t ci = (v >> ((i & 3) * 2)) & 3u;
            uint8_t a = (ci == 0 && te->color0_trans) ? 0u : 255u;
            ext_rgb555_to_rgba(ext_pal_u16(b, pal_off + ci * 2u), a, rgba + (size_t)i * 4u);
        }
        break;
    case 3: /* 16-color (4bpp) */
        for (int i = 0; i < npix; i++) {
            uint32_t ao = te->data_off + (uint32_t)(i >> 1);
            uint8_t v = (b->tex_data && ao < b->tex_data_len) ? b->tex_data[ao] : 0u;
            uint32_t ci = (i & 1) ? (v >> 4) : (v & 15u);
            uint8_t a = (ci == 0 && te->color0_trans) ? 0u : 255u;
            ext_rgb555_to_rgba(ext_pal_u16(b, pal_off + ci * 2u), a, rgba + (size_t)i * 4u);
        }
        break;
    case 4: /* 256-color (8bpp) */
        for (int i = 0; i < npix; i++) {
            uint32_t ao = te->data_off + (uint32_t)i;
            uint8_t ci = (b->tex_data && ao < b->tex_data_len) ? b->tex_data[ao] : 0u;
            uint8_t a = (ci == 0 && te->color0_trans) ? 0u : 255u;
            ext_rgb555_to_rgba(ext_pal_u16(b, pal_off + (uint32_t)ci * 2u), a, rgba + (size_t)i * 4u);
        }
        break;
    case 5: /* 4x4 texel compressed */ {
        int bx_cnt = w >> 2, by_cnt = h >> 2;
        for (int by = 0; by < by_cnt; by++) {
            for (int bx = 0; bx < bx_cnt; bx++) {
                uint32_t bidx = (uint32_t)(by * bx_cnt + bx);
                uint32_t toff = te->data_off + bidx * 4u;
                uint32_t ioff = (te->data_off >> 1) + bidx * 2u;
                uint32_t bits = (b->tex4x4_data && toff + 4u <= b->tex4x4_data_len)
                                ? ext_r32(b->tex4x4_data + toff) : 0u;
                uint16_t pinfo = (b->tex4x4_idx && ioff + 2u <= b->tex4x4_idx_len)
                                 ? ext_r16(b->tex4x4_idx + ioff) : 0u;
                uint32_t pbase = pal_off + ((uint32_t)(pinfo & 0x3fffu) << 2);
                int mode = (pinfo >> 14) & 3;
                uint8_t c[4][4];
                ext_rgb555_to_rgba(ext_pal_u16(b, pbase + 0u), 255u, c[0]);
                ext_rgb555_to_rgba(ext_pal_u16(b, pbase + 2u), 255u, c[1]);
                if (mode == 0) {
                    ext_rgb555_to_rgba(ext_pal_u16(b, pbase + 4u), 255u, c[2]);
                    memset(c[3], 0, 4);
                } else if (mode == 1) {
                    for (int k = 0; k < 3; k++) c[2][k] = (uint8_t)(((int)c[0][k] + (int)c[1][k]) >> 1);
                    c[2][3] = 255u;
                    memset(c[3], 0, 4);
                } else if (mode == 2) {
                    ext_rgb555_to_rgba(ext_pal_u16(b, pbase + 4u), 255u, c[2]);
                    ext_rgb555_to_rgba(ext_pal_u16(b, pbase + 6u), 255u, c[3]);
                } else {
                    for (int k = 0; k < 3; k++) {
                        c[2][k] = (uint8_t)(((int)c[0][k] * 5 + (int)c[1][k] * 3) >> 3);
                        c[3][k] = (uint8_t)(((int)c[0][k] * 3 + (int)c[1][k] * 5) >> 3);
                    }
                    c[2][3] = 255u;
                    c[3][3] = 255u;
                }
                for (int ty = 0; ty < 4; ty++) {
                    for (int tx = 0; tx < 4; tx++) {
                        uint32_t sel = (bits >> ((ty * 4 + tx) * 2)) & 3u;
                        memcpy(rgba + ((size_t)(by * 4 + ty) * (size_t)w + (size_t)(bx * 4 + tx)) * 4u, c[sel], 4);
                    }
                }
            }
        }
        break;
    }
    case 6: /* A5I3 (8-bit: low 3 = color index 0..7, high 5 = alpha 0..31) */
        for (int i = 0; i < npix; i++) {
            uint32_t ao = te->data_off + (uint32_t)i;
            uint8_t v = (b->tex_data && ao < b->tex_data_len) ? b->tex_data[ao] : 0u;
            uint32_t ci = v & 7u;
            uint8_t a5 = (uint8_t)(v >> 3);
            uint8_t a8 = (uint8_t)((a5 << 3) | (a5 >> 2));
            ext_rgb555_to_rgba(ext_pal_u16(b, pal_off + ci * 2u), a8, rgba + (size_t)i * 4u);
        }
        break;
    case 7: /* Direct 16-bit (RGBA1555) */
        for (int i = 0; i < npix; i++) {
            uint32_t ao = te->data_off + (uint32_t)i * 2u;
            uint16_t v = (b->tex_data && ao + 2u <= b->tex_data_len) ? ext_r16(b->tex_data + ao) : 0u;
            ext_rgb555_to_rgba(v, (v & 0x8000u) ? 255u : 0u, rgba + (size_t)i * 4u);
        }
        break;
    default:
        free(rgba);
        return NULL;
    }

    *out_w = w;
    *out_h = h;
    return rgba;
}

/* ---- 2D NCLR Palette Parser ---- */
typedef struct {
    uint16_t colors[256 * 16];
    int      count;
    int      is_8bpp;
} ExtNclr;

static int ext_parse_nclr(const uint8_t *data, size_t len, ExtNclr *out) {
    memset(out, 0, sizeof(*out));
    if (!data || len < 32u || memcmp(data, "RLCN", 4) != 0) return 0;
    size_t off = ext_r16(data + 12);
    if (off + 24u > len || memcmp(data + off, "TTLP", 4) != 0) return 0;
    uint32_t fmt = ext_r32(data + off + 8);
    uint32_t pal_sz = ext_r32(data + off + 16);
    uint32_t data_off = ext_r32(data + off + 20);
    size_t pstart = off + 8u + data_off;
    if (pstart >= len) return 0;
    if (pstart + pal_sz > len) pal_sz = (uint32_t)(len - pstart);
    int n = (int)(pal_sz / 2u);
    if (n > 256 * 16) n = 256 * 16;
    for (int i = 0; i < n; i++) out->colors[i] = ext_r16(data + pstart + (size_t)i * 2u);
    out->count = n;
    out->is_8bpp = (fmt == 4u) ? 1 : 0;
    return n > 0;
}

/* ---- 2D NCGR Tile Sheet Parser ---- */
typedef struct {
    const uint8_t *tiles;
    size_t         tiles_len;
    int            tiles_x;
    int            tiles_y;
    int            is_8bpp;
    int            linear;
} ExtNcgr;

static int ext_parse_ncgr(const uint8_t *data, size_t len, ExtNcgr *out) {
    memset(out, 0, sizeof(*out));
    if (!data || len < 48u || memcmp(data, "RGCN", 4) != 0) return 0;
    size_t off = ext_r16(data + 12);
    if (off + 32u > len || memcmp(data + off, "RAHC", 4) != 0) return 0;
    uint16_t ty = ext_r16(data + off + 8);
    uint16_t tx = ext_r16(data + off + 10);
    uint32_t fmt = ext_r32(data + off + 12);
    uint32_t tile_flag = ext_r32(data + off + 20);
    uint32_t tsz = ext_r32(data + off + 24);
    uint32_t toff = ext_r32(data + off + 28);
    size_t tstart = off + 8u + toff;
    if (tstart >= len) return 0;
    if (tstart + tsz > len) tsz = (uint32_t)(len - tstart);

    out->tiles = data + tstart;
    out->tiles_len = tsz;
    out->is_8bpp = (fmt == 4u) ? 1 : 0;
    out->linear = (tile_flag & 1u) != 0;
    size_t bpt = out->is_8bpp ? 64u : 32u;
    size_t ntiles = tsz / bpt;
    if (ntiles == 0) return 0;
    if (tx == 0xffffu || ty == 0xffffu || tx == 0 || ty == 0) {
        /* 1D sprite sheet -> arrange cleanly as 16 tiles wide (128px) */
        out->tiles_x = (ntiles >= 16u) ? 16 : (int)ntiles;
        out->tiles_y = (int)((ntiles + (size_t)out->tiles_x - 1u) / (size_t)out->tiles_x);
    } else {
        out->tiles_x = (int)tx;
        out->tiles_y = (int)ty;
    }
    return 1;
}

static uint8_t *ext_decode_ncgr_rgba(const ExtNcgr *g, const ExtNclr *pal, int *out_w, int *out_h) {
    int w = g->tiles_x * 8, h = g->tiles_y * 8;
    if (w <= 0 || h <= 0 || w > 2048 || h > 4096) return NULL;
    uint8_t *rgba = (uint8_t *)calloc((size_t)w * (size_t)h * 4u, 1);
    if (!rgba) return NULL;

    for (int ty = 0; ty < g->tiles_y; ty++) {
        for (int tx = 0; tx < g->tiles_x; tx++) {
            size_t tidx = (size_t)ty * (size_t)g->tiles_x + (size_t)tx;
            for (int py = 0; py < 8; py++) {
                for (int px = 0; px < 8; px++) {
                    int sx = tx * 8 + px, sy = ty * 8 + py;
                    uint32_t ci = 0;
                    if (g->linear) {
                        size_t pi = (size_t)sy * (size_t)w + (size_t)sx;
                        if (g->is_8bpp) {
                            if (pi < g->tiles_len) ci = g->tiles[pi];
                        } else {
                            if ((pi >> 1) < g->tiles_len) {
                                uint8_t b = g->tiles[pi >> 1];
                                ci = (pi & 1u) ? (b >> 4) : (b & 15u);
                            }
                        }
                    } else {
                        if (g->is_8bpp) {
                            size_t bo = tidx * 64u + (size_t)py * 8u + (size_t)px;
                            if (bo < g->tiles_len) ci = g->tiles[bo];
                        } else {
                            size_t bo = tidx * 32u + (size_t)py * 4u + (size_t)(px >> 1);
                            if (bo < g->tiles_len) {
                                uint8_t b = g->tiles[bo];
                                ci = (px & 1) ? (b >> 4) : (b & 15u);
                            }
                        }
                    }
                    uint8_t *dst = rgba + ((size_t)sy * (size_t)w + (size_t)sx) * 4u;
                    if (ci == 0) {
                        dst[0] = dst[1] = dst[2] = dst[3] = 0;
                    } else if (pal && (int)ci < pal->count) {
                        ext_rgb555_to_rgba(pal->colors[ci], 255u, dst);
                    } else {
                        uint8_t gv = (uint8_t)(g->is_8bpp ? ci : (ci * 17u));
                        dst[0] = dst[1] = dst[2] = gv; dst[3] = 255u;
                    }
                }
            }
        }
    }
    *out_w = w; *out_h = h;
    return rgba;
}

/* Compose NSCR tilemap + NCGR tiles + NCLR palette into full 2D screen RGBA8888 */
static uint8_t *ext_decode_nscr_rgba(const uint8_t *nscr, size_t nscr_len,
                                     const ExtNcgr *g, const ExtNclr *pal,
                                     int *out_w, int *out_h) {
    if (!nscr || nscr_len < 36u || memcmp(nscr, "RCSN", 4) != 0) return NULL;
    size_t off = ext_r16(nscr + 12);
    if (off + 20u > nscr_len || memcmp(nscr + off, "NRCS", 4) != 0) return NULL;
    int w = (int)ext_r16(nscr + off + 8);
    int h = (int)ext_r16(nscr + off + 10);
    uint32_t msz = ext_r32(nscr + off + 16);
    size_t moff = off + 20u;
    if (w <= 0 || h <= 0 || w > 1024 || h > 1024 || moff + msz > nscr_len) return NULL;

    uint8_t *rgba = (uint8_t *)calloc((size_t)w * (size_t)h * 4u, 1);
    if (!rgba) return NULL;
    int cols = w / 8, rows = h / 8;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            size_t eidx = (size_t)r * (size_t)cols + (size_t)c;
            if (eidx * 2u + 2u > msz) continue;
            uint16_t entry = ext_r16(nscr + moff + eidx * 2u);
            uint32_t tid   = entry & 0x03ffu;
            int hflip      = (entry >> 10) & 1;
            int vflip      = (entry >> 11) & 1;
            uint32_t pbank = (entry >> 12) & 15u;
            for (int py = 0; py < 8; py++) {
                for (int px = 0; px < 8; px++) {
                    int fx = hflip ? (7 - px) : px;
                    int fy = vflip ? (7 - py) : py;
                    uint32_t ci = 0;
                    if (g->is_8bpp) {
                        size_t bo = (size_t)tid * 64u + (size_t)fy * 8u + (size_t)fx;
                        if (bo < g->tiles_len) ci = g->tiles[bo];
                    } else {
                        size_t bo = (size_t)tid * 32u + (size_t)fy * 4u + (size_t)(fx >> 1);
                        if (bo < g->tiles_len) {
                            uint8_t b = g->tiles[bo];
                            ci = (fx & 1) ? (b >> 4) : (b & 15u);
                        }
                    }
                    uint8_t *dst = rgba + ((size_t)(r * 8 + py) * (size_t)w + (size_t)(c * 8 + px)) * 4u;
                    if (ci == 0) {
                        if (pal && pal->count > 0) ext_rgb555_to_rgba(pal->colors[0], 0u, dst);
                    } else if (pal) {
                        uint32_t pcol = g->is_8bpp ? (pbank * 256u + ci) : (pbank * 16u + ci);
                        if ((int)pcol >= pal->count) pcol = ci % (uint32_t)(pal->count ? pal->count : 1);
                        ext_rgb555_to_rgba(pal->colors[pcol], 255u, dst);
                    } else {
                        uint8_t gv = (uint8_t)(g->is_8bpp ? ci : (ci * 17u));
                        dst[0] = dst[1] = dst[2] = gv; dst[3] = 255u;
                    }
                }
            }
        }
    }
    *out_w = w; *out_h = h;
    return rgba;
}

/* ---- 2D NTFT + NTFP Portrait / Event Background Decoder ---- */
static uint8_t *ext_decode_ntft_rgba(const uint8_t *ntft, size_t ntft_len,
                                     const uint8_t *ntfp, size_t ntfp_len,
                                     int *out_w, int *out_h) {
    if (!ntft || ntft_len == 0) return NULL;
    int is_4bpp = (ntfp && ntfp_len > 0 && ntfp_len <= 32u);
    int npix = is_4bpp ? (int)(ntft_len * 2u) : (int)ntft_len;
    int w = 256;
    if (npix < 256 * 32) {
        if (npix % 128 == 0) w = 128;
        else if (npix % 64 == 0) w = 64;
        else w = 32;
    } else if (npix % 256 != 0) {
        if (npix % 128 == 0) w = 128;
        else if (npix % 64 == 0) w = 64;
    }
    int h = npix / w;
    if (h <= 0) return NULL;
    /* Event character / title NTFP palettes of 576 bytes = 64B (32-color outline) + 512B (256-color body) */
    const uint8_t *pal_ptr = ntfp;
    size_t pal_bytes = ntfp_len;
    if (ntfp && ntfp_len == 576u) {
        pal_ptr = ntfp + 64u;
        pal_bytes = 512u;
    }
    int pcnt = pal_ptr ? (int)(pal_bytes / 2u) : 0;

    uint8_t *rgba = (uint8_t *)calloc((size_t)w * (size_t)h * 4u, 1);
    if (!rgba) return NULL;
    for (int i = 0; i < w * h; i++) {
        uint32_t ci;
        if (is_4bpp) {
            uint8_t b = ntft[i >> 1];
            ci = (i & 1) ? (b >> 4) : (b & 15u);
        } else {
            ci = ntft[i];
        }
        uint8_t *dst = rgba + (size_t)i * 4u;
        if (ci == 0) {
            dst[0] = dst[1] = dst[2] = dst[3] = 0;
        } else if (pal_ptr && (int)ci < pcnt) {
            ext_rgb555_to_rgba(ext_r16(pal_ptr + (size_t)ci * 2u), 255u, dst);
        } else {
            uint8_t gv = (uint8_t)(is_4bpp ? ci * 17u : ci);
            dst[0] = dst[1] = dst[2] = gv; dst[3] = 255u;
        }
    }
    *out_w = w; *out_h = h;
    return rgba;
}

/* ---- 2D NFTR Bitmap Font Atlas Decoder ---- */
static uint8_t *ext_decode_nftr_rgba(const uint8_t *nftr, size_t len, int *out_w, int *out_h) {
    if (!nftr || len < 48u || memcmp(nftr, "RTFN", 4) != 0) return NULL;
    size_t off = ext_r16(nftr + 12);
    size_t plgc = 0;
    while (off + 8u <= len) {
        uint32_t bsz = ext_r32(nftr + off + 4);
        if (memcmp(nftr + off, "PLGC", 4) == 0) { plgc = off; break; }
        if (bsz < 8u || off + bsz > len) break;
        off += bsz;
    }
    if (!plgc || plgc + 16u > len) return NULL;
    uint32_t bsz = ext_r32(nftr + plgc + 4);
    int cw = nftr[plgc + 8];
    int ch = nftr[plgc + 9];
    int gsz = (int)ext_r16(nftr + plgc + 10);
    int bpp = nftr[plgc + 14];
    if (cw <= 0 || ch <= 0 || gsz <= 0 || bpp <= 0 || bpp > 8) return NULL;
    size_t gdata_off = plgc + 16u;
    size_t gdata_len = (plgc + bsz <= len) ? (plgc + bsz - gdata_off) : (len - gdata_off);
    int nglyphs = (int)(gdata_len / (size_t)gsz);
    if (nglyphs <= 0) return NULL;
    int cols = 32;
    int rows = (nglyphs + cols - 1) / cols;
    int w = cols * cw, h = rows * ch;
    uint8_t *rgba = (uint8_t *)calloc((size_t)w * (size_t)h * 4u, 1);
    if (!rgba) return NULL;
    int maxv = (1 << bpp) - 1;
    for (int gi = 0; gi < nglyphs; gi++) {
        const uint8_t *g = nftr + gdata_off + (size_t)gi * (size_t)gsz;
        int gx = (gi % cols) * cw, gy = (gi / cols) * ch;
        int bitpos = 0;
        for (int y = 0; y < ch; y++) {
            for (int x = 0; x < cw; x++) {
                int v = 0;
                for (int b = 0; b < bpp; b++) {
                    int bi = bitpos >> 3, sh = 7 - (bitpos & 7);
                    v = (v << 1) | ((bi < gsz) ? ((g[bi] >> sh) & 1) : 0);
                    bitpos++;
                }
                if (v > 0) {
                    uint8_t a = (uint8_t)((v * 255) / maxv);
                    uint8_t *dst = rgba + ((size_t)(gy + y) * (size_t)w + (size_t)(gx + x)) * 4u;
                    dst[0] = dst[1] = dst[2] = 255u; dst[3] = a;
                }
            }
        }
    }
    *out_w = w; *out_h = h;
    return rgba;
}

#endif /* PSZ_EXTRACT_TEX_H */
