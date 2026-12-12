/* Shared Desktop Hardware 3D Frontend for Phantasy Star Zero.
 *
 * Bridges psz_gx3d.h (GXFIFO capture + near-plane clipping) to any native GPU
 * backend (DirectX 11, DirectX 12, Vulkan, OpenGL, Metal) with O(1) DS VRAM
 * texture caching, hardware alpha-test Pass 0, back-to-front translucent Pass 1,
 * and seamless Software CPU fallback.
 */
#ifndef PSZ_GPU_3D_H
#define PSZ_GPU_3D_H

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gpu/psz_gpu_types.h"

#define PSZ_GPU_TEX_LUT_SIZE 2048u

typedef struct {
    int      used;
    uint32_t texparam;
    uint32_t pltt_base;
    uint32_t hash;
    uint32_t last_frame;
    int      tw, th;
    float    inv_tw, inv_th;
    uint8_t  has_alpha_holes;
    uint8_t  has_semi_alpha;
    uint8_t  rep_s;
    uint8_t  rep_t;
    uint64_t alpha_cell_mask;
} PszGpuTexEntry;

typedef struct {
    PszGpuVert v[3];
    int16_t    tex_slot;
    uint8_t    depth_write;
    uint8_t    pad;
    float      depth_key;
} PszGpuTransTri;

typedef struct {
    const PszGpuOps *ops;
    int              active_id;
    int              requested_id;

    /* DS texture cache */
    PszGpuTexEntry   tex_cache[PSZ_GPU_MAX_TEX_SLOTS];
    int16_t          tex_lut[PSZ_GPU_TEX_LUT_SIZE];
    int              tex_used_cnt;
    uint32_t         tex_frame_id;
    uint32_t         last_texparam;
    uint32_t         last_pltt_base;
    int              last_tex_slot;
    int              need_tex_flush;
    int              render_fail_cnt;
    uint32_t         dbg_tex_uploads;
    uint32_t         dbg_tex_evicts;

    /* Double-buffered 3D frame draw lists */
    PszGpuVert       tri_verts_build[PSZ_GPU_MAX_3D_VERTS];
    PszGpuBatch      batches_build[PSZ_GPU_MAX_3D_BATCHES];
    uint32_t         build_v_cnt;
    uint32_t         build_b_cnt;
    PszGpuTransTri   trans_build[PSZ_GPU_MAX_TRANS_TRIS];
    uint32_t         build_t_cnt;

    PszGpuVert       tri_verts_front[PSZ_GPU_MAX_3D_VERTS];
    PszGpuBatch      batches_front[PSZ_GPU_MAX_3D_BATCHES];
    uint32_t         front_v_cnt;
    uint32_t         front_b_cnt;
    uint32_t         front_clear_argb;
    int              front_dirty;
    int              last_render_w;
    int              last_render_h;

    /* Cached clip-space viewport transform (zero divisions per triangle) */
    int              vp_cache_valid;
    int              vp_c_x0, vp_c_y0, vp_c_x1, vp_c_y1, vp_c_bw;
    float            vp_c_shift, vp_ax, vp_bx, vp_ay, vp_by;
} PszGpuState;

static PszGpuState g_gpu;

static inline uint32_t psz_gpu_argb_to_rgba(uint32_t p) {
    /* ARGB8888 -> RGBA8888 (R=bits 0..7, G=8..15, B=16..23, A=24..31) */
    return (p & 0xff00ff00u) | ((p & 0xffu) << 16) | ((p >> 16) & 0xffu);
}

static inline uint32_t psz_gpu_pack_rgba_f(float r, float g, float b, uint32_t a) {
    if (r < 0.0f) r = 0.0f; else if (r > 1.0f) r = 1.0f;
    if (g < 0.0f) g = 0.0f; else if (g > 1.0f) g = 1.0f;
    if (b < 0.0f) b = 0.0f; else if (b > 1.0f) b = 1.0f;
    uint32_t ri = (uint32_t)(r * 255.0f + 0.5f);
    uint32_t gi = (uint32_t)(g * 255.0f + 0.5f);
    uint32_t bi = (uint32_t)(b * 255.0f + 0.5f);
    return (a << 24) | (bi << 16) | (gi << 8) | ri;
}

static void psz_gpu_reset_tex_cache(void) {
    memset(g_gpu.tex_cache, 0, sizeof(g_gpu.tex_cache));
    for (uint32_t i = 0; i < PSZ_GPU_TEX_LUT_SIZE; i++) g_gpu.tex_lut[i] = -1;
    g_gpu.tex_used_cnt   = 0;
    g_gpu.last_tex_slot  = -2;
    g_gpu.last_texparam  = 0;
    g_gpu.last_pltt_base = 0;
    g_gpu.need_tex_flush = 0;
    if (g_gpu.ops && g_gpu.ops->clear_textures) {
        g_gpu.ops->clear_textures();
    }
}

static const char *psz_gpu_id_to_ini(int id) {
    switch (id) {
    case PSZ_GPU_D3D11:    return "d3d11";
    case PSZ_GPU_D3D12:    return "d3d12";
    case PSZ_GPU_VULKAN:   return "vulkan";
    case PSZ_GPU_OPENGL:   return "opengl";
    case PSZ_GPU_METAL:    return "metal";
    case PSZ_GPU_GLES3:    return "gles3";
    case PSZ_GPU_WEBGL:    return "webgl";
    case PSZ_GPU_SOFTWARE: return "software";
    default:               return "auto";
    }
}

#ifndef __wasm__
static int psz_gpu_id_from_str(const char *s) {
    if (!s || !s[0]) return PSZ_GPU_AUTO;
    if (strcasecmp(s, "d3d11") == 0 || strcasecmp(s, "dx11") == 0 || strcasecmp(s, "directx11") == 0 || strcasecmp(s, "direct3d11") == 0)
        return PSZ_GPU_D3D11;
    if (strcasecmp(s, "d3d12") == 0 || strcasecmp(s, "dx12") == 0 || strcasecmp(s, "directx12") == 0 || strcasecmp(s, "direct3d12") == 0)
        return PSZ_GPU_D3D12;
    if (strcasecmp(s, "vulkan") == 0 || strcasecmp(s, "vk") == 0)
        return PSZ_GPU_VULKAN;
    if (strcasecmp(s, "opengl") == 0 || strcasecmp(s, "gl") == 0)
        return PSZ_GPU_OPENGL;
    if (strcasecmp(s, "metal") == 0 || strcasecmp(s, "mtl") == 0)
        return PSZ_GPU_METAL;
    if (strcasecmp(s, "gles") == 0 || strcasecmp(s, "gles3") == 0 || strcasecmp(s, "opengles") == 0)
        return PSZ_GPU_GLES3;
    if (strcasecmp(s, "webgl") == 0 || strcasecmp(s, "webgl2") == 0)
        return PSZ_GPU_WEBGL;
    if (strcasecmp(s, "software") == 0 || strcasecmp(s, "cpu") == 0 || strcasecmp(s, "sw") == 0)
        return PSZ_GPU_SOFTWARE;
    return PSZ_GPU_AUTO;
}
#endif

static const char *psz_gpu_preferred_sdl_driver(int req_id) {
    switch (req_id) {
#ifdef _WIN32
    case PSZ_GPU_D3D11:  return "direct3d11";
    case PSZ_GPU_D3D12:  return "direct3d12";
    case PSZ_GPU_OPENGL: return "opengl";
    case PSZ_GPU_AUTO:   return "direct3d11";
#elif defined(__APPLE__)
    case PSZ_GPU_METAL:  return "metal";
    case PSZ_GPU_OPENGL: return "opengl";
    case PSZ_GPU_AUTO:   return "metal";
#else
    case PSZ_GPU_OPENGL: return "opengl";
#endif
    default:             return NULL;
    }
}

static const PszGpuOps *psz_gpu_ops_for_id(int id) {
    switch (id) {
#ifdef _WIN32
    case PSZ_GPU_D3D11:  return &g_psz_gpu_d3d11;
    case PSZ_GPU_D3D12:  return &g_psz_gpu_d3d12;
#endif
#ifdef __APPLE__
    case PSZ_GPU_METAL:  return &g_psz_gpu_metal;
#endif
#ifdef __ANDROID__
    case PSZ_GPU_GLES3:  return &g_psz_gpu_gles3;
    case PSZ_GPU_VULKAN: return &g_psz_gpu_vulkan;
#elif defined(__wasm__)
    case PSZ_GPU_WEBGL:  return &g_psz_gpu_webgl;
#else
    case PSZ_GPU_VULKAN: return &g_psz_gpu_vulkan;
    case PSZ_GPU_OPENGL: return &g_psz_gpu_opengl;
#endif
    default:             return NULL;
    }
}

static const char *psz_gpu_active_tag(void) {
    if (g_gpu.ops && g_gx.hw_enabled) return g_gpu.ops->name;
    return "CPU";
}

static void psz_gpu_shutdown(void) {
    if (g_gpu.ops && g_gpu.ops->shutdown) {
        g_gpu.ops->shutdown();
    }
    g_gpu.ops = NULL;
    g_gpu.active_id = PSZ_GPU_SOFTWARE;
    g_gx.hw_enabled = 0;
    g_gx.fb_premul = 0;
    g_gpu.build_v_cnt = 0;
    g_gpu.build_b_cnt = 0;
    g_gpu.build_t_cnt = 0;
    g_gpu.front_v_cnt = 0;
    g_gpu.front_b_cnt = 0;
    g_gpu.front_dirty = 0;
    g_gpu.last_render_w = 0;
    g_gpu.last_render_h = 0;
}

/* Initialize requested GPU backend with graceful platform fallback -> Software CPU. */
static int psz_gpu_init_backend(int req_id, int headless) {
    psz_gpu_shutdown();
    g_gpu.requested_id = req_id;
    g_gpu.vp_cache_valid = 0;

    if (headless || req_id == PSZ_GPU_SOFTWARE) {
        g_gpu.active_id = PSZ_GPU_SOFTWARE;
        g_gx.hw_enabled = 0;
        g_gx.fb_premul = 0;
        return PSZ_GPU_SOFTWARE;
    }

    int order[6];
    int n = 0;
    if (req_id != PSZ_GPU_AUTO) {
        order[n++] = req_id;
    }
#ifdef _WIN32
    order[n++] = PSZ_GPU_D3D11;
    order[n++] = PSZ_GPU_D3D12;
    order[n++] = PSZ_GPU_VULKAN;
    order[n++] = PSZ_GPU_OPENGL;
#elif defined(__APPLE__)
    order[n++] = PSZ_GPU_METAL;
    order[n++] = PSZ_GPU_OPENGL;
    order[n++] = PSZ_GPU_VULKAN;
#elif defined(__ANDROID__)
    order[n++] = PSZ_GPU_GLES3;
    order[n++] = PSZ_GPU_VULKAN;
#elif defined(__wasm__)
    order[n++] = PSZ_GPU_WEBGL;
#else
    order[n++] = PSZ_GPU_VULKAN;
    order[n++] = PSZ_GPU_OPENGL;
#endif

    for (int i = 0; i < n; i++) {
        int cand = order[i];
        int dup = 0;
        for (int j = 0; j < i; j++) {
            if (order[j] == cand) { dup = 1; break; }
        }
        if (dup) continue;
        const PszGpuOps *ops = psz_gpu_ops_for_id(cand);
        if (!ops || !ops->init) continue;
        if (ops->init()) {
            g_gpu.ops = ops;
            g_gpu.active_id = cand;
            psz_gpu_reset_tex_cache();
            g_gpu.tex_frame_id++;
            g_gx.hw_enabled = 1;
            g_gx.fb_premul = 1;
            return cand;
        }
    }

    g_gpu.active_id = PSZ_GPU_SOFTWARE;
    g_gx.hw_enabled = 0;
    g_gx.fb_premul = 0;
    return PSZ_GPU_SOFTWARE;
}

/* ---- DS Texture Cache (decodes DS VRAM texture once per unique VRAM+palette state) ---- */
static uint32_t psz_gpu_hash_ds_tex(const uint8_t *ram, const GxTexCtx *ctx) {
    uint32_t h = 2166136261u;
    h = (h ^ ((uint32_t)ctx->fmt | ((uint32_t)ctx->tw << 4) | ((uint32_t)ctx->th << 16) |
              ((uint32_t)ctx->col0_trans << 28) | ((uint32_t)ctx->rep_s << 29) |
              ((uint32_t)ctx->flip_s << 30) | ((uint32_t)ctx->rep_t << 31))) * 16777619u;
    h = (h ^ ((uint32_t)ctx->flip_t | (ctx->vram_off << 2))) * 16777619u;
    /* Include live VRAMCNT_A..G bank mapping registers so bank remaps on room loads invalidate cleanly */
    if (ram) {
        uint32_t vcnt0 = (uint32_t)ram[0x04000240u] | ((uint32_t)ram[0x04000241u] << 8) |
                         ((uint32_t)ram[0x04000242u] << 16) | ((uint32_t)ram[0x04000243u] << 24);
        uint32_t vcnt1 = (uint32_t)ram[0x04000244u] | ((uint32_t)ram[0x04000245u] << 8) |
                         ((uint32_t)ram[0x04000246u] << 16);
        h = (h ^ vcnt0) * 16777619u;
        h = (h ^ vcnt1) * 16777619u;
    }
    uint32_t total_px = (uint32_t)(ctx->tw * ctx->th);
    uint32_t byte_len = total_px;
    if (ctx->fmt == 2) byte_len = total_px >> 2;
    else if (ctx->fmt == 3) byte_len = total_px >> 1;
    else if (ctx->fmt == 5) byte_len = total_px >> 2;
    else if (ctx->fmt == 7) byte_len = total_px << 1;
    uint32_t step = (byte_len > 256u) ? (byte_len >> 7) : 4u;
    if (step < 4u) step = 4u;
    for (uint32_t o = 0; o < byte_len; o += step) {
        h = (h ^ gx_ctx_tex_u32(ctx, ctx->vram_off + o)) * 16777619u;
    }
    if (ctx->fmt == 5) {
        /* Format 5 (4x4 compressed): hash the palette-index table block too */
        uint32_t num_blks = total_px >> 4;
        uint32_t bstep = (num_blks > 64u) ? (num_blks >> 6) : 1u;
        if (bstep < 1u) bstep = 1u;
        for (uint32_t bi = 0; bi < num_blks; bi += bstep) {
            uint32_t tex_addr = ctx->vram_off + bi * 4u;
            uint32_t pal_idx_addr = 0x20000u + ((tex_addr & 0x1ffffu) >> 1);
            if (tex_addr >= 0x40000u) pal_idx_addr += 0x10000u;
            uint16_t pinfo = gx_ctx_tex_u16(ctx, pal_idx_addr);
            h = (h ^ (uint32_t)pinfo) * 16777619u;
            uint32_t poffs = ctx->pbase + (uint32_t)(pinfo & 0x3fffu) * 4u;
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, poffs + 0u)) * 16777619u;
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, poffs + 2u)) * 16777619u;
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, poffs + 4u)) * 16777619u;
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, poffs + 6u)) * 16777619u;
        }
    } else if (ctx->fmt != 7) {
        /* Hash full palette (256 entries max = 512 bytes) so Dressing Room color swaps
         * and dynamic UI/title palettes never hit stale GPU texture cache entries (#79/#80). */
        uint32_t plen = (ctx->fmt == 4) ? 512u : ((ctx->fmt == 1) ? 64u : 32u);
        for (uint32_t o = 0; o < plen; o += 2u) {
            h = (h ^ (uint32_t)gx_ctx_pltt_u16(ctx, ctx->pbase + o)) * 16777619u;
        }
    }
    return h;
}

static inline uint32_t psz_gpu_tex_lut_hash(uint32_t texparam, uint32_t pltt_base) {
    uint32_t h = texparam ^ (pltt_base * 2654435761u);
    h ^= h >> 16;
    return h & (PSZ_GPU_TEX_LUT_SIZE - 1u);
}

static void psz_gpu_rebuild_tex_lut(void) {
    for (uint32_t i = 0; i < PSZ_GPU_TEX_LUT_SIZE; i++) g_gpu.tex_lut[i] = -1;
    for (int si = 0; si < g_gpu.tex_used_cnt; si++) {
        const PszGpuTexEntry *e = &g_gpu.tex_cache[si];
        if (!e->used) continue;
        uint32_t li = psz_gpu_tex_lut_hash(e->texparam, e->pltt_base);
        for (uint32_t probe = 0; probe < PSZ_GPU_TEX_LUT_SIZE; probe++) {
            uint32_t idx_l = (li + probe) & (PSZ_GPU_TEX_LUT_SIZE - 1u);
            if (g_gpu.tex_lut[idx_l] < 0) {
                g_gpu.tex_lut[idx_l] = (int16_t)si;
                break;
            }
        }
    }
}

static int psz_gpu_get_or_upload_ds_tex(const uint8_t *ram, uint32_t texparam, uint32_t pltt_base,
                                        uint8_t *has_holes_out, uint8_t *has_semi_out) {
    uint32_t fmt = (texparam >> 26) & 7u;
    if (fmt == 0 || !g_gpu.ops) {
        *has_holes_out = 0; *has_semi_out = 0;
        return -1;
    }
    if (g_gpu.last_tex_slot >= 0 && g_gpu.last_texparam == texparam && g_gpu.last_pltt_base == pltt_base) {
        PszGpuTexEntry *e = &g_gpu.tex_cache[g_gpu.last_tex_slot];
        if (e->used && e->last_frame == g_gpu.tex_frame_id) {
            *has_holes_out = e->has_alpha_holes;
            *has_semi_out  = e->has_semi_alpha;
            return g_gpu.last_tex_slot;
        }
    }

    uint32_t lut_i = psz_gpu_tex_lut_hash(texparam, pltt_base);
    int matched_slot = -1;
    for (uint32_t probe = 0; probe < PSZ_GPU_TEX_LUT_SIZE; probe++) {
        uint32_t idx_l = (lut_i + probe) & (PSZ_GPU_TEX_LUT_SIZE - 1u);
        int16_t si = g_gpu.tex_lut[idx_l];
        if (si < 0) break;
        PszGpuTexEntry *e = &g_gpu.tex_cache[si];
        if (e->used && e->texparam == texparam && e->pltt_base == pltt_base) {
            if (e->last_frame == g_gpu.tex_frame_id) {
                g_gpu.last_texparam  = texparam;
                g_gpu.last_pltt_base = pltt_base;
                g_gpu.last_tex_slot  = si;
                *has_holes_out = e->has_alpha_holes;
                *has_semi_out  = e->has_semi_alpha;
                return si;
            }
            matched_slot = si;
            break;
        }
    }

    GxTexCtx ctx;
    gx_prepare_tex_ctx(&ctx, ram, texparam, pltt_base);
    uint32_t hash = psz_gpu_hash_ds_tex(ram, &ctx);

    if (matched_slot >= 0) {
        PszGpuTexEntry *e = &g_gpu.tex_cache[matched_slot];
        if (e->hash == hash) {
            e->last_frame = g_gpu.tex_frame_id;
            g_gpu.last_texparam  = texparam;
            g_gpu.last_pltt_base = pltt_base;
            g_gpu.last_tex_slot  = matched_slot;
            *has_holes_out = e->has_alpha_holes;
            *has_semi_out  = e->has_semi_alpha;
            return matched_slot;
        }
    }

    static uint32_t s_tex_rgba[1024u * 1024u];
    uint32_t npix = (uint32_t)(ctx.tw * ctx.th);
    if (npix == 0u || npix > 1024u * 1024u) {
        *has_holes_out = 0; *has_semi_out = 0;
        return -1;
    }

    int slot = matched_slot;
    if (slot < 0) {
        if (g_gpu.tex_used_cnt < PSZ_GPU_MAX_TEX_SLOTS) {
            slot = g_gpu.tex_used_cnt++;
            for (uint32_t probe = 0; probe < PSZ_GPU_TEX_LUT_SIZE; probe++) {
                uint32_t idx_l = (lut_i + probe) & (PSZ_GPU_TEX_LUT_SIZE - 1u);
                if (g_gpu.tex_lut[idx_l] < 0) {
                    g_gpu.tex_lut[idx_l] = (int16_t)slot;
                    break;
                }
            }
        } else {
            /* LRU eviction: pick oldest slot not referenced by current build OR live front frame.
             * Avoids whole-cache clear_textures() wipes that would leave front batches bound to white! */
            int victim = -1;
            uint32_t oldest_age = 0u;
            uint32_t cur_f = g_gpu.tex_frame_id;
            for (int si = 0; si < PSZ_GPU_MAX_TEX_SLOTS; si++) {
                uint32_t age = cur_f - g_gpu.tex_cache[si].last_frame;
                if (age >= 2u && (victim < 0 || age > oldest_age)) {
                    victim = si;
                    oldest_age = age;
                }
            }
            if (victim < 0) {
                for (int si = 0; si < PSZ_GPU_MAX_TEX_SLOTS; si++) {
                    uint32_t age = cur_f - g_gpu.tex_cache[si].last_frame;
                    if (age >= 1u && (victim < 0 || age > oldest_age)) {
                        victim = si;
                        oldest_age = age;
                    }
                }
            }
            if (victim < 0) {
                *has_holes_out = 0; *has_semi_out = 0;
                return -1;
            }
            slot = victim;
            g_gpu.tex_cache[slot].used = 0;
            g_gpu.dbg_tex_evicts++;
            psz_gpu_rebuild_tex_lut();
            for (uint32_t probe = 0; probe < PSZ_GPU_TEX_LUT_SIZE; probe++) {
                uint32_t idx_l = (lut_i + probe) & (PSZ_GPU_TEX_LUT_SIZE - 1u);
                if (g_gpu.tex_lut[idx_l] < 0) {
                    g_gpu.tex_lut[idx_l] = (int16_t)slot;
                    break;
                }
            }
        }
    }

    uint8_t has_holes = 0, has_semi = 0;
    uint64_t alpha_cell_mask = 0ULL;
    int tw = ctx.tw, th = ctx.th;
    uint32_t cx_sh = 0, cy_sh = 0;
    while ((8 << cx_sh) < tw) cx_sh++;
    while ((8 << cy_sh) < th) cy_sh++;

    for (int ty = 0; ty < th; ty++) {
        uint32_t *row = s_tex_rgba + ty * tw;
        uint32_t cy_bit_row = (uint32_t)(ty >> cy_sh) * 8u;
        for (int tx = 0; tx < tw; tx++) {
            uint32_t idx = (uint32_t)(ty * tw + tx);
            uint32_t argb = 0xffffffffu;
            switch (ctx.fmt) {
            case 1: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + idx);
                uint32_t a3 = (b >> 5) & 7u;
                uint8_t a = (uint8_t)((a3 << 5) | (a3 << 2) | (a3 >> 1));
                argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + (b & 31u) * 2u), a);
                break;
            }
            case 2: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + (idx >> 2));
                uint32_t ci = (b >> ((idx & 3u) * 2u)) & 3u;
                argb = (ci == 0 && ctx.col0_trans) ? 0u : gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + ci * 2u), 255);
                break;
            }
            case 3: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + (idx >> 1));
                uint32_t ci = (idx & 1u) ? (b >> 4) : (b & 15u);
                argb = (ci == 0 && ctx.col0_trans) ? 0u : gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + ci * 2u), 255);
                break;
            }
            case 4: {
                uint8_t ci = gx_ctx_tex_u8(&ctx, ctx.vram_off + idx);
                argb = (ci == 0 && ctx.col0_trans) ? 0u : gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + (uint32_t)ci * 2u), 255);
                break;
            }
            case 5: {
                int bx = tx >> 2, by = ty >> 2, lx = tx & 3, ly = ty & 3;
                uint32_t blk_idx = (uint32_t)(by * (tw >> 2) + bx);
                uint32_t tex_addr = ctx.vram_off + blk_idx * 4u;
                uint32_t texel_bits = gx_ctx_tex_u32(&ctx, tex_addr);
                uint32_t code = (texel_bits >> ((ly * 4 + lx) * 2)) & 3u;
                uint32_t pal_idx_addr = 0x20000u + ((tex_addr & 0x1ffffu) >> 1);
                if (tex_addr >= 0x40000u) pal_idx_addr += 0x10000u;
                uint16_t pinfo = gx_ctx_tex_u16(&ctx, pal_idx_addr);
                uint32_t pmode = (pinfo >> 14) & 3u;
                uint32_t poffs = ctx.pbase + (uint32_t)(pinfo & 0x3fffu) * 4u;
                if (code == 0) argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + 0), 255);
                else if (code == 1) argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + 2), 255);
                else if (pmode == 0) argb = (code == 2) ? gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + 4), 255) : 0u;
                else if (pmode == 1) {
                    if (code == 2) {
                        uint16_t c0 = gx_ctx_pltt_u16(&ctx, poffs + 0);
                        uint16_t c1 = gx_ctx_pltt_u16(&ctx, poffs + 2);
                        uint32_t r5 = ((c0 & 31u) + (c1 & 31u)) >> 1;
                        uint32_t g5 = (((c0 >> 5) & 31u) + ((c1 >> 5) & 31u)) >> 1;
                        uint32_t b5 = (((c0 >> 10) & 31u) + ((c1 >> 10) & 31u)) >> 1;
                        argb = 0xff000000u | (((r5 << 3) | (r5 >> 2)) << 16) | (((g5 << 3) | (g5 >> 2)) << 8) | ((b5 << 3) | (b5 >> 2));
                    } else argb = 0u;
                } else if (pmode == 2) {
                    argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, poffs + code * 2u), 255);
                } else {
                    uint16_t c0 = gx_ctx_pltt_u16(&ctx, poffs + 0);
                    uint16_t c1 = gx_ctx_pltt_u16(&ctx, poffs + 2);
                    uint32_t w0 = (code == 2) ? 5u : 3u, w1 = (code == 2) ? 3u : 5u;
                    uint32_t r5 = ((c0 & 31u) * w0 + (c1 & 31u) * w1) >> 3;
                    uint32_t g5 = (((c0 >> 5) & 31u) * w0 + ((c1 >> 5) & 31u) * w1) >> 3;
                    uint32_t b5 = (((c0 >> 10) & 31u) * w0 + ((c1 >> 10) & 31u) * w1) >> 3;
                    argb = 0xff000000u | (((r5 << 3) | (r5 >> 2)) << 16) | (((g5 << 3) | (g5 >> 2)) << 8) | ((b5 << 3) | (b5 >> 2));
                }
                break;
            }
            case 6: {
                uint8_t b = gx_ctx_tex_u8(&ctx, ctx.vram_off + idx);
                uint32_t a5 = (b >> 3) & 31u;
                uint8_t a = (uint8_t)((a5 << 3) | (a5 >> 2));
                argb = gx_bgr555_to_argb(gx_ctx_pltt_u16(&ctx, ctx.pbase + (b & 7u) * 2u), a);
                break;
            }
            case 7: {
                uint16_t c = gx_ctx_tex_u16(&ctx, ctx.vram_off + idx * 2u);
                argb = (c & 0x8000u) ? gx_bgr555_to_argb(c, 255) : 0u;
                break;
            }
            }
            uint32_t a = argb >> 24;
            if (a < 250u) {
                if (a == 0u) has_holes = 1;
                else {
                    has_semi = 1;
                    alpha_cell_mask |= (1ULL << (cy_bit_row + (uint32_t)(tx >> cx_sh)));
                }
            }
            row[tx] = psz_gpu_argb_to_rgba(argb);
        }
    }

    int addr_u = !ctx.rep_s ? PSZ_GPU_ADDR_CLAMP : (ctx.flip_s ? PSZ_GPU_ADDR_MIRROR : PSZ_GPU_ADDR_REPEAT);
    int addr_v = !ctx.rep_t ? PSZ_GPU_ADDR_CLAMP : (ctx.flip_t ? PSZ_GPU_ADDR_MIRROR : PSZ_GPU_ADDR_REPEAT);
    g_gpu.ops->upload_texture(slot, tw, th, s_tex_rgba, addr_u, addr_v);

    PszGpuTexEntry *e = &g_gpu.tex_cache[slot];
    e->used            = 1;
    e->texparam        = texparam;
    e->pltt_base       = pltt_base;
    e->hash            = hash;
    e->last_frame      = g_gpu.tex_frame_id;
    e->tw              = tw;
    e->th              = th;
    e->inv_tw          = 1.0f / (float)tw;
    e->inv_th          = 1.0f / (float)th;
    e->has_alpha_holes = has_holes;
    e->has_semi_alpha  = has_semi;
    e->rep_s           = (uint8_t)ctx.rep_s;
    e->rep_t           = (uint8_t)ctx.rep_t;
    e->alpha_cell_mask = alpha_cell_mask;

    g_gpu.last_texparam  = texparam;
    g_gpu.last_pltt_base = pltt_base;
    g_gpu.last_tex_slot  = slot;
    g_gpu.dbg_tex_uploads++;
    *has_holes_out = has_holes;
    *has_semi_out  = has_semi;
    return slot;
}

static inline int psz_gpu_tri_uv_touches_semi(const PszGpuTexEntry *e,
                                              float u0, float v0, float u1, float v1, float u2, float v2) {
    if (e->alpha_cell_mask == 0ULL) return 0;
    if (e->alpha_cell_mask == ~0ULL) return 1;
    float umin = u0, umax = u0, vmin = v0, vmax = v0;
    if (u1 < umin) umin = u1; else if (u1 > umax) umax = u1;
    if (u2 < umin) umin = u2; else if (u2 > umax) umax = u2;
    if (v1 < vmin) vmin = v1; else if (v1 > vmax) vmax = v1;
    if (v2 < vmin) vmin = v2; else if (v2 > vmax) vmax = v2;

    int cx0 = 0, cx1 = 7, cy0 = 0, cy1 = 7;
    if (!e->rep_s) {
        if (umin < 0.0f) umin = 0.0f; else if (umin > 0.9999f) umin = 0.9999f;
        if (umax < 0.0f) umax = 0.0f; else if (umax > 0.9999f) umax = 0.9999f;
        cx0 = (int)(umin * 8.0f); cx1 = (int)(umax * 8.0f);
    } else if (umax - umin < 1.0f) {
        float fu = floorf(umin);
        if (fu == floorf(umax)) {
            cx0 = (int)((umin - fu) * 8.0f); cx1 = (int)((umax - fu) * 8.0f);
        }
    }
    if (!e->rep_t) {
        if (vmin < 0.0f) vmin = 0.0f; else if (vmin > 0.9999f) vmin = 0.9999f;
        if (vmax < 0.0f) vmax = 0.0f; else if (vmax > 0.9999f) vmax = 0.9999f;
        cy0 = (int)(vmin * 8.0f); cy1 = (int)(vmax * 8.0f);
    } else if (vmax - vmin < 1.0f) {
        float fv = floorf(vmin);
        if (fv == floorf(vmax)) {
            cy0 = (int)((vmin - fv) * 8.0f); cy1 = (int)((vmax - fv) * 8.0f);
        }
    }
    if (cx0 < 0) cx0 = 0; if (cx1 > 7) cx1 = 7;
    if (cy0 < 0) cy0 = 0; if (cy1 > 7) cy1 = 7;
    uint64_t xbits = ((1ULL << (cx1 - cx0 + 1)) - 1ULL) << cx0;
    for (int cy = cy0; cy <= cy1; cy++) {
        if (e->alpha_cell_mask & (xbits << (cy * 8))) return 1;
    }
    return 0;
}

/* ---- psz_gx3d.h Hardware Backend Hooks ---- */
static void psz_gx_hw_submit_tri(const uint8_t *ram, const GxVert *v0, const GxVert *v1, const GxVert *v2,
                                 uint32_t poly_attr, uint32_t texparam, uint32_t pltt_base,
                                 int vp_x0, int vp_y0, int vp_x1, int vp_y1, float scene_shift_x) {
    if (!g_gpu.ops) return;
    if (g_gpu.build_v_cnt + 3u > PSZ_GPU_MAX_3D_VERTS) return;

    /* Skip Nintendo DS invisible shadow-mask stencil volumes (poly_mode==3, poly_id==0) */
    uint32_t poly_mode = (poly_attr >> 4) & 3u;
    uint32_t poly_id   = (poly_attr >> 24) & 63u;
    if (poly_mode == 3u && poly_id == 0u) return;

    uint32_t poly_alpha5 = (poly_attr >> 16) & 31u;
    uint32_t poly_alpha  = (poly_alpha5 == 0) ? 255u : ((poly_alpha5 << 3) | (poly_alpha5 >> 2));
    uint8_t has_holes = 0, has_semi = 0;
    int tex_slot = psz_gpu_get_or_upload_ds_tex(ram, texparam, pltt_base, &has_holes, &has_semi);

    float inv_tw = 1.0f, inv_th = 1.0f;
    if (tex_slot >= 0) {
        inv_tw = g_gpu.tex_cache[tex_slot].inv_tw;
        inv_th = g_gpu.tex_cache[tex_slot].inv_th;
    }

    float tu0 = (tex_slot >= 0) ? (v0->u * inv_tw) : 0.5f;
    float tv0 = (tex_slot >= 0) ? (v0->v * inv_th) : 0.5f;
    float tu1 = (tex_slot >= 0) ? (v1->u * inv_tw) : 0.5f;
    float tv1 = (tex_slot >= 0) ? (v1->v * inv_th) : 0.5f;
    float tu2 = (tex_slot >= 0) ? (v2->u * inv_tw) : 0.5f;
    float tv2 = (tex_slot >= 0) ? (v2->v * inv_th) : 0.5f;

    /* Desktop GPUs support true fragment shader discard in Pass 0, so alpha-cutout textures
     * (has_holes without semi-alpha) stay in Pass 0 with full hardware depth writes!
     * Only genuinely semi-transparent polygons go to back-to-front sorted Pass 1. */
    uint8_t is_trans = (poly_alpha < 250u) ? 1u : 0u;
    if (!is_trans && has_semi && tex_slot >= 0) {
        if (psz_gpu_tri_uv_touches_semi(&g_gpu.tex_cache[tex_slot], tu0, tv0, tu1, tv1, tu2, tv2)) {
            is_trans = 1u;
        }
    }
    uint8_t depth_write = (!is_trans || (((poly_attr >> 11) & 1u) != 0u)) ? 1u : 0u;
    int need_decal_bias = (((poly_attr >> 14) & 1u) != 0u) || (is_trans && (((poly_attr >> 11) & 1u) != 0u));

    int bw_i = (g_gx.base_w > 0) ? g_gx.base_w : GX_W;
    if (!g_gpu.vp_cache_valid || g_gpu.vp_c_x0 != vp_x0 || g_gpu.vp_c_y0 != vp_y0 ||
        g_gpu.vp_c_x1 != vp_x1 || g_gpu.vp_c_y1 != vp_y1 || g_gpu.vp_c_bw != bw_i ||
        g_gpu.vp_c_shift != scene_shift_x) {
        float bw = (float)bw_i;
        float inv_bw = 1.0f / bw;
        float x_off = (bw - 256.0f) * 0.5f;
        float vw = (float)(vp_x1 - vp_x0 + 1);
        float vh = (float)(vp_y1 - vp_y0 + 1);
        g_gpu.vp_ax = vw * inv_bw;
        g_gpu.vp_bx = (2.0f * (x_off + (float)vp_x0 + 0.5f * vw) * inv_bw - 1.0f) + 2.0f * scene_shift_x;
        g_gpu.vp_ay = vh * (1.0f / 192.0f);
        g_gpu.vp_by = 2.0f * ((float)vp_y0 + 0.5f * vh) * (1.0f / 192.0f) - 1.0f;
        g_gpu.vp_c_x0 = vp_x0; g_gpu.vp_c_y0 = vp_y0;
        g_gpu.vp_c_x1 = vp_x1; g_gpu.vp_c_y1 = vp_y1;
        g_gpu.vp_c_bw = bw_i;  g_gpu.vp_c_shift = scene_shift_x;
        g_gpu.vp_cache_valid = 1;
    }
    float ax = g_gpu.vp_ax, bx = g_gpu.vp_bx, ay = g_gpu.vp_ay, by = g_gpu.vp_by;

    const GxVert *vs[3] = { v0, v1, v2 };
    const float us[3] = { tu0, tu1, tu2 };
    const float vts[3] = { tv0, tv1, tv2 };
    PszGpuVert tv[3];
    for (int k = 0; k < 3; k++) {
        const GxVert *sv = vs[k];
        float oz = need_decal_bias ? (sv->z - 0.0006f * sv->w) : sv->z;
        float zlim = sv->w * 0.9999f;
        if (oz < -zlim) oz = -zlim;
        else if (oz > zlim) oz = zlim;
        tv[k].x = ax * sv->x + bx * sv->w;
        tv[k].y = ay * sv->y + by * sv->w;
        tv[k].z = oz;
        tv[k].w = sv->w;
        tv[k].u = us[k];
        tv[k].v = vts[k];
        tv[k].col = psz_gpu_pack_rgba_f(sv->r, sv->g, sv->b, poly_alpha);
    }

    if (is_trans) {
        if (g_gpu.build_t_cnt < PSZ_GPU_MAX_TRANS_TRIS) {
            PszGpuTransTri *tt = &g_gpu.trans_build[g_gpu.build_t_cnt++];
            tt->v[0] = tv[0]; tt->v[1] = tv[1]; tt->v[2] = tv[2];
            tt->tex_slot    = (int16_t)tex_slot;
            tt->depth_write = depth_write;
            tt->pad         = 0;
            tt->depth_key   = tv[0].w + tv[1].w + tv[2].w;
        }
        return;
    }

    uint32_t vbase = g_gpu.build_v_cnt;
    PszGpuVert *out = g_gpu.tri_verts_build + vbase;
    out[0] = tv[0]; out[1] = tv[1]; out[2] = tv[2];
    g_gpu.build_v_cnt += 3u;

    if (g_gpu.build_b_cnt > 0) {
        PszGpuBatch *prev = &g_gpu.batches_build[g_gpu.build_b_cnt - 1];
        if (prev->tex_slot == (int16_t)tex_slot && prev->pass_mode == 0u &&
            prev->depth_write == 1u && prev->first_vert + prev->vert_count == vbase) {
            prev->vert_count += 3u;
            return;
        }
    }
    if (g_gpu.build_b_cnt < PSZ_GPU_MAX_3D_BATCHES) {
        PszGpuBatch *b = &g_gpu.batches_build[g_gpu.build_b_cnt++];
        b->tex_slot    = (int16_t)tex_slot;
        b->pass_mode   = 0u;
        b->depth_write = 1u;
        b->first_vert  = vbase;
        b->vert_count  = 3u;
    }
}

static void psz_gx_hw_swap_buffers(uint32_t clear_argb) {
    if (!g_gpu.ops) return;
    uint32_t fv = g_gpu.build_v_cnt;
    uint32_t fb = g_gpu.build_b_cnt;
    if (fv > 0) {
        memcpy(g_gpu.tri_verts_front, g_gpu.tri_verts_build, fv * sizeof(PszGpuVert));
    }
    if (fb > 0) {
        memcpy(g_gpu.batches_front, g_gpu.batches_build, fb * sizeof(PszGpuBatch));
    }

    /* Sort Pass 1 translucent triangles back-to-front via Shellsort */
    uint32_t tc = g_gpu.build_t_cnt;
    if (tc > 0) {
        static uint16_t s_ord[PSZ_GPU_MAX_TRANS_TRIS];
        for (uint32_t i = 0; i < tc; i++) s_ord[i] = (uint16_t)i;
        for (uint32_t gap = tc >> 1; gap > 0; gap >>= 1) {
            for (uint32_t i = gap; i < tc; i++) {
                uint16_t idx = s_ord[i];
                float key = g_gpu.trans_build[idx].depth_key;
                uint32_t j = i;
                while (j >= gap && g_gpu.trans_build[s_ord[j - gap]].depth_key < key) {
                    s_ord[j] = s_ord[j - gap];
                    j -= gap;
                }
                s_ord[j] = idx;
            }
        }
        for (uint32_t i = 0; i < tc; i++) {
            if (fv + 3u > PSZ_GPU_MAX_3D_VERTS) break;
            const PszGpuTransTri *tt = &g_gpu.trans_build[s_ord[i]];
            uint32_t vbase = fv;
            g_gpu.tri_verts_front[fv + 0] = tt->v[0];
            g_gpu.tri_verts_front[fv + 1] = tt->v[1];
            g_gpu.tri_verts_front[fv + 2] = tt->v[2];
            fv += 3u;
            if (fb > 0) {
                PszGpuBatch *prev = &g_gpu.batches_front[fb - 1];
                if (prev->pass_mode == 1u && prev->tex_slot == tt->tex_slot &&
                    prev->depth_write == tt->depth_write && prev->first_vert + prev->vert_count == vbase) {
                    prev->vert_count += 3u;
                    continue;
                }
            }
            if (fb < PSZ_GPU_MAX_3D_BATCHES) {
                PszGpuBatch *b = &g_gpu.batches_front[fb++];
                b->tex_slot    = tt->tex_slot;
                b->pass_mode   = 1u;
                b->depth_write = tt->depth_write;
                b->first_vert  = vbase;
                b->vert_count  = 3u;
            }
        }
    }

    g_gpu.front_v_cnt      = fv;
    g_gpu.front_b_cnt      = fb;
    g_gpu.front_clear_argb = clear_argb;
    g_gpu.front_dirty      = 1;
    g_gpu.build_v_cnt      = 0;
    g_gpu.build_b_cnt      = 0;
    g_gpu.build_t_cnt      = 0;
    g_gpu.tex_frame_id++;
    g_gpu.last_tex_slot    = -2;
}

/* Execute GPU 3D pass into g_gx.fb_front when a fresh swap or resolution change occurred. */
static void psz_gpu_present_if_dirty(void) {
    if (!g_gx.hw_enabled || !g_gpu.ops || !g_gx.has_front) return;
    int w = g_gx.w > 0 ? g_gx.w : GX_W;
    int h = g_gx.h > 0 ? g_gx.h : GX_H;
    if (!g_gpu.front_dirty && g_gpu.last_render_w == w && g_gpu.last_render_h == h) {
        return;
    }
    if (g_gpu.ops->render_frame(w, h, g_gpu.front_clear_argb,
                                g_gpu.tri_verts_front, g_gpu.front_v_cnt,
                                g_gpu.batches_front, g_gpu.front_b_cnt,
                                g_gx.fb_front)) {
        g_gx.fb_premul = 1;
        g_gpu.front_dirty = 0;
        g_gpu.render_fail_cnt = 0;
        g_gpu.last_render_w = w;
        g_gpu.last_render_h = h;
    } else {
        g_gpu.render_fail_cnt++;
        if (g_gpu.render_fail_cnt >= 3) {
#ifndef __wasm__
            fprintf(stderr, "[gpu] %s render_frame failed %d times; falling back to Software CPU 3D!\n",
                    g_gpu.ops->name, g_gpu.render_fail_cnt);
#endif
            psz_gpu_shutdown();
        }
    }
}

#endif /* PSZ_GPU_3D_H */
