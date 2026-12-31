/* Native Nintendo DS 3D Geometry Engine (GX) + Software Rasterizer for psz-mac.
 * Captures every GXFIFO / GX MMIO write [0x04000400..0x040005ff] and rasterizes
 * textured, lit, Z-buffered 3D polygons directly into the Main Engine BG0 3D layer.
 */
#ifndef PSZ_GX3D_H
#define PSZ_GX3D_H

#include <math.h>
#include <stdint.h>
#include <string.h>

#define GX_W 256
#define GX_H 192
#define GX_WIDE_16_10_W 308 /* 16:10 (308x192 -> 616x384 -> 1232x768) */
#define GX_WIDE_W       342 /* 16:9  (342x192 -> 684x384 -> 1368x768) */
#define GX_WIDE_21_9_W  448 /* 21:9  (448x192 -> 896x384 -> 1792x768) */
#ifndef GX_MAX_BASE_W
#define GX_MAX_BASE_W GX_WIDE_21_9_W
#endif
#ifndef GX_MAX_SCALE
#define GX_MAX_SCALE 1
#endif
#define GX_MAX_W (GX_MAX_BASE_W * GX_MAX_SCALE)
#define GX_MAX_H (GX_H * GX_MAX_SCALE)

typedef struct {
    float x, y, z, w; /* clip space */
    float u, v;       /* texels */
    float r, g, b;    /* vertex color 0..1 */
#ifdef PSZ_ARCA_LINK
    float along, side, height;
#endif
} GxVert;

/* Deferred translucent triangle (rasterized on SWAP_BUFFERS after all opaque geometry,
 * matching Nintendo DS 3D hardware 2-pass opaque-then-translucent rendering). */
#define GX_MAX_TRANS_TRIS 4096
typedef struct {
    GxVert   v0, v1, v2;
    uint32_t poly_attr;
    uint32_t teximage_param;
    uint32_t pltt_base;
    int      vp_x0, vp_y0, vp_x1, vp_y1;
} GxTransTri;

typedef struct {
    /* Packed GXFIFO decoder */
    uint8_t  fifo_cmds[4];
    int      fifo_cmd_pos;
    int      fifo_cmd_cnt;
    uint8_t  cur_cmd;
    int      cur_need;
    int      cur_got;
    uint32_t cur_params[32];

    /* Matrix state (DS row-vector convention: v_out = v_in * M) */
    int   mtx_mode;
    float mtx_proj[16];
    float mtx_pos[16];
    float mtx_vec[16];
    float mtx_tex[16];
    float mtx_clip[16];
    int   clip_dirty;

    float proj_stack[16];
    float tex_stack[16];
    float pos_stack[32][16];
    float vec_stack[32][16];
    int   pos_sp;

    /* Current vertex/material/light state */
    float cur_vx, cur_vy, cur_vz;
    float cur_r, cur_g, cur_b;
    float cur_s, cur_t; /* raw 12.4 texel coords */

    uint32_t poly_attr_next;
    uint32_t poly_attr;
    uint32_t teximage_param;
    uint32_t pltt_base;

    float dif_r, dif_g, dif_b;
    float amb_r, amb_g, amb_b;
    float spe_r, spe_g, spe_b;
    float emi_r, emi_g, emi_b;
    float light_dir[4][3];
    float light_col[4][3];

    /* Viewport */
    int vp_x0, vp_y0, vp_x1, vp_y1;

    /* Primitive assembly */
    int    in_prim;
    int    prim_type; /* 0=tri, 1=quad, 2=tri_strip, 3=quad_strip */
    GxVert prim_v[4];
    int    prim_cnt;
    int    strip_parity;

    /* Internal 3D resolution scale (1..GX_MAX_SCALE) + base width (256..GX_MAX_BASE_W for 4:3..21:9) */
    int      scale;
    int      base_w;
    int      widescreen;
    int      w;
    int      h;
    float    scene_shift_x; /* Horizontal 3D showcase framing shift (fraction of gx_w; 0.0 = centered) */

    /* Framebuffers (ARGB8888; alpha=0 means transparent to 2D BGs behind BG0) */
#ifndef PSZ_GX_HW_BACKEND
    uint32_t fb_draw[GX_MAX_W * GX_MAX_H];
    float    zbuf[GX_MAX_W * GX_MAX_H];
    uint32_t fb_front[GX_MAX_W * GX_MAX_H];
#endif
    int      has_front;
    uint32_t tri_drawn_frame;
    uint32_t tri_drawn_last;
    uint32_t swap_count;
    uint32_t dbg_begins;
    uint32_t dbg_verts;
    uint32_t dbg_submits;
    uint32_t dbg_clipped_out;
    uint32_t dbg_culled;
    uint32_t dbg_area0;
    int      dbg_vprinted;

    GxTransTri trans_tris[GX_MAX_TRANS_TRIS];
    int        trans_cnt;
    int        vn_wide_bg; /* 1 during GS12 Visual Novel scenes: expand Z=500 VN backdrop to full widescreen */
    int        hw_enabled; /* 1 when runtime desktop GPU 3D backend is active */
    int        fb_premul;  /* 1 when fb_front holds premultiplied ARGB8888 from GPU backend */
} GxState;

static GxState g_gx;

static inline void gx_mtx_identity(float m[16]) {
    memset(m, 0, 16 * sizeof(float));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

static inline void gx_mtx_mul(float out[16], const float a[16], const float b[16]) {
    float r[16];
    for (int i = 0; i < 4; i++) {
        float a0 = a[i * 4 + 0], a1 = a[i * 4 + 1], a2 = a[i * 4 + 2], a3 = a[i * 4 + 3];
        r[i * 4 + 0] = a0 * b[0] + a1 * b[4] + a2 * b[8]  + a3 * b[12];
        r[i * 4 + 1] = a0 * b[1] + a1 * b[5] + a2 * b[9]  + a3 * b[13];
        r[i * 4 + 2] = a0 * b[2] + a1 * b[6] + a2 * b[10] + a3 * b[14];
        r[i * 4 + 3] = a0 * b[3] + a1 * b[7] + a2 * b[11] + a3 * b[15];
    }
    memcpy(out, r, sizeof(r));
}

static inline void gx_sync_clip_to_ram(uint8_t *ram) {
    if (!g_gx.clip_dirty) return;
    gx_mtx_mul(g_gx.mtx_clip, g_gx.mtx_pos, g_gx.mtx_proj);
    g_gx.clip_dirty = 0;
    if (ram) {
        /* Write CLIPMTX_RESULT (0x04000640..0x0400067f) as 20.12 fixed point */
        for (int i = 0; i < 16; i++) {
            int32_t fx = (int32_t)lrintf(g_gx.mtx_clip[i] * 4096.0f);
            uint32_t u = (uint32_t)fx;
            uint32_t a = 0x04000640u + (uint32_t)i * 4u;
            ram[a + 0] = (uint8_t)(u & 0xffu);
            ram[a + 1] = (uint8_t)((u >> 8) & 0xffu);
            ram[a + 2] = (uint8_t)((u >> 16) & 0xffu);
            ram[a + 3] = (uint8_t)((u >> 24) & 0xffu);
        }
        /* Write VECMTX_RESULT (0x04000680..0x040006a3) as 3x3 20.12 fixed point */
        int k = 0;
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++, k++) {
                int32_t fx = (int32_t)lrintf(g_gx.mtx_vec[r * 4 + c] * 4096.0f);
                uint32_t u = (uint32_t)fx;
                uint32_t a = 0x04000680u + (uint32_t)k * 4u;
                ram[a + 0] = (uint8_t)(u & 0xffu);
                ram[a + 1] = (uint8_t)((u >> 8) & 0xffu);
                ram[a + 2] = (uint8_t)((u >> 16) & 0xffu);
                ram[a + 3] = (uint8_t)((u >> 24) & 0xffu);
            }
        }
    }
}

static inline int gx_clamp_base_w(int base_w) {
    if (base_w < GX_W) base_w = GX_W;
    if (base_w > GX_MAX_BASE_W) base_w = GX_MAX_BASE_W;
    base_w &= ~1; /* keep even for symmetric horizontal centering */
    if (base_w < GX_W) base_w = GX_W;
    return base_w;
}

static void gx_set_viewport_mode(int scale, int base_w) {
    if (scale < 1) scale = 1;
    if (scale > GX_MAX_SCALE) scale = GX_MAX_SCALE;
    int bw = gx_clamp_base_w(base_w);
    int new_w = bw * scale;
    int new_h = GX_H * scale;
    int ws = (bw > GX_W) ? 1 : 0;
    if (g_gx.scale == scale && g_gx.base_w == bw && g_gx.w == new_w && g_gx.h == new_h) return;
    g_gx.scale = scale;
    g_gx.base_w = bw;
    g_gx.widescreen = ws;
    g_gx.w = new_w;
    g_gx.h = new_h;
    g_gx.has_front = 0;
#ifndef PSZ_GX_HW_BACKEND
    int npix = g_gx.w * g_gx.h;
    memset(g_gx.fb_draw, 0, (size_t)npix * sizeof(uint32_t));
    memset(g_gx.fb_front, 0, (size_t)npix * sizeof(uint32_t));
    for (int i = 0; i < npix; i++) g_gx.zbuf[i] = 1.0e9f;
#endif
}

static void gx_set_mode(int scale, int widescreen) {
    gx_set_viewport_mode(scale, widescreen ? GX_WIDE_W : GX_W);
}

static void gx_set_scale(int scale) {
    gx_set_viewport_mode(scale, g_gx.base_w > 0 ? g_gx.base_w : GX_W);
}

static inline void gx_set_scene_shift_x(float frac) {
    g_gx.scene_shift_x = frac;
}

static inline void gx_set_vn_wide_bg(int en) {
    g_gx.vn_wide_bg = en ? 1 : 0;
}

static void gx_init(void) {
    memset(&g_gx, 0, sizeof(g_gx));
    gx_mtx_identity(g_gx.mtx_proj);
    gx_mtx_identity(g_gx.mtx_pos);
    gx_mtx_identity(g_gx.mtx_vec);
    gx_mtx_identity(g_gx.mtx_tex);
    gx_mtx_identity(g_gx.mtx_clip);
    g_gx.cur_r = g_gx.cur_g = g_gx.cur_b = 1.0f;
    g_gx.vp_x0 = 0; g_gx.vp_y0 = 0; g_gx.vp_x1 = 255; g_gx.vp_y1 = 191;
    g_gx.poly_attr = g_gx.poly_attr_next = 0x001f00c0u; /* alpha=31, front+back */
    gx_set_scale(1);
}

static inline int gx_cmd_param_count(uint8_t cmd) {
    switch (cmd) {
    case 0x00: return 0; /* NOP */
    case 0x10: return 1; /* MTX_MODE */
    case 0x11: return 0; /* MTX_PUSH */
    case 0x12: return 1; /* MTX_POP */
    case 0x13: return 1; /* MTX_STORE */
    case 0x14: return 1; /* MTX_RESTORE */
    case 0x15: return 0; /* MTX_IDENTITY */
    case 0x16: return 16;/* MTX_LOAD_4x4 */
    case 0x17: return 12;/* MTX_LOAD_4x3 */
    case 0x18: return 16;/* MTX_MULT_4x4 */
    case 0x19: return 12;/* MTX_MULT_4x3 */
    case 0x1a: return 9; /* MTX_MULT_3x3 */
    case 0x1b: return 3; /* MTX_SCALE */
    case 0x1c: return 3; /* MTX_TRANS */
    case 0x20: return 1; /* COLOR */
    case 0x21: return 1; /* NORMAL */
    case 0x22: return 1; /* TEXCOORD */
    case 0x23: return 2; /* VTX_16 */
    case 0x24: return 1; /* VTX_10 */
    case 0x25: return 1; /* VTX_XY */
    case 0x26: return 1; /* VTX_XZ */
    case 0x27: return 1; /* VTX_YZ */
    case 0x28: return 1; /* VTX_DIFF */
    case 0x29: return 1; /* POLYGON_ATTR */
    case 0x2a: return 1; /* TEXIMAGE_PARAM */
    case 0x2b: return 1; /* PLTT_BASE */
    case 0x30: return 1; /* DIF_AMB */
    case 0x31: return 1; /* SPE_EMI */
    case 0x32: return 1; /* LIGHT_VECTOR */
    case 0x33: return 1; /* LIGHT_COLOR */
    case 0x34: return 32;/* SHININESS */
    case 0x40: return 1; /* BEGIN_VTXS */
    case 0x41: return 0; /* END_VTXS */
    case 0x50: return 1; /* SWAP_BUFFERS */
    case 0x60: return 1; /* VIEWPORT */
    case 0x70: return 3; /* BOX_TEST */
    case 0x71: return 2; /* POS_TEST */
    case 0x72: return 1; /* VEC_TEST */
    default:   return 0;
    }
}

/* ---- DS Texture + Texture Palette VRAM Resolution ---- */
static inline const uint8_t *gx_tex_slot_ptr(const uint8_t *ram, uint32_t slot) {
    /* Check VRAMCNT_A..D (0x04000240..0x04000243) for MST==3 (Texture) matching slot (0..3) */
    for (int b = 0; b < 4; b++) {
        uint8_t cnt = ram[0x04000240u + (uint32_t)b];
        if ((cnt & 0x83u) == 0x83u && (((cnt >> 3) & 3u) == slot)) {
            return ram + 0x06800000u + (uint32_t)b * 0x20000u;
        }
    }
    return NULL;
}

static inline uint8_t gx_read_tex_u8(const uint8_t *ram, uint32_t addr) {
    uint32_t slot = (addr >> 17) & 3u;
    const uint8_t *p = gx_tex_slot_ptr(ram, slot);
    return p ? p[addr & 0x1ffffu] : 0;
}

static inline uint16_t gx_read_tex_u16(const uint8_t *ram, uint32_t addr) {
    uint32_t slot = (addr >> 17) & 3u;
    const uint8_t *p = gx_tex_slot_ptr(ram, slot);
    if (!p) return 0;
    uint32_t off = addr & 0x1fffeu;
    return (uint16_t)p[off] | ((uint16_t)p[off + 1u] << 8);
}

static inline uint32_t gx_read_tex_u32(const uint8_t *ram, uint32_t addr) {
    uint32_t slot = (addr >> 17) & 3u;
    const uint8_t *p = gx_tex_slot_ptr(ram, slot);
    if (!p) return 0;
    uint32_t off = addr & 0x1fffcu;
    return (uint32_t)p[off] | ((uint32_t)p[off + 1u] << 8) |
           ((uint32_t)p[off + 2u] << 16) | ((uint32_t)p[off + 3u] << 24);
}

static inline uint16_t gx_read_pltt_u16(const uint8_t *ram, uint32_t byte_addr) {
    uint32_t slot = (byte_addr >> 14) & 7u; /* 16 KiB slots 0..5 */
    uint32_t off  = byte_addr & 0x3ffeu;
    /* Bank E (64 KiB, 0x06880000) maps to slots 0..3 when MST==3 */
    uint8_t vE = ram[0x04000244u];
    if ((vE & 0x87u) == 0x83u && slot < 4u) {
        const uint8_t *p = ram + 0x06880000u + (byte_addr & 0xfffeu);
        return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
    }
    /* Bank F (16 KiB, 0x06890000) when MST==3 */
    uint8_t vF = ram[0x04000245u];
    if ((vF & 0x87u) == 0x83u) {
        uint32_t ofs = (vF >> 3) & 3u;
        uint32_t fslot = (ofs & 1u) | ((ofs & 2u) << 1);
        if (slot == fslot) {
            const uint8_t *p = ram + 0x06890000u + off;
            return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
        }
    }
    /* Bank G (16 KiB, 0x06894000) when MST==3 */
    uint8_t vG = ram[0x04000246u];
    if ((vG & 0x87u) == 0x83u) {
        uint32_t ofs = (vG >> 3) & 3u;
        uint32_t gslot = (ofs & 1u) | ((ofs & 2u) << 1);
        if (slot == gslot) {
            const uint8_t *p = ram + 0x06894000u + off;
            return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
        }
    }
    return 0;
}

static inline int gx_wrap_coord(int c, int sz, int repeat, int flip) {
    if (!repeat) {
        if (c < 0) return 0;
        if (c >= sz) return sz - 1;
        return c;
    }
    if (flip) {
        int m = c & (sz * 2 - 1);
        return (m >= sz) ? (sz * 2 - 1 - m) : m;
    }
    return c & (sz - 1);
}

static inline uint32_t gx_div255(uint32_t x) {
    return (x + 1u + (x >> 8)) >> 8;
}

static inline int gx_fast_floor(float x) {
    int i = (int)x;
    return i - (x < (float)i);
}

static inline uint32_t gx_bgr555_to_argb(uint16_t c, uint8_t a) {
    uint32_t r5 = c & 0x1fu;
    uint32_t g5 = (c >> 5) & 0x1fu;
    uint32_t b5 = (c >> 10) & 0x1fu;
    uint32_t r = (r5 << 3) | (r5 >> 2);
    uint32_t g = (g5 << 3) | (g5 >> 2);
    uint32_t b = (b5 << 3) | (b5 >> 2);
    return ((uint32_t)a << 24) | (r << 16) | (g << 8) | b;
}

typedef struct {
    const uint8_t *tex_slots[4];
    const uint8_t *pltt_slots[8];
    uint32_t fmt;
    int tw, th;
    int rep_s, rep_t, flip_s, flip_t;
    uint32_t vram_off;
    int col0_trans;
    uint32_t pbase;
} GxTexCtx;

static inline void gx_prepare_tex_ctx(GxTexCtx *ctx, const uint8_t *ram, uint32_t texparam, uint32_t pltt_base) {
    ctx->fmt = (texparam >> 26) & 7u;
    if (ctx->fmt == 0) return;
    ctx->tw = 8 << ((texparam >> 20) & 7u);
    ctx->th = 8 << ((texparam >> 23) & 7u);
    ctx->rep_s  = (int)((texparam >> 16) & 1u);
    ctx->rep_t  = (int)((texparam >> 17) & 1u);
    ctx->flip_s = (int)((texparam >> 18) & 1u);
    ctx->flip_t = (int)((texparam >> 19) & 1u);
    ctx->vram_off = (texparam & 0xffffu) << 3;
    ctx->col0_trans = (int)((texparam >> 29) & 1u);
    ctx->pbase = (ctx->fmt == 2) ? ((pltt_base & 0x1fffu) << 3) : ((pltt_base & 0x1fffu) << 4);

    ctx->tex_slots[0] = ctx->tex_slots[1] = ctx->tex_slots[2] = ctx->tex_slots[3] = NULL;
    for (int b = 0; b < 4; b++) {
        uint8_t cnt = ram[0x04000240u + (uint32_t)b];
        if ((cnt & 0x83u) == 0x83u) {
            uint32_t slot = (cnt >> 3) & 3u;
            if (!ctx->tex_slots[slot]) ctx->tex_slots[slot] = ram + 0x06800000u + (uint32_t)b * 0x20000u;
        }
    }
    for (int s = 0; s < 8; s++) ctx->pltt_slots[s] = NULL;
    uint8_t vE = ram[0x04000244u];
    if ((vE & 0x87u) == 0x83u) {
        ctx->pltt_slots[0] = ram + 0x06880000u;
        ctx->pltt_slots[1] = ram + 0x06884000u;
        ctx->pltt_slots[2] = ram + 0x06888000u;
        ctx->pltt_slots[3] = ram + 0x0688c000u;
    }
    uint8_t vF = ram[0x04000245u];
    if ((vF & 0x87u) == 0x83u) {
        uint32_t ofs = (vF >> 3) & 3u;
        uint32_t fslot = (ofs & 1u) | ((ofs & 2u) << 1);
        if (!ctx->pltt_slots[fslot]) ctx->pltt_slots[fslot] = ram + 0x06890000u;
    }
    uint8_t vG = ram[0x04000246u];
    if ((vG & 0x87u) == 0x83u) {
        uint32_t ofs = (vG >> 3) & 3u;
        uint32_t gslot = (ofs & 1u) | ((ofs & 2u) << 1);
        if (!ctx->pltt_slots[gslot]) ctx->pltt_slots[gslot] = ram + 0x06894000u;
    }
}

static inline uint8_t gx_ctx_tex_u8(const GxTexCtx *ctx, uint32_t addr) {
    const uint8_t *p = ctx->tex_slots[(addr >> 17) & 3u];
    return p ? p[addr & 0x1ffffu] : 0;
}

static inline uint16_t gx_ctx_tex_u16(const GxTexCtx *ctx, uint32_t addr) {
    const uint8_t *p = ctx->tex_slots[(addr >> 17) & 3u];
    if (!p) return 0;
    uint32_t off = addr & 0x1fffeu;
    return (uint16_t)p[off] | ((uint16_t)p[off + 1u] << 8);
}

static inline uint32_t gx_ctx_tex_u32(const GxTexCtx *ctx, uint32_t addr) {
    const uint8_t *p = ctx->tex_slots[(addr >> 17) & 3u];
    if (!p) return 0;
    uint32_t off = addr & 0x1fffcu;
    return (uint32_t)p[off] | ((uint32_t)p[off + 1u] << 8) |
           ((uint32_t)p[off + 2u] << 16) | ((uint32_t)p[off + 3u] << 24);
}

static inline uint16_t gx_ctx_pltt_u16(const GxTexCtx *ctx, uint32_t byte_addr) {
    const uint8_t *p = ctx->pltt_slots[(byte_addr >> 14) & 7u];
    if (!p) return 0;
    uint32_t off = byte_addr & 0x3ffeu;
    return (uint16_t)p[off] | ((uint16_t)p[off + 1u] << 8);
}

static inline uint32_t gx_sample_tex_fast(const GxTexCtx *ctx, float fu, float fv) {
    int s = gx_wrap_coord(gx_fast_floor(fu), ctx->tw, ctx->rep_s, ctx->flip_s);
    int t = gx_wrap_coord(gx_fast_floor(fv), ctx->th, ctx->rep_t, ctx->flip_t);
    uint32_t idx = (uint32_t)(t * ctx->tw + s);

    switch (ctx->fmt) {
    case 1: { /* A3I5 */
        uint8_t b = gx_ctx_tex_u8(ctx, ctx->vram_off + idx);
        uint32_t ci = b & 31u;
        uint32_t a3 = (b >> 5) & 7u;
        uint8_t a = (uint8_t)((a3 << 5) | (a3 << 2) | (a3 >> 1));
        uint16_t c = gx_ctx_pltt_u16(ctx, ctx->pbase + ci * 2u);
        return gx_bgr555_to_argb(c, a);
    }
    case 2: { /* 2bpp */
        uint8_t b = gx_ctx_tex_u8(ctx, ctx->vram_off + (idx >> 2));
        uint32_t ci = (b >> ((idx & 3u) * 2u)) & 3u;
        if (ci == 0 && ctx->col0_trans) return 0;
        uint16_t c = gx_ctx_pltt_u16(ctx, ctx->pbase + ci * 2u);
        return gx_bgr555_to_argb(c, 255);
    }
    case 3: { /* 4bpp */
        uint8_t b = gx_ctx_tex_u8(ctx, ctx->vram_off + (idx >> 1));
        uint32_t ci = (idx & 1u) ? (b >> 4) : (b & 15u);
        if (ci == 0 && ctx->col0_trans) return 0;
        uint16_t c = gx_ctx_pltt_u16(ctx, ctx->pbase + ci * 2u);
        return gx_bgr555_to_argb(c, 255);
    }
    case 4: { /* 8bpp */
        uint8_t ci = gx_ctx_tex_u8(ctx, ctx->vram_off + idx);
        if (ci == 0 && ctx->col0_trans) return 0;
        uint16_t c = gx_ctx_pltt_u16(ctx, ctx->pbase + (uint32_t)ci * 2u);
        return gx_bgr555_to_argb(c, 255);
    }
    case 5: { /* 4x4 texel compressed (DS hardware format) */
        int bx = s >> 2, by = t >> 2;
        int lx = s & 3,  ly = t & 3;
        uint32_t blk_idx = (uint32_t)(by * (ctx->tw >> 2) + bx);
        uint32_t tex_addr = ctx->vram_off + blk_idx * 4u;
        uint32_t texel_bits = gx_ctx_tex_u32(ctx, tex_addr);
        uint32_t code = (texel_bits >> ((ly * 4 + lx) * 2)) & 3u;
        uint32_t pal_idx_addr = 0x20000u + ((tex_addr & 0x1ffffu) >> 1);
        if (tex_addr >= 0x40000u) pal_idx_addr += 0x10000u;
        uint16_t pinfo = gx_ctx_tex_u16(ctx, pal_idx_addr);
        uint32_t pmode = (pinfo >> 14) & 3u;
        uint32_t poffs = ctx->pbase + (uint32_t)(pinfo & 0x3fffu) * 4u;
        if (code == 0) return gx_bgr555_to_argb(gx_ctx_pltt_u16(ctx, poffs + 0), 255);
        if (code == 1) return gx_bgr555_to_argb(gx_ctx_pltt_u16(ctx, poffs + 2), 255);
        if (pmode == 0) {
            if (code == 2) return gx_bgr555_to_argb(gx_ctx_pltt_u16(ctx, poffs + 4), 255);
            return 0;
        } else if (pmode == 1) {
            if (code == 2) {
                uint16_t c0 = gx_ctx_pltt_u16(ctx, poffs + 0);
                uint16_t c1 = gx_ctx_pltt_u16(ctx, poffs + 2);
                uint32_t r5 = ((c0 & 31u) + (c1 & 31u)) >> 1;
                uint32_t g5 = (((c0 >> 5) & 31u) + ((c1 >> 5) & 31u)) >> 1;
                uint32_t b5 = (((c0 >> 10) & 31u) + ((c1 >> 10) & 31u)) >> 1;
                return 0xff000000u | (((r5 << 3) | (r5 >> 2)) << 16) | (((g5 << 3) | (g5 >> 2)) << 8) | ((b5 << 3) | (b5 >> 2));
            }
            return 0;
        } else if (pmode == 2) {
            return gx_bgr555_to_argb(gx_ctx_pltt_u16(ctx, poffs + code * 2u), 255);
        } else {
            uint16_t c0 = gx_ctx_pltt_u16(ctx, poffs + 0);
            uint16_t c1 = gx_ctx_pltt_u16(ctx, poffs + 2);
            uint32_t w0 = (code == 2) ? 5u : 3u;
            uint32_t w1 = (code == 2) ? 3u : 5u;
            uint32_t r5 = ((c0 & 31u) * w0 + (c1 & 31u) * w1) >> 3;
            uint32_t g5 = (((c0 >> 5) & 31u) * w0 + ((c1 >> 5) & 31u) * w1) >> 3;
            uint32_t b5 = (((c0 >> 10) & 31u) * w0 + ((c1 >> 10) & 31u) * w1) >> 3;
            return 0xff000000u | (((r5 << 3) | (r5 >> 2)) << 16) | (((g5 << 3) | (g5 >> 2)) << 8) | ((b5 << 3) | (b5 >> 2));
        }
    }
    case 6: { /* A5I3 */
        uint8_t b = gx_ctx_tex_u8(ctx, ctx->vram_off + idx);
        uint32_t ci = b & 7u;
        uint32_t a5 = (b >> 3) & 31u;
        uint8_t a = (uint8_t)((a5 << 3) | (a5 >> 2));
        uint16_t c = gx_ctx_pltt_u16(ctx, ctx->pbase + ci * 2u);
        return gx_bgr555_to_argb(c, a);
    }
    case 7: { /* Direct 16-bit ABGR1555 */
        uint16_t c = gx_ctx_tex_u16(ctx, ctx->vram_off + idx * 2u);
        if ((c & 0x8000u) == 0) return 0;
        return gx_bgr555_to_argb(c, 255);
    }
    default: return 0xffffffffu;
    }
}

/* ---- Near-plane clipped perspective-correct triangle rasterizer ---- */
static inline GxVert gx_lerp_vert(const GxVert *a, const GxVert *b, float t) {
    GxVert o;
    o.x = a->x + (b->x - a->x) * t;
    o.y = a->y + (b->y - a->y) * t;
    o.z = a->z + (b->z - a->z) * t;
    o.w = a->w + (b->w - a->w) * t;
    o.u = a->u + (b->u - a->u) * t;
    o.v = a->v + (b->v - a->v) * t;
    o.r = a->r + (b->r - a->r) * t;
    o.g = a->g + (b->g - a->g) * t;
    o.b = a->b + (b->b - a->b) * t;
#ifdef PSZ_ARCA_LINK
    o.along=a->along+(b->along-a->along)*t;
    o.side=a->side+(b->side-a->side)*t;
    o.height=a->height+(b->height-a->height)*t;
#endif
    return o;
}

#if defined(PSZ_GX_HW_BACKEND) || defined(PSZ_GX_RUNTIME_HW)
static void psz_gx_hw_submit_tri(const uint8_t *ram, const GxVert *v0, const GxVert *v1, const GxVert *v2,
                                 uint32_t poly_attr, uint32_t texparam, uint32_t pltt_base,
                                 int vp_x0, int vp_y0, int vp_x1, int vp_y1, float scene_shift_x);
static void psz_gx_hw_swap_buffers(uint32_t clear_argb);
#endif

static void gx_raster_tri_clipped(const uint8_t *ram, const GxVert *v0, const GxVert *v1, const GxVert *v2) {
    if (v0->w <= 1e-5f || v1->w <= 1e-5f || v2->w <= 1e-5f) { g_gx.dbg_clipped_out++; return; }

#if defined(PSZ_GX_HW_BACKEND) || defined(PSZ_GX_RUNTIME_HW)
#ifdef PSZ_GX_RUNTIME_HW
    if (g_gx.hw_enabled) {
#endif
    /* Division-free homogeneous 2D signed area check (identical sign to Y-down screen area since w0,w1,w2 > 0) */
    float dx1 = v1->x * v0->w - v0->x * v1->w;
    float dy1 = v1->y * v0->w - v0->y * v1->w;
    float dx2 = v2->x * v0->w - v0->x * v2->w;
    float dy2 = v2->y * v0->w - v0->y * v2->w;
    float area = dy1 * dx2 - dx1 * dy2;
    if (area == 0.0f) { g_gx.dbg_area0++; return; }
    int render_back  = (int)((g_gx.poly_attr >> 6) & 1u);
    int render_front = (int)((g_gx.poly_attr >> 7) & 1u);
    if (area < 0.0f && !render_front) { g_gx.dbg_culled++; return; }
    if (area > 0.0f && !render_back)  { g_gx.dbg_culled++; return; }
    psz_gx_hw_submit_tri(ram, v0, v1, v2, g_gx.poly_attr, g_gx.teximage_param, g_gx.pltt_base,
                         g_gx.vp_x0, g_gx.vp_y0, g_gx.vp_x1, g_gx.vp_y1, g_gx.scene_shift_x);
    g_gx.tri_drawn_frame++;
    return;
#ifdef PSZ_GX_RUNTIME_HW
    }
#endif
#endif
#ifndef PSZ_GX_HW_BACKEND
    int gx_w = g_gx.w > 0 ? g_gx.w : GX_W;
    int gx_h = g_gx.h > 0 ? g_gx.h : GX_H;
    float sf = (float)(g_gx.scale > 0 ? g_gx.scale : 1);

    float invw0 = 1.0f / v0->w, invw1 = 1.0f / v1->w, invw2 = 1.0f / v2->w;
    float vw = (float)(g_gx.vp_x1 - g_gx.vp_x0 + 1) * sf;
    float vh = (float)(g_gx.vp_y1 - g_gx.vp_y0 + 1) * sf;
    /* In 16:9 widescreen mode, center the 4:3 DS viewport horizontally inside the wider
     * 16:9 framebuffer so perspective 3D world geometry extends naturally left/right
     * without stretching, while 2D/ortho 3D UI stays pixel-aligned with the centered 2D layer! */
    float x_off = (float)(gx_w - GX_W * (g_gx.scale > 0 ? g_gx.scale : 1)) * 0.5f;
    float vpx = x_off + (float)g_gx.vp_x0 * sf + g_gx.scene_shift_x * (float)gx_w;
    float vpy_bot = (float)(192 - g_gx.vp_y0) * sf;

    /* DS viewport Y=0 is bottom of screen, Y=191 is top of screen! */
    float x0 = vpx + (v0->x * invw0 * 0.5f + 0.5f) * vw;
    float y0 = vpy_bot - (v0->y * invw0 * 0.5f + 0.5f) * vh;
    float z0 = v0->z * invw0 * 0.5f + 0.5f;

    float x1 = vpx + (v1->x * invw1 * 0.5f + 0.5f) * vw;
    float y1 = vpy_bot - (v1->y * invw1 * 0.5f + 0.5f) * vh;
    float z1 = v1->z * invw1 * 0.5f + 0.5f;

    float x2 = vpx + (v2->x * invw2 * 0.5f + 0.5f) * vw;
    float y2 = vpy_bot - (v2->y * invw2 * 0.5f + 0.5f) * vh;
    float z2 = v2->z * invw2 * 0.5f + 0.5f;

    float area = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
    if (fabsf(area) < 1e-5f) { g_gx.dbg_area0++; return; }

    /* Backface / frontface culling (DS screen-space Y-down: area < 0 is front CCW) */
    int render_back  = (int)((g_gx.poly_attr >> 6) & 1u);
    int render_front = (int)((g_gx.poly_attr >> 7) & 1u);
    if (area < 0.0f && !render_front) { g_gx.dbg_culled++; return; }
    if (area > 0.0f && !render_back)  { g_gx.dbg_culled++; return; }

    int minx = (int)floorf(fminf(fminf(x0, x1), x2));
    int maxx = (int)ceilf(fmaxf(fmaxf(x0, x1), x2));
    int miny = (int)floorf(fminf(fminf(y0, y1), y2));
    int maxy = (int)ceilf(fmaxf(fmaxf(y0, y1), y2));
    if (minx < 0) minx = 0;
    if (miny < 0) miny = 0;
    if (maxx >= gx_w) maxx = gx_w - 1;
    if (maxy >= gx_h) maxy = gx_h - 1;
    if (minx > maxx || miny > maxy) return;

    float inv_area = 1.0f / area;
    uint32_t poly_alpha5 = (g_gx.poly_attr >> 16) & 31u;
    uint32_t poly_alpha = (poly_alpha5 == 0) ? 255u : ((poly_alpha5 << 3) | (poly_alpha5 >> 2));
    uint32_t poly_mode = (g_gx.poly_attr >> 4) & 3u;
    uint32_t tex_fmt = (g_gx.teximage_param >> 26) & 7u;
    int is_trans = ((poly_alpha5 > 0u && poly_alpha5 < 31u) || tex_fmt == 1u || tex_fmt == 6u);
    int depth_write = (!is_trans || ((g_gx.poly_attr >> 11) & 1u));

    GxTexCtx tctx;
    if (tex_fmt != 0) gx_prepare_tex_ctx(&tctx, ram, g_gx.teximage_param, g_gx.pltt_base);

    float u0w = v0->u * invw0, u1w = v1->u * invw1, u2w = v2->u * invw2;
    float v0w = v0->v * invw0, v1w = v1->v * invw1, v2w = v2->v * invw2;
    int const_col = (v0->r == v1->r && v1->r == v2->r &&
                     v0->g == v1->g && v1->g == v2->g &&
                     v0->b == v1->b && v1->b == v2->b);
    float cr_f = v0->r, cg_f = v0->g, cb_f = v0->b;
    if (cr_f > 1.0f) cr_f = 1.0f; else if (cr_f < 0.0f) cr_f = 0.0f;
    if (cg_f > 1.0f) cg_f = 1.0f; else if (cg_f < 0.0f) cg_f = 0.0f;
    if (cb_f > 1.0f) cb_f = 1.0f; else if (cb_f < 0.0f) cb_f = 0.0f;
    uint32_t cr_u = (uint32_t)(cr_f * 255.0f + 0.5f);
    uint32_t cg_u = (uint32_t)(cg_f * 255.0f + 0.5f);
    uint32_t cb_u = (uint32_t)(cb_f * 255.0f + 0.5f);
    int col_white = (const_col && cr_u == 255u && cg_u == 255u && cb_u == 255u);
    float r0w = v0->r * invw0, r1w = v1->r * invw1, r2w = v2->r * invw2;
    float g0w = v0->g * invw0, g1w = v1->g * invw1, g2w = v2->g * invw2;
    float b0w = v0->b * invw0, b1w = v1->b * invw1, b2w = v2->b * invw2;

    /* Incremental edge-function deltas for fast high-resolution software rasterization */
    float de0_dx = -(y1 - y0) * inv_area, de0_dy = (x1 - x0) * inv_area;
    float de1_dx = -(y2 - y1) * inv_area, de1_dy = (x2 - x1) * inv_area;
    float de2_dx = -(y0 - y2) * inv_area, de2_dy = (x0 - x2) * inv_area;
    float sx0 = (float)minx + 0.5f, sy0 = (float)miny + 0.5f;
    float e0_row = ((x1 - x0) * (sy0 - y0) - (y1 - y0) * (sx0 - x0)) * inv_area;
    float e1_row = ((x2 - x1) * (sy0 - y1) - (y2 - y1) * (sx0 - x1)) * inv_area;
    float e2_row = ((x0 - x2) * (sy0 - y2) - (y0 - y2) * (sx0 - x2)) * inv_area;

    /* Incremental screen-space attribute gradients */
    float dz_dx  = de1_dx * z0    + de2_dx * z1    + de0_dx * z2;
    float diw_dx = de1_dx * invw0 + de2_dx * invw1 + de0_dx * invw2;
    float duw_dx = de1_dx * u0w   + de2_dx * u1w   + de0_dx * u2w;
    float dvw_dx = de1_dx * v0w   + de2_dx * v1w   + de0_dx * v2w;

    float *zbuf = g_gx.zbuf;
    uint32_t *fb_draw = g_gx.fb_draw;
    g_gx.tri_drawn_frame++;

    for (int py = miny; py <= maxy; py++, e0_row += de0_dy, e1_row += de1_dy, e2_row += de2_dy) {
        float e0 = e0_row, e1 = e1_row, e2 = e2_row;
        float z  = e1 * z0    + e2 * z1    + e0 * z2;
        float iw = e1 * invw0 + e2 * invw1 + e0 * invw2;
        float uw = e1 * u0w   + e2 * u1w   + e0 * u2w;
        float vw = e1 * v0w   + e2 * v1w   + e0 * v2w;
        int row_off = py * gx_w;
        int in_tri = 0;
        for (int px = minx; px <= maxx; px++, e0 += de0_dx, e1 += de1_dx, e2 += de2_dx,
             z += dz_dx, iw += diw_dx, uw += duw_dx, vw += dvw_dx) {
            if (e0 < -1e-4f || e1 < -1e-4f || e2 < -1e-4f) {
                if (in_tri) break;
                continue;
            }
            in_tri = 1;
            if (z < -1e-3f || z > 1.001f) continue;
            float zc = (z < 0.0f) ? 0.0f : ((z > 1.0f) ? 1.0f : z);

            int pidx = row_off + px;
            if (zc > zbuf[pidx]) continue;

            if (iw <= 1e-7f) continue;
            float rw = 1.0f / iw;

            uint32_t vri, vgi, vbi;
            if (const_col) {
                vri = cr_u; vgi = cg_u; vbi = cb_u;
            } else {
                float vr = (e1 * r0w + e2 * r1w + e0 * r2w) * rw;
                float vg = (e1 * g0w + e2 * g1w + e0 * g2w) * rw;
                float vb = (e1 * b0w + e2 * b1w + e0 * b2w) * rw;
                if (vr > 1.0f) vr = 1.0f; else if (vr < 0.0f) vr = 0.0f;
                if (vg > 1.0f) vg = 1.0f; else if (vg < 0.0f) vg = 0.0f;
                if (vb > 1.0f) vb = 1.0f; else if (vb < 0.0f) vb = 0.0f;
                vri = (uint32_t)(vr * 255.0f);
                vgi = (uint32_t)(vg * 255.0f);
                vbi = (uint32_t)(vb * 255.0f);
            }

            uint32_t fr, fg, fb, fa;
            if (tex_fmt != 0) {
                uint32_t tc = gx_sample_tex_fast(&tctx, uw * rw, vw * rw);
                uint32_t ta = tc >> 24;
                if (ta == 0) continue; /* alpha test */
                uint32_t tr = (tc >> 16) & 0xffu;
                uint32_t tg = (tc >> 8) & 0xffu;
                uint32_t tb = tc & 0xffu;
                if (poly_mode == 1) { /* Decal */
                    uint32_t ita = 255u - ta;
                    fr = gx_div255(tr * ta + vri * ita);
                    fg = gx_div255(tg * ta + vgi * ita);
                    fb = gx_div255(tb * ta + vbi * ita);
                    fa = poly_alpha;
                } else if (col_white) {
                    fr = tr; fg = tg; fb = tb;
                    fa = (poly_alpha == 255u) ? ta : gx_div255(ta * poly_alpha);
                } else { /* Modulation (default) */
                    fr = gx_div255(tr * vri);
                    fg = gx_div255(tg * vgi);
                    fb = gx_div255(tb * vbi);
                    fa = (poly_alpha == 255u) ? ta : gx_div255(ta * poly_alpha);
                }
            } else {
                fr = vri; fg = vgi; fb = vbi;
                fa = poly_alpha;
            }
            if (fa == 0) continue;

            if (fa >= 250u) {
                fb_draw[pidx] = 0xff000000u | (fr << 16) | (fg << 8) | fb;
                if (depth_write) zbuf[pidx] = zc;
            } else {
                uint32_t dst = fb_draw[pidx];
                uint32_t da = dst >> 24;
                if (da == 0) {
                    fb_draw[pidx] = (fa << 24) | (fr << 16) | (fg << 8) | fb;
                } else {
                    uint32_t dr = (dst >> 16) & 0xffu;
                    uint32_t dg = (dst >> 8) & 0xffu;
                    uint32_t db = dst & 0xffu;
                    uint32_t ia = 255u - fa;
                    uint32_t or_ = gx_div255(fr * fa + dr * ia);
                    uint32_t og_ = gx_div255(fg * fa + dg * ia);
                    uint32_t ob_ = gx_div255(fb * fa + db * ia);
                    uint32_t oa_ = fa + gx_div255(da * ia);
                    fb_draw[pidx] = (oa_ << 24) | (or_ << 16) | (og_ << 8) | ob_;
                }
                if (depth_write) zbuf[pidx] = z;
            }
        }
    }
#endif /* PSZ_GX_HW_BACKEND */
}

#ifdef PSZ_SAMPLE_MARKET
#include "../office/sample_market.h"
#endif
static void gx_submit_raw(const uint8_t *ram, const GxVert *a, const GxVert *b, const GxVert *c) {
#ifdef PSZ_SAMPLE_MARKET
    sample_market(ram,a,b,c);
#endif
    g_gx.dbg_submits++;
    /* Clip against near plane: z + w >= 0 (and w > 0.001) */
    const GxVert *in_v[3] = { a, b, c };
    GxVert out_v[4];
    int out_n = 0;
    for (int i = 0; i < 3; i++) {
        const GxVert *p = in_v[i];
        const GxVert *q = in_v[(i + 1) % 3];
        float dp = p->z + p->w;
        float dq = q->z + q->w;
        int ip = (dp >= 0.0f && p->w > 1e-4f);
        int iq = (dq >= 0.0f && q->w > 1e-4f);
        if (ip) out_v[out_n++] = *p;
        if (ip != iq && fabsf(dp - dq) > 1e-6f) {
            float t = dp / (dp - dq);
            out_v[out_n++] = gx_lerp_vert(p, q, t);
        }
    }
    if (out_n >= 3) {
        uint32_t pa5 = (g_gx.poly_attr >> 16) & 31u;
        uint32_t tfmt = (g_gx.teximage_param >> 26) & 7u;
        int is_trans = ((pa5 > 0u && pa5 < 31u) || tfmt == 1u || tfmt == 6u);
        if (is_trans) {
            if (g_gx.trans_cnt < GX_MAX_TRANS_TRIS) {
                GxTransTri *tt = &g_gx.trans_tris[g_gx.trans_cnt++];
                tt->v0 = out_v[0]; tt->v1 = out_v[1]; tt->v2 = out_v[2];
                tt->poly_attr = g_gx.poly_attr;
                tt->teximage_param = g_gx.teximage_param;
                tt->pltt_base = g_gx.pltt_base;
                tt->vp_x0 = g_gx.vp_x0; tt->vp_y0 = g_gx.vp_y0;
                tt->vp_x1 = g_gx.vp_x1; tt->vp_y1 = g_gx.vp_y1;
            }
            if (out_n == 4 && g_gx.trans_cnt < GX_MAX_TRANS_TRIS) {
                GxTransTri *tt = &g_gx.trans_tris[g_gx.trans_cnt++];
                tt->v0 = out_v[0]; tt->v1 = out_v[2]; tt->v2 = out_v[3];
                tt->poly_attr = g_gx.poly_attr;
                tt->teximage_param = g_gx.teximage_param;
                tt->pltt_base = g_gx.pltt_base;
                tt->vp_x0 = g_gx.vp_x0; tt->vp_y0 = g_gx.vp_y0;
                tt->vp_x1 = g_gx.vp_x1; tt->vp_y1 = g_gx.vp_y1;
            }
        } else {
            gx_raster_tri_clipped(ram, &out_v[0], &out_v[1], &out_v[2]);
            if (out_n == 4) {
                gx_raster_tri_clipped(ram, &out_v[0], &out_v[2], &out_v[3]);
            }
        }
    }
}

#ifdef PSZ_ARCA_LINK
#include "../host_web/arca_link.h"
#else
#define gx_submit_tri gx_submit_raw
#endif

/* Expand widescreen screen-space ortho quads cleanly:
 *  1) Visual Novel backdrops (GS12 Z=500, poly_id=0): aspect-preserving cover zoom edge-to-edge
 *     so VN backgrounds fill 960x544 / 16:9 / 21:9 cleanly while portraits (Z=400/300) & dialog box stay crisp.
 *  2) Cinematic letterbox bars & full-screen fades (Dairon City pan, area intros, boss intros):
 *     expand horizontally across the full widescreen viewport instead of stopping at the center 4:3 edges. */
static inline void gx_expand_widescreen_quad(GxVert q[4]) {
    int sc = (g_gx.scale > 0) ? g_gx.scale : 1;
    int ds_w_hd = GX_W * sc;
    if (g_gx.w <= ds_w_hd) return;

    float w_min = q[0].w, w_max = q[0].w;
    for (int i = 1; i < 4; i++) {
        if (q[i].w < w_min) w_min = q[i].w;
        if (q[i].w > w_max) w_max = q[i].w;
    }
    if (w_min <= 1e-4f || fabsf(w_max - w_min) > 1e-3f * w_max) return; /* perspective 3D geometry */

    float min_nx = 1e9f, max_nx = -1e9f, min_ny = 1e9f, max_ny = -1e9f;
    float max_c = 0.0f;
    for (int i = 0; i < 4; i++) {
        float invw = 1.0f / q[i].w;
        float nx = q[i].x * invw;
        float ny = q[i].y * invw;
        if (nx < min_nx) min_nx = nx;
        if (nx > max_nx) max_nx = nx;
        if (ny < min_ny) min_ny = ny;
        if (ny > max_ny) max_ny = ny;
        if (q[i].r > max_c) max_c = q[i].r;
        if (q[i].g > max_c) max_c = q[i].g;
        if (q[i].b > max_c) max_c = q[i].b;
    }

    float wide_ratio = (float)g_gx.w / (float)ds_w_hd;
    uint32_t tex_fmt = (g_gx.teximage_param >> 26) & 7u;
    uint32_t poly_id = (g_gx.poly_attr >> 24) & 63u;

    /* 1) Visual Novel backdrop plane (ov017 Z=500 -> mtx_pos[14] ~= 0.122, poly_id=0):
     *    uniform aspect-preserving cover zoom -> full edge-to-edge backdrop!
     *    DS VN backdrops are 256x144 (above the dialog box); top-anchoring them at 4:3->16:9
     *    scales 144 * 1.33 = 192px, filling 100% to the bottom corners behind the dialog box! */
    if (g_gx.vn_wide_bg && poly_id == 0u) {
        float mz = fabsf(g_gx.mtx_pos[14]);
        int is_vn_bg_z = (mz > 0.110f && mz < 0.135f);
        int is_full_bg = (min_nx <= -0.94f && max_nx >= 0.94f && min_ny <= -0.94f && max_ny >= 0.94f);
        if (is_vn_bg_z || is_full_bg) {
            int top_anchor = (min_ny > -0.90f && max_ny >= 0.85f);
            float scale = wide_ratio;
            if (top_anchor) {
                float span_y = 1.0f - min_ny;
                if (span_y > 0.40f) {
                    float need = 2.0f / span_y;
                    if (need > 1.65f) need = 1.65f;
                    if (need > scale) scale = need;
                }
            }
            for (int i = 0; i < 4; i++) {
                q[i].x *= scale;
                if (top_anchor) {
                    q[i].y = q[i].w - (q[i].w - q[i].y) * scale;
                } else {
                    q[i].y *= scale;
                }
            }
            return;
        }
    }

    /* 2) Full-width cinematic letterbox bars & screen fades (untextured or dark top/bottom band) */
    if (min_nx <= -0.94f && max_nx >= 0.94f) {
        int is_top_bot_band = ((max_ny >= 0.94f || min_ny <= -0.94f) && (max_ny - min_ny) <= 0.48f);
        if (tex_fmt == 0u || (max_c <= 0.15f && is_top_bot_band)) {
            for (int i = 0; i < 4; i++) {
                q[i].x *= wide_ratio;
            }
        }
    }
}

static void gx_push_vertex(uint8_t *ram) {
    g_gx.dbg_verts++;
    gx_sync_clip_to_ram(ram);
    float x = g_gx.cur_vx, y = g_gx.cur_vy, z = g_gx.cur_vz;
    const float *m = g_gx.mtx_clip;
    GxVert v;
#ifdef PSZ_ARCA_LINK
    arca_vertex(&v,x,y,z);
#endif
    v.x = x * m[0] + y * m[4] + z * m[8]  + m[12];
    v.y = x * m[1] + y * m[5] + z * m[9]  + m[13];
    v.z = x * m[2] + y * m[6] + z * m[10] + m[14];
    v.w = x * m[3] + y * m[7] + z * m[11] + m[15];
    v.r = g_gx.cur_r;
    v.g = g_gx.cur_g;
    v.b = g_gx.cur_b;

    uint32_t tmode = (g_gx.teximage_param >> 30) & 3u;
    if (tmode == 0) {
        v.u = g_gx.cur_s;
        v.v = g_gx.cur_t;
    } else if (tmode == 1) {
        const float *tm = g_gx.mtx_tex;
        v.u = g_gx.cur_s * tm[0] + g_gx.cur_t * tm[4] + (tm[8]  + tm[12]) * (1.0f / 16.0f);
        v.v = g_gx.cur_s * tm[1] + g_gx.cur_t * tm[5] + (tm[9]  + tm[13]) * (1.0f / 16.0f);
    } else if (tmode == 3) {
        const float *tm = g_gx.mtx_tex;
        v.u = (x * tm[0] + y * tm[4] + z * tm[8])  * (1.0f / 16.0f) + g_gx.cur_s;
        v.v = (x * tm[1] + y * tm[5] + z * tm[9])  * (1.0f / 16.0f) + g_gx.cur_t;
    } else {
        v.u = g_gx.cur_s;
        v.v = g_gx.cur_t;
    }

    if (!g_gx.in_prim) return;
    switch (g_gx.prim_type) {
    case 0: /* Triangles */
        g_gx.prim_v[g_gx.prim_cnt++] = v;
        if (g_gx.prim_cnt == 3) {
            gx_submit_tri(ram, &g_gx.prim_v[0], &g_gx.prim_v[1], &g_gx.prim_v[2]);
            g_gx.prim_cnt = 0;
        }
        break;
    case 1: /* Quads */
        g_gx.prim_v[g_gx.prim_cnt++] = v;
        if (g_gx.prim_cnt == 4) {
            GxVert q[4] = { g_gx.prim_v[0], g_gx.prim_v[1], g_gx.prim_v[2], g_gx.prim_v[3] };
            gx_expand_widescreen_quad(q);
            gx_submit_tri(ram, &q[0], &q[1], &q[2]);
            gx_submit_tri(ram, &q[0], &q[2], &q[3]);
            g_gx.prim_cnt = 0;
        }
        break;
    case 2: /* Triangle Strip */
        if (g_gx.prim_cnt < 3) {
            g_gx.prim_v[g_gx.prim_cnt++] = v;
            if (g_gx.prim_cnt == 3) {
                gx_submit_tri(ram, &g_gx.prim_v[0], &g_gx.prim_v[1], &g_gx.prim_v[2]);
                g_gx.strip_parity = 1;
            }
        } else {
            g_gx.prim_v[0] = g_gx.prim_v[1];
            g_gx.prim_v[1] = g_gx.prim_v[2];
            g_gx.prim_v[2] = v;
            if (g_gx.strip_parity)
                gx_submit_tri(ram, &g_gx.prim_v[0], &g_gx.prim_v[2], &g_gx.prim_v[1]);
            else
                gx_submit_tri(ram, &g_gx.prim_v[0], &g_gx.prim_v[1], &g_gx.prim_v[2]);
            g_gx.strip_parity ^= 1;
        }
        break;
    case 3: /* Quad Strip */
        if (g_gx.prim_cnt < 4) {
            g_gx.prim_v[g_gx.prim_cnt++] = v;
            if (g_gx.prim_cnt == 4) {
                gx_submit_tri(ram, &g_gx.prim_v[0], &g_gx.prim_v[1], &g_gx.prim_v[3]);
                gx_submit_tri(ram, &g_gx.prim_v[0], &g_gx.prim_v[3], &g_gx.prim_v[2]);
            }
        } else {
            g_gx.prim_v[0] = g_gx.prim_v[2];
            g_gx.prim_v[1] = g_gx.prim_v[3];
            g_gx.prim_v[2] = v;
            g_gx.prim_cnt = 3;
        }
        break;
    }
}

static void gx_exec_cmd(uint8_t *ram, uint8_t cmd, const uint32_t *p) {
    switch (cmd) {
    case 0x10: /* MTX_MODE */
        g_gx.mtx_mode = (int)(p[0] & 3u);
        break;
    case 0x11: /* MTX_PUSH */
        if (g_gx.mtx_mode == 0) {
            memcpy(g_gx.proj_stack, g_gx.mtx_proj, sizeof(g_gx.mtx_proj));
        } else if (g_gx.mtx_mode == 3) {
            memcpy(g_gx.tex_stack, g_gx.mtx_tex, sizeof(g_gx.mtx_tex));
        } else {
            int idx = g_gx.pos_sp & 31;
            memcpy(g_gx.pos_stack[idx], g_gx.mtx_pos, sizeof(g_gx.mtx_pos));
            memcpy(g_gx.vec_stack[idx], g_gx.mtx_vec, sizeof(g_gx.mtx_vec));
            g_gx.pos_sp = (g_gx.pos_sp + 1) & 31;
        }
        break;
    case 0x12: /* MTX_POP */
        if (g_gx.mtx_mode == 0) {
            memcpy(g_gx.mtx_proj, g_gx.proj_stack, sizeof(g_gx.mtx_proj));
            g_gx.clip_dirty = 1;
        } else if (g_gx.mtx_mode == 3) {
            memcpy(g_gx.mtx_tex, g_gx.tex_stack, sizeof(g_gx.mtx_tex));
        } else {
            int32_t off = ((int32_t)(p[0] << 26)) >> 26;
            g_gx.pos_sp = (g_gx.pos_sp - off) & 31;
            memcpy(g_gx.mtx_pos, g_gx.pos_stack[g_gx.pos_sp], sizeof(g_gx.mtx_pos));
            memcpy(g_gx.mtx_vec, g_gx.vec_stack[g_gx.pos_sp], sizeof(g_gx.mtx_vec));
            g_gx.clip_dirty = 1;
        }
        gx_sync_clip_to_ram(ram);
        break;
    case 0x13: { /* MTX_STORE */
        int idx = (int)(p[0] & 31u);
        if (g_gx.mtx_mode == 0) memcpy(g_gx.proj_stack, g_gx.mtx_proj, sizeof(g_gx.mtx_proj));
        else if (g_gx.mtx_mode == 3) memcpy(g_gx.tex_stack, g_gx.mtx_tex, sizeof(g_gx.mtx_tex));
        else {
            memcpy(g_gx.pos_stack[idx], g_gx.mtx_pos, sizeof(g_gx.mtx_pos));
            memcpy(g_gx.vec_stack[idx], g_gx.mtx_vec, sizeof(g_gx.mtx_vec));
        }
        break;
    }
    case 0x14: { /* MTX_RESTORE */
        int idx = (int)(p[0] & 31u);
        if (g_gx.mtx_mode == 0) { memcpy(g_gx.mtx_proj, g_gx.proj_stack, sizeof(g_gx.mtx_proj)); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 3) memcpy(g_gx.mtx_tex, g_gx.tex_stack, sizeof(g_gx.mtx_tex));
        else {
            memcpy(g_gx.mtx_pos, g_gx.pos_stack[idx], sizeof(g_gx.mtx_pos));
            memcpy(g_gx.mtx_vec, g_gx.vec_stack[idx], sizeof(g_gx.mtx_vec));
            g_gx.clip_dirty = 1;
        }
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x15: /* MTX_IDENTITY */
        if (g_gx.mtx_mode == 0) { gx_mtx_identity(g_gx.mtx_proj); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 1) { gx_mtx_identity(g_gx.mtx_pos); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 2) { gx_mtx_identity(g_gx.mtx_pos); gx_mtx_identity(g_gx.mtx_vec); g_gx.clip_dirty = 1; }
        else gx_mtx_identity(g_gx.mtx_tex);
        gx_sync_clip_to_ram(ram);
        break;
    case 0x16: { /* MTX_LOAD_4x4 */
        float m[16];
        for (int i = 0; i < 16; i++) m[i] = (float)(int32_t)p[i] * (1.0f / 4096.0f);
        if (g_gx.mtx_mode == 0) { memcpy(g_gx.mtx_proj, m, sizeof(m)); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 1) { memcpy(g_gx.mtx_pos, m, sizeof(m)); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 2) { memcpy(g_gx.mtx_pos, m, sizeof(m)); memcpy(g_gx.mtx_vec, m, sizeof(m)); g_gx.clip_dirty = 1; }
        else memcpy(g_gx.mtx_tex, m, sizeof(m));
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x17: { /* MTX_LOAD_4x3 */
        float m[16];
        gx_mtx_identity(m);
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 3; c++)
                m[r * 4 + c] = (float)(int32_t)p[r * 3 + c] * (1.0f / 4096.0f);
        if (g_gx.mtx_mode == 0) { memcpy(g_gx.mtx_proj, m, sizeof(m)); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 1) { memcpy(g_gx.mtx_pos, m, sizeof(m)); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 2) { memcpy(g_gx.mtx_pos, m, sizeof(m)); memcpy(g_gx.mtx_vec, m, sizeof(m)); g_gx.clip_dirty = 1; }
        else memcpy(g_gx.mtx_tex, m, sizeof(m));
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x18: { /* MTX_MULT_4x4 */
        float m[16];
        for (int i = 0; i < 16; i++) m[i] = (float)(int32_t)p[i] * (1.0f / 4096.0f);
        if (g_gx.mtx_mode == 0) { gx_mtx_mul(g_gx.mtx_proj, m, g_gx.mtx_proj); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 1) { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 2) { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); gx_mtx_mul(g_gx.mtx_vec, m, g_gx.mtx_vec); g_gx.clip_dirty = 1; }
        else gx_mtx_mul(g_gx.mtx_tex, m, g_gx.mtx_tex);
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x19: { /* MTX_MULT_4x3 */
        float m[16];
        gx_mtx_identity(m);
        for (int r = 0; r < 4; r++)
            for (int c = 0; c < 3; c++)
                m[r * 4 + c] = (float)(int32_t)p[r * 3 + c] * (1.0f / 4096.0f);
        if (g_gx.mtx_mode == 0) { gx_mtx_mul(g_gx.mtx_proj, m, g_gx.mtx_proj); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 1) { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 2) { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); gx_mtx_mul(g_gx.mtx_vec, m, g_gx.mtx_vec); g_gx.clip_dirty = 1; }
        else gx_mtx_mul(g_gx.mtx_tex, m, g_gx.mtx_tex);
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x1a: { /* MTX_MULT_3x3 */
        float m[16];
        gx_mtx_identity(m);
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                m[r * 4 + c] = (float)(int32_t)p[r * 3 + c] * (1.0f / 4096.0f);
        if (g_gx.mtx_mode == 0) { gx_mtx_mul(g_gx.mtx_proj, m, g_gx.mtx_proj); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 1) { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 2) { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); gx_mtx_mul(g_gx.mtx_vec, m, g_gx.mtx_vec); g_gx.clip_dirty = 1; }
        else gx_mtx_mul(g_gx.mtx_tex, m, g_gx.mtx_tex);
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x1b: { /* MTX_SCALE (does NOT affect Vector matrix per DS spec) */
        float m[16];
        gx_mtx_identity(m);
        m[0]  = (float)(int32_t)p[0] * (1.0f / 4096.0f);
        m[5]  = (float)(int32_t)p[1] * (1.0f / 4096.0f);
        m[10] = (float)(int32_t)p[2] * (1.0f / 4096.0f);
        if (g_gx.mtx_mode == 0) { gx_mtx_mul(g_gx.mtx_proj, m, g_gx.mtx_proj); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 3) gx_mtx_mul(g_gx.mtx_tex, m, g_gx.mtx_tex);
        else { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); g_gx.clip_dirty = 1; }
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x1c: { /* MTX_TRANS */
        float m[16];
        gx_mtx_identity(m);
        m[12] = (float)(int32_t)p[0] * (1.0f / 4096.0f);
        m[13] = (float)(int32_t)p[1] * (1.0f / 4096.0f);
        m[14] = (float)(int32_t)p[2] * (1.0f / 4096.0f);
        if (g_gx.mtx_mode == 0) { gx_mtx_mul(g_gx.mtx_proj, m, g_gx.mtx_proj); g_gx.clip_dirty = 1; }
        else if (g_gx.mtx_mode == 3) gx_mtx_mul(g_gx.mtx_tex, m, g_gx.mtx_tex);
        else { gx_mtx_mul(g_gx.mtx_pos, m, g_gx.mtx_pos); g_gx.clip_dirty = 1; }
        gx_sync_clip_to_ram(ram);
        break;
    }
    case 0x20: /* COLOR */
        g_gx.cur_r = (float)(p[0] & 31u) * (1.0f / 31.0f);
        g_gx.cur_g = (float)((p[0] >> 5) & 31u) * (1.0f / 31.0f);
        g_gx.cur_b = (float)((p[0] >> 10) & 31u) * (1.0f / 31.0f);
        break;
    case 0x21: { /* NORMAL */
        float nx = (float)(((int32_t)(p[0] << 22)) >> 22) * (1.0f / 512.0f);
        float ny = (float)(((int32_t)(p[0] << 12)) >> 22) * (1.0f / 512.0f);
        float nz = (float)(((int32_t)(p[0] << 2))  >> 22) * (1.0f / 512.0f);
        const float *vm = g_gx.mtx_vec;
        float tx = nx * vm[0] + ny * vm[4] + nz * vm[8];
        float ty = nx * vm[1] + ny * vm[5] + nz * vm[9];
        float tz = nx * vm[2] + ny * vm[6] + nz * vm[10];
        if (((g_gx.teximage_param >> 30) & 3u) == 2u) {
            const float *tm = g_gx.mtx_tex;
            g_gx.cur_s += (nx * tm[0] + ny * tm[4] + nz * tm[8])  * (1.0f / 16.0f);
            g_gx.cur_t += (nx * tm[1] + ny * tm[5] + nz * tm[9])  * (1.0f / 16.0f);
        }
        float cr = g_gx.emi_r, cg = g_gx.emi_g, cb = g_gx.emi_b;
        for (int li = 0; li < 4; li++) {
            if (!(g_gx.poly_attr & (1u << li))) continue;
            float dot = -(g_gx.light_dir[li][0] * tx + g_gx.light_dir[li][1] * ty + g_gx.light_dir[li][2] * tz);
            if (dot < 0.0f) dot = 0.0f;
            if (dot > 1.0f) dot = 1.0f;
            cr += (g_gx.dif_r * dot + g_gx.amb_r) * g_gx.light_col[li][0];
            cg += (g_gx.dif_g * dot + g_gx.amb_g) * g_gx.light_col[li][1];
            cb += (g_gx.dif_b * dot + g_gx.amb_b) * g_gx.light_col[li][2];
        }
        if ((g_gx.poly_attr & 0xfu) == 0u) {
            cr = g_gx.dif_r; cg = g_gx.dif_g; cb = g_gx.dif_b;
        }
        g_gx.cur_r = fminf(1.0f, fmaxf(0.0f, cr));
        g_gx.cur_g = fminf(1.0f, fmaxf(0.0f, cg));
        g_gx.cur_b = fminf(1.0f, fmaxf(0.0f, cb));
        break;
    }
    case 0x22: /* TEXCOORD */
        g_gx.cur_s = (float)(int16_t)(p[0] & 0xffffu) * (1.0f / 16.0f);
        g_gx.cur_t = (float)(int16_t)(p[0] >> 16) * (1.0f / 16.0f);
        break;
    case 0x23: /* VTX_16 */
        g_gx.cur_vx = (float)(int16_t)(p[0] & 0xffffu) * (1.0f / 4096.0f);
        g_gx.cur_vy = (float)(int16_t)(p[0] >> 16) * (1.0f / 4096.0f);
        g_gx.cur_vz = (float)(int16_t)(p[1] & 0xffffu) * (1.0f / 4096.0f);
        gx_push_vertex(ram);
        break;
    case 0x24: /* VTX_10 */
        g_gx.cur_vx = (float)(((int32_t)(p[0] << 22)) >> 22) * (1.0f / 64.0f);
        g_gx.cur_vy = (float)(((int32_t)(p[0] << 12)) >> 22) * (1.0f / 64.0f);
        g_gx.cur_vz = (float)(((int32_t)(p[0] << 2))  >> 22) * (1.0f / 64.0f);
        gx_push_vertex(ram);
        break;
    case 0x25: /* VTX_XY */
        g_gx.cur_vx = (float)(int16_t)(p[0] & 0xffffu) * (1.0f / 4096.0f);
        g_gx.cur_vy = (float)(int16_t)(p[0] >> 16) * (1.0f / 4096.0f);
        gx_push_vertex(ram);
        break;
    case 0x26: /* VTX_XZ */
        g_gx.cur_vx = (float)(int16_t)(p[0] & 0xffffu) * (1.0f / 4096.0f);
        g_gx.cur_vz = (float)(int16_t)(p[0] >> 16) * (1.0f / 4096.0f);
        gx_push_vertex(ram);
        break;
    case 0x27: /* VTX_YZ */
        g_gx.cur_vy = (float)(int16_t)(p[0] & 0xffffu) * (1.0f / 4096.0f);
        g_gx.cur_vz = (float)(int16_t)(p[0] >> 16) * (1.0f / 4096.0f);
        gx_push_vertex(ram);
        break;
    case 0x28: /* VTX_DIFF */
        g_gx.cur_vx += (float)(((int32_t)(p[0] << 22)) >> 22) * (1.0f / 4096.0f);
        g_gx.cur_vy += (float)(((int32_t)(p[0] << 12)) >> 22) * (1.0f / 4096.0f);
        g_gx.cur_vz += (float)(((int32_t)(p[0] << 2))  >> 22) * (1.0f / 4096.0f);
        gx_push_vertex(ram);
        break;
    case 0x29: /* POLYGON_ATTR (latched at BEGIN_VTXS) */
        g_gx.poly_attr_next = p[0];
        break;
    case 0x2a: /* TEXIMAGE_PARAM */
        g_gx.teximage_param = p[0];
        break;
    case 0x2b: /* PLTT_BASE */
        g_gx.pltt_base = p[0];
        break;
    case 0x30: /* DIF_AMB */
        g_gx.dif_r = (float)(p[0] & 31u) * (1.0f / 31.0f);
        g_gx.dif_g = (float)((p[0] >> 5) & 31u) * (1.0f / 31.0f);
        g_gx.dif_b = (float)((p[0] >> 10) & 31u) * (1.0f / 31.0f);
        g_gx.amb_r = (float)((p[0] >> 16) & 31u) * (1.0f / 31.0f);
        g_gx.amb_g = (float)((p[0] >> 21) & 31u) * (1.0f / 31.0f);
        g_gx.amb_b = (float)((p[0] >> 26) & 31u) * (1.0f / 31.0f);
        if (p[0] & 0x8000u) {
            g_gx.cur_r = g_gx.dif_r; g_gx.cur_g = g_gx.dif_g; g_gx.cur_b = g_gx.dif_b;
        }
        break;
    case 0x31: /* SPE_EMI */
        g_gx.spe_r = (float)(p[0] & 31u) * (1.0f / 31.0f);
        g_gx.spe_g = (float)((p[0] >> 5) & 31u) * (1.0f / 31.0f);
        g_gx.spe_b = (float)((p[0] >> 10) & 31u) * (1.0f / 31.0f);
        g_gx.emi_r = (float)((p[0] >> 16) & 31u) * (1.0f / 31.0f);
        g_gx.emi_g = (float)((p[0] >> 21) & 31u) * (1.0f / 31.0f);
        g_gx.emi_b = (float)((p[0] >> 26) & 31u) * (1.0f / 31.0f);
        break;
    case 0x32: { /* LIGHT_VECTOR */
        int li = (int)((p[0] >> 30) & 3u);
        float lx = (float)(((int32_t)(p[0] << 22)) >> 22) * (1.0f / 512.0f);
        float ly = (float)(((int32_t)(p[0] << 12)) >> 22) * (1.0f / 512.0f);
        float lz = (float)(((int32_t)(p[0] << 2))  >> 22) * (1.0f / 512.0f);
        const float *vm = g_gx.mtx_vec;
        g_gx.light_dir[li][0] = lx * vm[0] + ly * vm[4] + lz * vm[8];
        g_gx.light_dir[li][1] = lx * vm[1] + ly * vm[5] + lz * vm[9];
        g_gx.light_dir[li][2] = lx * vm[2] + ly * vm[6] + lz * vm[10];
        break;
    }
    case 0x33: { /* LIGHT_COLOR */
        int li = (int)((p[0] >> 30) & 3u);
        g_gx.light_col[li][0] = (float)(p[0] & 31u) * (1.0f / 31.0f);
        g_gx.light_col[li][1] = (float)((p[0] >> 5) & 31u) * (1.0f / 31.0f);
        g_gx.light_col[li][2] = (float)((p[0] >> 10) & 31u) * (1.0f / 31.0f);
        break;
    }
    case 0x40: /* BEGIN_VTXS */
        g_gx.dbg_begins++;
        g_gx.poly_attr = g_gx.poly_attr_next;
        g_gx.prim_type = (int)(p[0] & 3u);
        g_gx.in_prim = 1;
        g_gx.prim_cnt = 0;
        g_gx.strip_parity = 0;
        break;
    case 0x41: /* END_VTXS */
        g_gx.in_prim = 0;
        g_gx.prim_cnt = 0;
        break;
    case 0x50: { /* SWAP_BUFFERS */
#ifdef PSZ_ARCA_LINK
        arca_drawn=0;
#endif
        /* Flush deferred translucent triangles over the finalized opaque Z-buffer */
        if (g_gx.trans_cnt > 0) {
            uint32_t sv_pa = g_gx.poly_attr;
            uint32_t sv_ti = g_gx.teximage_param;
            uint32_t sv_pb = g_gx.pltt_base;
            int sv_x0 = g_gx.vp_x0, sv_y0 = g_gx.vp_y0, sv_x1 = g_gx.vp_x1, sv_y1 = g_gx.vp_y1;
            for (int ti = 0; ti < g_gx.trans_cnt; ti++) {
                const GxTransTri *tt = &g_gx.trans_tris[ti];
                g_gx.poly_attr = tt->poly_attr;
                g_gx.teximage_param = tt->teximage_param;
                g_gx.pltt_base = tt->pltt_base;
                g_gx.vp_x0 = tt->vp_x0; g_gx.vp_y0 = tt->vp_y0;
                g_gx.vp_x1 = tt->vp_x1; g_gx.vp_y1 = tt->vp_y1;
                gx_raster_tri_clipped(ram, &tt->v0, &tt->v1, &tt->v2);
            }
            g_gx.poly_attr = sv_pa;
            g_gx.teximage_param = sv_ti;
            g_gx.pltt_base = sv_pb;
            g_gx.vp_x0 = sv_x0; g_gx.vp_y0 = sv_y0; g_gx.vp_x1 = sv_x1; g_gx.vp_y1 = sv_y1;
            g_gx.trans_cnt = 0;
        }
        /* Clear backbuffer according to CLEAR_COLOR (0x04000350) and CLEAR_DEPTH (0x04000354) */
        uint32_t cc = 0;
        if (ram) {
            cc = (uint32_t)ram[0x04000350u] | ((uint32_t)ram[0x04000351u] << 8) |
                 ((uint32_t)ram[0x04000352u] << 16) | ((uint32_t)ram[0x04000353u] << 24);
        }
        uint32_t ca5 = (cc >> 16) & 31u;
        uint32_t clear_px = 0u;
        if (ca5 != 0u) {
            uint32_t r5 = cc & 31u, g5 = (cc >> 5) & 31u, b5 = (cc >> 10) & 31u;
            if (r5 >= 14u && b5 >= 14u && g5 <= 8u && r5 >= g5 + 8u && b5 >= g5 + 8u) {
                /* PSZ sets CLEAR_COLOR to bright magenta/purple in Dairon City;
                 * replace with a clean dark slate-blue so widescreen & shop views never show purple. */
                clear_px = 0xff141c2au;
            } else {
                clear_px = gx_bgr555_to_argb((uint16_t)(cc & 0x7fffu), (uint8_t)((ca5 << 3) | (ca5 >> 2)));
            }
        }
#ifdef PSZ_GX_HW_BACKEND
        g_gx.has_front = 1;
        g_gx.tri_drawn_last = g_gx.tri_drawn_frame;
        g_gx.tri_drawn_frame = 0;
        g_gx.swap_count++;
        psz_gx_hw_swap_buffers(clear_px);
#else
#ifdef PSZ_GX_RUNTIME_HW
        if (g_gx.hw_enabled) {
            g_gx.has_front = 1;
            g_gx.tri_drawn_last = g_gx.tri_drawn_frame;
            g_gx.tri_drawn_frame = 0;
            g_gx.swap_count++;
            psz_gx_hw_swap_buffers(clear_px);
            break;
        }
#endif
        int npix = (g_gx.w > 0 && g_gx.h > 0) ? (g_gx.w * g_gx.h) : (GX_W * GX_H);
        memcpy(g_gx.fb_front, g_gx.fb_draw, (size_t)npix * sizeof(uint32_t));
        g_gx.fb_premul = 0;
        g_gx.has_front = 1;
        g_gx.tri_drawn_last = g_gx.tri_drawn_frame;
        g_gx.tri_drawn_frame = 0;
        g_gx.swap_count++;
        for (int i = 0; i < npix; i++) {
            g_gx.fb_draw[i] = clear_px;
            g_gx.zbuf[i] = 1.0f;
        }
#endif
        break;
    }
    case 0x60: /* VIEWPORT */
        g_gx.vp_x0 = (int)(p[0] & 0xffu);
        g_gx.vp_y0 = (int)((p[0] >> 8) & 0xffu);
        g_gx.vp_x1 = (int)((p[0] >> 16) & 0xffu);
        g_gx.vp_y1 = (int)((p[0] >> 24) & 0xffu);
        if (g_gx.vp_x1 < g_gx.vp_x0) g_gx.vp_x1 = 255;
        if (g_gx.vp_y1 < g_gx.vp_y0) g_gx.vp_y1 = 191;
        break;
    default:
        break;
    }
}

static void gx_advance_fifo(uint8_t *ram) {
    while (g_gx.cur_need == 0 && g_gx.fifo_cmd_pos < g_gx.fifo_cmd_cnt) {
        uint8_t c = g_gx.fifo_cmds[g_gx.fifo_cmd_pos++];
        if (c == 0) continue; /* NOP */
        int n = gx_cmd_param_count(c);
        if (n == 0) {
            gx_exec_cmd(ram, c, NULL);
        } else {
            g_gx.cur_cmd = c;
            g_gx.cur_need = n;
            g_gx.cur_got = 0;
            return;
        }
    }
}

static void gx_process_mmio_write32(uint8_t *ram, uint32_t addr, uint32_t val) {
    if (addr >= 0x04000400u && addr < 0x04000440u) {
        /* Packed GXFIFO stream */
        if (g_gx.cur_need > 0) {
            g_gx.cur_params[g_gx.cur_got++] = val;
            if (g_gx.cur_got >= g_gx.cur_need) {
                uint8_t c = g_gx.cur_cmd;
                g_gx.cur_need = 0;
                g_gx.cur_got = 0;
                gx_exec_cmd(ram, c, g_gx.cur_params);
                gx_advance_fifo(ram);
            }
        } else {
            g_gx.fifo_cmds[0] = (uint8_t)(val & 0xffu);
            g_gx.fifo_cmds[1] = (uint8_t)((val >> 8) & 0xffu);
            g_gx.fifo_cmds[2] = (uint8_t)((val >> 16) & 0xffu);
            g_gx.fifo_cmds[3] = (uint8_t)((val >> 24) & 0xffu);
            g_gx.fifo_cmd_pos = 0;
            g_gx.fifo_cmd_cnt = 4;
            gx_advance_fifo(ram);
        }
    } else if (addr >= 0x04000440u && addr < 0x04000600u) {
        /* Direct GX command register write */
        uint8_t cmd = (uint8_t)((addr - 0x04000400u) >> 2);
        int need = gx_cmd_param_count(cmd);
        if (need == 0) {
            gx_exec_cmd(ram, cmd, NULL);
        } else if (need == 1) {
            uint32_t p0 = val;
            gx_exec_cmd(ram, cmd, &p0);
        } else {
            if (g_gx.cur_cmd != cmd || g_gx.cur_need != need) {
                g_gx.cur_cmd = cmd;
                g_gx.cur_need = need;
                g_gx.cur_got = 0;
            }
            g_gx.cur_params[g_gx.cur_got++] = val;
            if (g_gx.cur_got >= g_gx.cur_need) {
                g_gx.cur_need = 0;
                g_gx.cur_got = 0;
                gx_exec_cmd(ram, cmd, g_gx.cur_params);
            }
        }
    }
}

#endif
