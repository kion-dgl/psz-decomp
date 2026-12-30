/* Native Android (arm64-v8a) JNI host for Phantasy Star Zero (BYO ROM).
 *
 * Executes the 13,600-function decompiled C/C++ game natively as arm64 machine
 * code via wasm2c + Android NDK clang, rendering both Nintendo DS screens
 * (256x192 Top + 256x192 Bottom) directly into Android ARGB_8888 Bitmaps.
 */
#include <jni.h>
#include <android/bitmap.h>
#include <android/log.h>
#include <ctype.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "wasm-rt.h"
#include "psz_game.h"
#define GX_MAX_SCALE 4
#define PSZ_GX_RUNTIME_HW
#include "psz_gx3d.h"
#include "psz_gpu_3d.h"
#include "psz_audio.h"
#include "psz_frontend_state.h"
#include "psz_field_map.h"
#include "psz_shop_state.h"
#include "psz_submenu_state.h"
#include "psz_rom_icons.h"

#define LOG_TAG "PSZ"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,  LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

#define DS_W 256
#define DS_H 192
#define DS_IO_BASE       0x04000000u
#define DS_PAL_BASE      0x05000000u
#define DS_VRAM_BASE     0x06000000u
#define DS_OAM_BASE      0x07000000u
#define DS_HEADER_BASE   0x027ffe00u
#define DS_KEYXY_ADDR    0x027fffa8u
#define DS_KEYINPUT_ADDR 0x04000130u

struct w2c_env {
    w2c_psz__game *game;
    uint8_t *rom_buf;
    size_t rom_size;
    uint32_t fnt_off, fnt_sz;
    uint32_t fat_off, fat_sz;
    uint32_t rom_seek_pos;
    char save_path[1024];
    uint32_t fb_eng0_hd[GX_MAX_W * GX_MAX_H];
    uint32_t fb_eng0_hd_v0[GX_MAX_W * GX_MAX_H];
    uint32_t fb_eng1[DS_W * DS_H];
    uint32_t fb_eng1_v0[DS_W * DS_H];
    uint32_t fb_eng1_alpha[DS_W * DS_H];
    uint32_t fb_eng1_alpha_v0[DS_W * DS_H];
    uint32_t tmp_behind[DS_W * DS_H];
    uint32_t tmp_front[DS_W * DS_H];
    PszFrontendUiState cur_fe;
    PszFieldMapState   cur_fmap;
    PszShopUiState     cur_shop;
    PszSubmenuUiState  cur_sub;
    uint32_t class_art_argb[DS_W * 110];
    int      class_art_valid;
    uint32_t *menu_icons_argb;
    int       menu_icons_w, menu_icons_h;
    uint32_t *act_icons_argb[2];
    int       act_icons_w[2], act_icons_h[2];
    uint32_t *race_art_argb[3];
    int       race_art_ready;
    uint32_t arm9_ptr;
    int single_mode;
    int single_swapped;
    int res_scale;  /* 1..4 internal 3D resolution scale (default 2 = HD) */
    int base_w;     /* Active 1x Eng0 width (256=4:3, 308=16:10, 342=16:9, 448=21:9, or Fit-to-Device) */
    int swap_lcd;   /* 1 = Main 3D on Top, 0 = Main 3D on Bottom */
    int has_v0;
    int fps_mode; /* 60 = 3D midpoint interpolation, 30 = authentic DS */
    int gpu_backend; /* PSZ_GPU_AUTO / GLES3 / VULKAN / SOFTWARE */
    uint64_t frame_count;
    uint64_t t0_ns;
    int vblank_pumped_this_frame;
    uint16_t cur_keyinput;
    uint16_t cur_keyxy;
    uint16_t touch_x, touch_y, touch_down;
};

static struct w2c_env g_env;
static w2c_psz__game *g_game = NULL;
static int g_booted = 0;
static pthread_mutex_t g_aud_mtx = PTHREAD_MUTEX_INITIALIZER;

/* Cached JNI handles for com.dashgl.psz.PszNetClient */
static JNIEnv   *g_step_jenv     = NULL;
static jclass    g_net_cls       = NULL;
static jmethodID g_mid_net_host  = NULL;
static jmethodID g_mid_net_scan  = NULL;
static jmethodID g_mid_net_join  = NULL;
static jmethodID g_mid_net_disc  = NULL;
static jmethodID g_mid_net_entry = NULL;
static jmethodID g_mid_net_send  = NULL;
static jmethodID g_mid_net_poll  = NULL;

static void net_jni_bind(JNIEnv *jenv) {
    if (g_net_cls || !jenv) return;
    jclass local = (*jenv)->FindClass(jenv, "com/dashgl/psz/PszNetClient");
    if (!local) { (*jenv)->ExceptionClear(jenv); return; }
    g_net_cls = (jclass)(*jenv)->NewGlobalRef(jenv, local);
    (*jenv)->DeleteLocalRef(jenv, local);
    if (!g_net_cls) return;
    g_mid_net_host  = (*jenv)->GetStaticMethodID(jenv, g_net_cls, "host", "([B)I");
    g_mid_net_scan  = (*jenv)->GetStaticMethodID(jenv, g_net_cls, "scan", "()I");
    g_mid_net_join  = (*jenv)->GetStaticMethodID(jenv, g_net_cls, "join", "(I)I");
    g_mid_net_disc  = (*jenv)->GetStaticMethodID(jenv, g_net_cls, "disconnect", "()V");
    g_mid_net_entry = (*jenv)->GetStaticMethodID(jenv, g_net_cls, "setEntry", "(I)V");
    g_mid_net_send  = (*jenv)->GetStaticMethodID(jenv, g_net_cls, "sendBinary", "([B)I");
    g_mid_net_poll  = (*jenv)->GetStaticMethodID(jenv, g_net_cls, "pollEvent", "()[B");
    if ((*jenv)->ExceptionCheck(jenv)) {
        (*jenv)->ExceptionClear(jenv);
        g_mid_net_host = NULL;
        LOGE("[net/and] JNI bind failed for PszNetClient");
    } else {
        LOGI("[net/and] JNI bound to com.dashgl.psz.PszNetClient");
    }
}

void psz_log_call_indirect_fail(unsigned int idx, unsigned int table_size) {
    LOGE("[CALL_INDIRECT FAIL] idx=%u table_size=%u", idx, table_size);
}

void psz_trap_handler(wasm_rt_trap_t code) {
    LOGE("WASM_RT TRAP: %s (code=%d)", wasm_rt_strerror(code), (int)code);
    abort();
}

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static uint64_t ds_ticks(struct w2c_env *env) {
    uint64_t elapsed = now_ns() - env->t0_ns;
    return (elapsed * 523656ULL) / 1000000000ULL;
}

static inline uint8_t *mem_ptr(struct w2c_env *env, uint32_t addr) {
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    if (addr >= m->size) return NULL;
    return m->data + addr;
}

static inline uint16_t rd16(const uint8_t *m, uint32_t addr) {
    return (uint16_t)m[addr] | ((uint16_t)m[addr + 1] << 8);
}

static inline uint32_t rd32(const uint8_t *m, uint32_t addr) {
    return (uint32_t)m[addr] | ((uint32_t)m[addr + 1] << 8) |
           ((uint32_t)m[addr + 2] << 16) | ((uint32_t)m[addr + 3] << 24);
}

static uint8_t *blz_decompress(const uint8_t *src_buf, size_t src_len, size_t *out_len) {
    if (src_len < 8) {
        uint8_t *copy = (uint8_t *)malloc(src_len);
        if (copy) memcpy(copy, src_buf, src_len);
        *out_len = src_len;
        return copy;
    }
    uint32_t extra_sz = rd32(src_buf, (uint32_t)(src_len - 4));
    uint32_t info = rd32(src_buf, (uint32_t)(src_len - 8));
    uint32_t top_len = info & 0xffffffu;
    uint32_t hdr_len = (info >> 24) & 0xffu;
    if (hdr_len < 8 || top_len > src_len || top_len < hdr_len) {
        uint8_t *copy = (uint8_t *)malloc(src_len);
        if (copy) memcpy(copy, src_buf, src_len);
        *out_len = src_len;
        return copy;
    }
    size_t total = src_len + extra_sz;
    uint8_t *out = (uint8_t *)calloc(1, total);
    if (!out) return NULL;
    size_t base_len = src_len - top_len;
    memcpy(out, src_buf, base_len);
    size_t src = src_len - hdr_len;
    size_t dst = total;
    while (dst > base_len && src > base_len) {
        uint8_t flags = src_buf[--src];
        for (int bit = 0; bit < 8; bit++) {
            if (dst <= base_len || src <= base_len) break;
            if (flags & (0x80u >> bit)) {
                if (src < 2) break;
                src -= 2;
                uint16_t v = (uint16_t)src_buf[src] | ((uint16_t)src_buf[src + 1] << 8);
                uint32_t len = ((v >> 12) & 0xfu) + 3u;
                uint32_t disp = (v & 0xfffu) + 3u;
                for (uint32_t k = 0; k < len && dst > base_len; k++) {
                    dst--;
                    out[dst] = (dst + disp < total) ? out[dst + disp] : 0;
                }
            } else {
                out[--dst] = src_buf[--src];
            }
        }
    }
    *out_len = total;
    return out;
}

static int nds_ci_eq(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
    }
    return 1;
}

static int nds_fnt_find_file_id(const struct w2c_env *env, const char *rel) {
    if (!env->rom_buf || env->fnt_sz < 8) return -1;
    while (*rel == '/') rel++;
    uint16_t dir_id = 0xf000u;
    const uint8_t *fnt = env->rom_buf + env->fnt_off;
    for (;;) {
        const char *slash = strchr(rel, '/');
        size_t comp_len = slash ? (size_t)(slash - rel) : strlen(rel);
        if (comp_len == 0) return -1;
        uint32_t dir_idx = (uint32_t)(dir_id & 0x0fffu);
        if ((dir_idx + 1u) * 8u > env->fnt_sz) return -1;
        uint32_t sub_off = rd32(fnt, dir_idx * 8u);
        uint16_t cur_fid = rd16(fnt, dir_idx * 8u + 4u);
        if (sub_off >= env->fnt_sz) return -1;
        uint32_t p = sub_off;
        int found = 0;
        while (p < env->fnt_sz) {
            uint8_t tag = fnt[p++];
            if (tag == 0) break;
            int is_dir = (tag & 0x80u) != 0;
            size_t nlen = (size_t)(tag & 0x7fu);
            if (p + nlen + (is_dir ? 2u : 0u) > env->fnt_sz) return -1;
            const char *name = (const char *)(fnt + p);
            p += (uint32_t)nlen;
            if (is_dir) {
                uint16_t child_dir = rd16(fnt, p);
                p += 2;
                if (slash && nlen == comp_len && nds_ci_eq(name, rel, comp_len)) {
                    dir_id = child_dir;
                    rel = slash + 1;
                    while (*rel == '/') rel++;
                    found = 1;
                    break;
                }
            } else {
                if (!slash && nlen == comp_len && nds_ci_eq(name, rel, comp_len)) {
                    return (int)cur_fid;
                }
                cur_fid++;
            }
        }
        if (!found) return -1;
    }
}

static inline uint32_t rgb555_to_argb8888(uint16_t c) {
    uint32_t r = ((c >> 0) & 31) * 255 / 31;
    uint32_t g = ((c >> 5) & 31) * 255 / 31;
    uint32_t b = ((c >> 10) & 31) * 255 / 31;
    return 0xff000000u | (r << 16) | (g << 8) | b;
}

static inline uint32_t argb_to_rgba(uint32_t p) {
    return (p & 0xff00ff00u) | ((p & 0xffu) << 16) | ((p >> 16) & 0xffu);
}

static uint32_t find_bg_ext_pltt_base(const uint8_t *mem, int eng, int bg) {
    uint8_t vE = mem[DS_IO_BASE + 0x244];
    uint8_t vF = mem[DS_IO_BASE + 0x245];
    uint8_t vG = mem[DS_IO_BASE + 0x246];
    uint8_t vH = mem[DS_IO_BASE + 0x248];
    if (eng == 0) {
        if ((vE & 0x87) == 0x84) return 0x06880000u + (uint32_t)bg * 0x2000u;
        if ((vF & 0x87) == 0x84) {
            int ofs = (vF >> 3) & 1;
            if ((ofs == 0 && bg < 2) || (ofs == 1 && bg >= 2))
                return 0x06890000u + (uint32_t)(bg & 1) * 0x2000u;
        }
        if ((vG & 0x87) == 0x84) {
            int ofs = (vG >> 3) & 1;
            if ((ofs == 0 && bg < 2) || (ofs == 1 && bg >= 2))
                return 0x06894000u + (uint32_t)(bg & 1) * 0x2000u;
        }
    } else {
        if ((vH & 0x87) == 0x82) return 0x06898000u + (uint32_t)bg * 0x2000u;
    }
    return 0;
}

static uint32_t find_obj_ext_pltt_base(const uint8_t *mem, int eng) {
    uint8_t vF = mem[DS_IO_BASE + 0x245];
    uint8_t vG = mem[DS_IO_BASE + 0x246];
    uint8_t vI = mem[DS_IO_BASE + 0x249];
    if (eng == 0) {
        if ((vF & 0x87) == 0x85) return 0x06890000u;
        if ((vG & 0x87) == 0x85) return 0x06894000u;
    } else {
        if ((vI & 0x87) == 0x83) return 0x068a0000u;
    }
    return 0;
}

static void render_ds_oam_prio(const uint8_t *mem, int eng, uint32_t dispcnt, int prio, uint32_t *out) {
    static const uint8_t kObjW[3][4] = { {8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32} };
    static const uint8_t kObjH[3][4] = { {8, 16, 32, 64}, {8, 8, 16, 32},  {16, 32, 32, 64} };
    uint32_t oam_base = eng ? 0x07000400u : 0x07000000u;
    uint32_t obj_vram = eng ? 0x06600000u : 0x06400000u;
    uint32_t obj_pal  = DS_PAL_BASE + (eng ? 0x0600u : 0x0200u);
    uint32_t obj_ext_en = (dispcnt >> 31) & 1u;
    uint32_t obj_ext_base = obj_ext_en ? find_obj_ext_pltt_base(mem, eng) : 0u;
    int obj_1d = (int)((dispcnt >> 4) & 1u);
    uint32_t bnd = (dispcnt >> 20) & 3u;
    if (eng == 1 && bnd == 3u) bnd = 2u;
    uint32_t tile_step = obj_1d ? (32u << bnd) : 32u;

    for (int i = 127; i >= 0; i--) {
        uint32_t o = oam_base + (uint32_t)i * 8u;
        uint16_t a0 = rd16(mem, o + 0);
        uint16_t a1 = rd16(mem, o + 2);
        uint16_t a2 = rd16(mem, o + 4);
        if (((a2 >> 10) & 3) != prio) continue;
        int affine = (a0 >> 8) & 1;
        int dbl_or_dis = (a0 >> 9) & 1;
        if (!affine && dbl_or_dis) continue;
        int mode = (a0 >> 10) & 3;
        if (mode == 2 || mode == 3) continue;
        int shape = (a0 >> 14) & 3;
        int size  = (a1 >> 14) & 3;
        if (shape >= 3) continue;
        int w = kObjW[shape][size], h = kObjH[shape][size];
        int bw = (affine && dbl_or_dis) ? (w * 2) : w;
        int bh = (affine && dbl_or_dis) ? (h * 2) : h;
        int oy = (int)(a0 & 0xffu); if (oy >= 192) oy -= 256;
        int ox = (int)(a1 & 0x1ffu); if (ox >= 256) ox -= 512;
        int is_8bpp = (a0 >> 13) & 1;
        uint32_t tile0 = a2 & 0x3ffu;
        uint32_t pbank = (a2 >> 12) & 0xfu;
        int hflip = (!affine) && ((a1 >> 12) & 1);
        int vflip = (!affine) && ((a1 >> 13) & 1);
        int16_t pa = 256, pb = 0, pc = 0, pd = 256;
        if (affine) {
            uint32_t mat = (a1 >> 9) & 31u;
            pa = (int16_t)rd16(mem, oam_base + mat * 32u + 6u);
            pb = (int16_t)rd16(mem, oam_base + mat * 32u + 14u);
            pc = (int16_t)rd16(mem, oam_base + mat * 32u + 22u);
            pd = (int16_t)rd16(mem, oam_base + mat * 32u + 30u);
        }
        int tiles_per_row = w >> 3;
        for (int dy = 0; dy < bh; dy++) {
            int sy = oy + dy; if (sy < 0 || sy >= DS_H) continue;
            for (int dx = 0; dx < bw; dx++) {
                int sx = ox + dx; if (sx < 0 || sx >= DS_W) continue;
                int tx_p, ty_p;
                if (affine) {
                    int rx = dx - (bw >> 1), ry = dy - (bh >> 1);
                    tx_p = ((pa * rx + pb * ry) >> 8) + (w >> 1);
                    ty_p = ((pc * rx + pd * ry) >> 8) + (h >> 1);
                    if (tx_p < 0 || tx_p >= w || ty_p < 0 || ty_p >= h) continue;
                } else {
                    tx_p = hflip ? (w - 1 - dx) : dx;
                    ty_p = vflip ? (h - 1 - dy) : dy;
                }
                int tx = tx_p >> 3, ty = ty_p >> 3;
                int px = tx_p & 7,  py = ty_p & 7;
                uint32_t addr;
                if (is_8bpp) {
                    if (obj_1d) addr = obj_vram + tile0 * tile_step + (uint32_t)(ty * tiles_per_row + tx) * 64u + (uint32_t)py * 8u + (uint32_t)px;
                    else { uint32_t t = (tile0 & ~1u) + (uint32_t)ty * 32u + (uint32_t)tx * 2u; addr = obj_vram + t * 32u + (uint32_t)py * 8u + (uint32_t)px; }
                    uint32_t cidx = mem[addr]; if (cidx == 0) continue;
                    uint16_t col = obj_ext_base ? rd16(mem, obj_ext_base + (pbank * 256u + cidx) * 2u) : rd16(mem, obj_pal + cidx * 2u);
                    out[sy * DS_W + sx] = rgb555_to_argb8888(col);
                } else {
                    if (obj_1d) addr = obj_vram + tile0 * tile_step + (uint32_t)(ty * tiles_per_row + tx) * 32u + (uint32_t)py * 4u + (uint32_t)(px >> 1);
                    else { uint32_t t = tile0 + (uint32_t)ty * 32u + (uint32_t)tx; addr = obj_vram + t * 32u + (uint32_t)py * 4u + (uint32_t)(px >> 1); }
                    uint8_t b = mem[addr];
                    uint32_t cidx = (px & 1) ? (b >> 4) : (b & 0xfu);
                    if (cidx == 0) continue;
                    out[sy * DS_W + sx] = rgb555_to_argb8888(rd16(mem, obj_pal + (pbank * 16u + cidx) * 2u));
                }
            }
        }
    }
}

static inline uint32_t and_composite_3d_over_bg(uint32_t px3, uint32_t bg, int premul) {
    uint32_t a = px3 >> 24;
    if (a == 0u) return bg;
    if (a >= 250u) return 0xff000000u | (px3 & 0x00ffffffu);
    uint32_t ia = 255u - a;
    uint32_t r, g, b;
    if (premul) {
        r = ((px3 >> 16) & 0xffu) + gx_div255(((bg >> 16) & 0xffu) * ia);
        g = ((px3 >> 8) & 0xffu)  + gx_div255(((bg >> 8) & 0xffu) * ia);
        b = (px3 & 0xffu)         + gx_div255((bg & 0xffu) * ia);
        if (r > 255u) r = 255u;
        if (g > 255u) g = 255u;
        if (b > 255u) b = 255u;
    } else {
        r = gx_div255(((px3 >> 16) & 0xffu) * a + ((bg >> 16) & 0xffu) * ia);
        g = gx_div255(((px3 >> 8) & 0xffu) * a  + ((bg >> 8) & 0xffu) * ia);
        b = gx_div255((px3 & 0xffu) * a         + (bg & 0xffu) * ia);
    }
    return 0xff000000u | (r << 16) | (g << 8) | b;
}

static void render_ds_screen_layers(const uint8_t *mem, int eng, uint32_t *out,
                                    uint32_t bg_mask, int with_oam, int with_backdrop,
                                    uint32_t max_white_evy) {
    uint32_t io = DS_IO_BASE + (eng ? 0x1000u : 0x0000u);
    uint32_t pal = DS_PAL_BASE + (eng ? 0x0400u : 0x0000u);
    uint32_t bg_vram_base = eng ? 0x06200000u : 0x06000000u;
    uint32_t dispcnt = rd32(mem, io + 0x00);
    uint32_t disp_mode = (dispcnt >> 16) & 3u;
    uint32_t ext_pltt_en = (dispcnt >> 30) & 1u;
    uint16_t master_bright = rd16(mem, io + 0x6c);

    uint32_t backdrop = with_backdrop
        ? (disp_mode == 0 ? 0xff101420u : rgb555_to_argb8888(rd16(mem, pal)))
        : 0u;
    for (int i = 0; i < DS_W * DS_H; i++) out[i] = backdrop;

    if (eng == 0 && disp_mode == 2) {
        if (with_backdrop) {
            uint32_t bank = (dispcnt >> 18) & 3u;
            uint32_t vbase = 0x06800000u + bank * 0x20000u;
            for (int i = 0; i < DS_W * DS_H; i++) out[i] = rgb555_to_argb8888(rd16(mem, vbase + (uint32_t)i * 2u));
        }
    } else if (disp_mode == 1) {
        uint32_t char_step = eng ? 0u : ((dispcnt >> 24) & 7u) * 0x10000u;
        uint32_t scr_step  = eng ? 0u : ((dispcnt >> 27) & 7u) * 0x10000u;
        for (int prio = 3; prio >= 0; prio--) {
            for (int bg = 3; bg >= 0; bg--) {
                if (!(bg_mask & (1u << bg))) continue;
                if (!(dispcnt & (1u << (8 + bg)))) continue;
                uint16_t bgcnt = rd16(mem, io + 0x08u + (uint32_t)bg * 2u);
                if ((bgcnt & 3u) != (uint32_t)prio) continue;
                if (eng == 0 && bg == 0 && (dispcnt & 8u)) {
                    if (g_gx.has_front && g_gx.w > 0 && g_gx.h > 0) {
                        int gs_s = (g_gx.scale > 0) ? g_gx.scale : 1;
                        int gx_x0 = (g_gx.w - DS_W * gs_s) / 2;
                        int premul = g_gx.fb_premul;
                        for (int y = 0; y < DS_H; y++) {
                            int gy = y * gs_s + (gs_s >> 1);
                            if (gy < 0 || gy >= g_gx.h) continue;
                            const uint32_t *gxr = g_gx.fb_front + gy * g_gx.w;
                            for (int x = 0; x < DS_W; x++) {
                                int gx = gx_x0 + x * gs_s + (gs_s >> 1);
                                if (gx < 0 || gx >= g_gx.w) continue;
                                uint32_t px3 = gxr[gx];
                                if ((px3 >> 24) == 0u) continue;
                                int idx = y * DS_W + x;
                                out[idx] = and_composite_3d_over_bg(px3, (out[idx] >> 24) == 0u ? 0xff000000u : out[idx], premul);
                            }
                        }
                    }
                    continue;
                }
                uint32_t char_base = bg_vram_base + char_step + ((bgcnt >> 2) & 0xfu) * 0x4000u;
                uint32_t scr_base  = bg_vram_base + scr_step  + ((bgcnt >> 8) & 0x1fu) * 0x0800u;
                int is_8bpp = (bgcnt >> 7) & 1;
                uint32_t ext_pal_base = (is_8bpp && ext_pltt_en) ? find_bg_ext_pltt_base(mem, eng, bg) : 0u;
                uint32_t hofs = rd16(mem, io + 0x10u + (uint32_t)bg * 4u) & 0x1ffu;
                uint32_t vofs = rd16(mem, io + 0x12u + (uint32_t)bg * 4u) & 0x1ffu;
                uint32_t sz = (bgcnt >> 14) & 3u;
                uint32_t w_mask = (sz & 1) ? 511u : 255u;
                uint32_t h_mask = (sz & 2) ? 511u : 255u;
                for (int y = 0; y < DS_H; y++) {
                    uint32_t sy = ((uint32_t)y + vofs) & h_mask;
                    uint32_t ty = sy >> 3, py = sy & 7u;
                    for (int x = 0; x < DS_W; x++) {
                        uint32_t sx = ((uint32_t)x + hofs) & w_mask;
                        uint32_t tx = sx >> 3, px = sx & 7u;
                        uint32_t sb = 0;
                        if (tx >= 32) sb += 1;
                        if (ty >= 32) sb += (sz & 1) ? 2 : 1;
                        uint32_t map_addr = scr_base + sb * 0x800u + (((ty & 31u) * 32u + (tx & 31u)) * 2u);
                        uint16_t entry = rd16(mem, map_addr);
                        uint32_t tile = entry & 0x3ffu;
                        uint32_t fx = (entry & 0x400u) ? (7u - px) : px;
                        uint32_t fy = (entry & 0x800u) ? (7u - py) : py;
                        uint32_t cidx;
                        if (is_8bpp) {
                            cidx = mem[char_base + tile * 64u + fy * 8u + fx];
                            if (cidx == 0) continue;
                            if (ext_pal_base) {
                                uint32_t pslot = (entry >> 12) & 0xfu;
                                out[y * DS_W + x] = rgb555_to_argb8888(rd16(mem, ext_pal_base + (pslot * 256u + cidx) * 2u));
                            } else {
                                out[y * DS_W + x] = rgb555_to_argb8888(rd16(mem, pal + cidx * 2u));
                            }
                        } else {
                            uint8_t b = mem[char_base + tile * 32u + fy * 4u + (fx >> 1)];
                            cidx = (fx & 1u) ? (b >> 4) : (b & 0xfu);
                            if (cidx == 0) continue;
                            uint32_t pbank = (entry >> 12) & 0xfu;
                            out[y * DS_W + x] = rgb555_to_argb8888(rd16(mem, pal + (pbank * 16u + cidx) * 2u));
                        }
                    }
                }
            }
            if (with_oam && (dispcnt & (1u << 12))) render_ds_oam_prio(mem, eng, dispcnt, prio, out);
        }
    }

    uint32_t mb_mode = (master_bright >> 14) & 3u;
    uint32_t evy = master_bright & 0x1fu;
    if (evy > 16) evy = 16;
    if (mb_mode == 1 && evy > max_white_evy) evy = max_white_evy;
    if ((mb_mode == 1 || mb_mode == 2) && evy > 0) {
        for (int i = 0; i < DS_W * DS_H; i++) {
            uint32_t p = out[i];
            if ((p >> 24) == 0u) continue;
            uint32_t r = (p >> 16) & 0xffu, g = (p >> 8) & 0xffu, b = p & 0xffu;
            if (mb_mode == 1) { r += ((255u - r) * evy) >> 4; g += ((255u - g) * evy) >> 4; b += ((255u - b) * evy) >> 4; }
            else { r -= (r * evy) >> 4; g -= (g * evy) >> 4; b -= (b * evy) >> 4; }
            out[i] = 0xff000000u | (r << 16) | (g << 8) | b;
        }
    }
    for (int i = 0; i < DS_W * DS_H; i++) out[i] = argb_to_rgba(out[i]);
}

static void render_ds_screen_ex(const uint8_t *mem, int eng, uint32_t *out, uint32_t max_white_evy) {
    render_ds_screen_layers(mem, eng, out, 0x0fu, 1, 1, max_white_evy);
}

static void render_ds_screen(const uint8_t *mem, int eng, uint32_t *out) {
    render_ds_screen_ex(mem, eng, out, 16u);
}

static uint32_t g_studio_cache_argb[GX_MAX_W * GX_MAX_H];
static uint32_t g_studio_cache_rgba[GX_MAX_W * GX_MAX_H];
static int g_studio_cache_w = 0, g_studio_cache_h = 0, g_studio_cache_starry = -1;
static uint32_t g_and_shop_bg_3d[GX_MAX_W * GX_MAX_H];
static int g_and_shop_bg_w = 0, g_and_shop_bg_h = 0;

static void ensure_studio_cache(int hd_w, int hd_h, int starry) {
    if (g_studio_cache_w == hd_w && g_studio_cache_h == hd_h && g_studio_cache_starry == starry) return;
    for (int hy = 0; hy < hd_h; hy++) {
        uint32_t *dst_a = g_studio_cache_argb + hy * hd_w;
        uint32_t *dst_r = g_studio_cache_rgba + hy * hd_w;
        for (int hx = 0; hx < hd_w; hx++) {
            uint32_t p = psz_studio_bg_pixel(hx, hy, hd_w, hd_h, starry);
            dst_a[hx] = p;
            dst_r[hx] = argb_to_rgba(p);
        }
    }
    g_studio_cache_w = hd_w;
    g_studio_cache_h = hd_h;
    g_studio_cache_starry = starry;
}

/* Composite Main Engine (eng 0) at native HD 3D scale (base_w*S x 192*S) with Single-Screen scene modes -> RGBA8888 */
static void render_ds_eng0_hd(struct w2c_env *env, const uint8_t *mem, uint32_t *out_hd,
                              int scale, int base_w, int scene_mode) {
    base_w = gx_clamp_base_w(base_w);
    if (scale <= 1 && base_w == DS_W && scene_mode == PSZ_SCENE_NORMAL) {
        render_ds_screen(mem, 0, out_hd);
        return;
    }
    const int hd_w = base_w * scale;
    const int hd_h = DS_H * scale;
    const int x_off = (hd_w - DS_W * scale) / 2;
    uint32_t io  = DS_IO_BASE;
    uint32_t pal = DS_PAL_BASE;
    uint32_t bg_vram_base = 0x06000000u;
    uint32_t dispcnt = rd32(mem, io + 0x00);
    uint32_t disp_mode = (dispcnt >> 16) & 3u;
    uint32_t ext_pltt_en = (dispcnt >> 30) & 1u;
    uint16_t master_bright = rd16(mem, io + 0x6c);
    uint32_t mb_mode = (master_bright >> 14) & 3u;
    uint32_t evy = master_bright & 0x1fu;
    if (evy > 16) evy = 16;

    int has_3d = (disp_mode == 1 && (dispcnt & (1u << 8)) && (dispcnt & 8u) &&
                  g_gx.has_front && g_gx.scale == scale && g_gx.w == hd_w && g_gx.h == hd_h);

    if (scene_mode == PSZ_SCENE_TITLE || scene_mode == PSZ_SCENE_STUDIO_3D) {
        int starry = (scene_mode == PSZ_SCENE_TITLE) ? 1 : 0;
        int cover_title = (starry && has_3d && x_off > 0) ? 1 : 0;
        int title_src_w = DS_W * scale;
        int title_src_h = (hd_h * 90) / 100;
        uint32_t use_evy = evy;
        if (scene_mode == PSZ_SCENE_STUDIO_3D && mb_mode == 1 && use_evy > 4u) use_evy = 4u;
        ensure_studio_cache(hd_w, hd_h, starry);
        int do_fade = ((mb_mode == 1 || mb_mode == 2) && use_evy > 0u);
        int premul = g_gx.fb_premul;
        for (int hy = 0; hy < hd_h; hy++) {
            uint32_t *dst = out_hd + hy * hd_w;
            const uint32_t *bg_a = g_studio_cache_argb + hy * hd_w;
            const uint32_t *bg_r = g_studio_cache_rgba + hy * hd_w;
            int sy3 = cover_title ? ((hy * title_src_h) / hd_h) : hy;
            const uint32_t *gxr = has_3d ? (g_gx.fb_front + sy3 * hd_w) : NULL;
            for (int hx = 0; hx < hd_w; hx++) {
                uint32_t p = bg_a[hx];
                int touched = 0;
                if (gxr) {
                    int sx3 = cover_title ? (x_off + (hx * title_src_w) / hd_w) : hx;
                    uint32_t px3 = gxr[sx3];
                    if ((px3 >> 24) > 0u) {
                        p = and_composite_3d_over_bg(px3, p, premul);
                        touched = 1;
                    }
                }
                if (do_fade) {
                    uint32_t r = (p >> 16) & 0xffu, g = (p >> 8) & 0xffu, b = p & 0xffu;
                    if (mb_mode == 1) {
                        r += ((255u - r) * use_evy) >> 4;
                        g += ((255u - g) * use_evy) >> 4;
                        b += ((255u - b) * use_evy) >> 4;
                    } else {
                        r -= (r * use_evy) >> 4;
                        g -= (g * use_evy) >> 4;
                        b -= (b * use_evy) >> 4;
                    }
                    dst[hx] = argb_to_rgba(0xff000000u | (r << 16) | (g << 8) | b);
                } else {
                    dst[hx] = touched ? argb_to_rgba(p) : bg_r[hx];
                }
            }
        }
        return;
    }

    if (scene_mode == PSZ_SCENE_FACILITY || scene_mode == PSZ_SCENE_QUEST_COUNTER) {
        static uint32_t g_tmp_shop_fg[DS_W * DS_H];
        static uint32_t g_tmp_shop_e0full[DS_W * DS_H];
        static uint8_t  g_tmp_shop_sky[DS_W * DS_H];
        static uint16_t g_tmp_shop_q[DS_W * DS_H];
        if (env->cur_shop.active && env->cur_shop.view_mode > 0) {
            if (g_and_shop_bg_w <= 0) render_ds_screen_layers(mem, 1, env->tmp_front, 0x08u, 0, 1, 4u);
            psz_compose_shop_3d_hd(out_hd, hd_w, hd_h,
                                   g_and_shop_bg_w > 0 ? g_and_shop_bg_3d : NULL,
                                   g_and_shop_bg_w, g_and_shop_bg_h,
                                   env->tmp_front, NULL, NULL, 0, 1, 1);
            return;
        }
        render_ds_screen_layers(mem, 1, env->tmp_front,    0x08u, 0, 1, 4u);
        render_ds_screen_layers(mem, 1, g_tmp_shop_fg,     0x07u, 1, 0, 4u);
        render_ds_screen_layers(mem, 0, env->tmp_behind,   0x07u, 1, 0, 4u);
        render_ds_screen_ex    (mem, 0, g_tmp_shop_e0full,              4u);

        memset(g_tmp_shop_sky, 0, sizeof(g_tmp_shop_sky));
        {
            int qh = 0, qt = 0;
            for (int y = 26; y <= 170; y++) {
                int lx = y * DS_W + 0, rx = y * DS_W + (DS_W - 1);
                g_tmp_shop_sky[lx] = 1; g_tmp_shop_q[qt++] = (uint16_t)lx;
                g_tmp_shop_sky[rx] = 1; g_tmp_shop_q[qt++] = (uint16_t)rx;
            }
            for (int x = 1; x < DS_W - 1; x++) {
                int ty = 26 * DS_W + x, by = 170 * DS_W + x;
                g_tmp_shop_sky[ty] = 1; g_tmp_shop_q[qt++] = (uint16_t)ty;
                g_tmp_shop_sky[by] = 1; g_tmp_shop_q[qt++] = (uint16_t)by;
            }
            while (qh < qt) {
                int idx = g_tmp_shop_q[qh++];
                int cx = idx % DS_W, cy = idx / DS_W;
                uint32_t fg = env->tmp_behind[idx];
                uint32_t p  = g_tmp_shop_e0full[idx];
                int r = (int)(p & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)((p >> 16) & 0xffu);
                int is_dark = (r < 142 && g < 142 && b < 142);
                int is_pill = (cy >= 27 && cy <= 47 && cx >= 6 && cx <= 140 && r >= 220 && (b - r) <= 32);
                if ((fg >> 24) != 0u || is_dark || is_pill) {
                    g_tmp_shop_sky[idx] = 0;
                    continue;
                }
                static const int dx4[4] = { -1, 1, 0, 0 };
                static const int dy4[4] = { 0, 0, -1, 1 };
                for (int k = 0; k < 4; k++) {
                    int nx = cx + dx4[k], ny = cy + dy4[k];
                    if (nx < 0 || nx >= DS_W || ny < 26 || ny > 170) continue;
                    int ni = ny * DS_W + nx;
                    if (g_tmp_shop_sky[ni]) continue;
                    if ((env->tmp_behind[ni] >> 24) != 0u) continue;
                    uint32_t np = g_tmp_shop_e0full[ni];
                    int nr = (int)(np & 0xffu), ng = (int)((np >> 8) & 0xffu), nb = (int)((np >> 16) & 0xffu);
                    if (nr < 142 && ng < 142 && nb < 142) continue;
                    if (ny >= 27 && ny <= 47 && nx >= 6 && nx <= 140 && nr >= 220 && (nb - nr) <= 32) continue;
                    g_tmp_shop_sky[ni] = 1;
                    g_tmp_shop_q[qt++] = (uint16_t)ni;
                }
            }
            for (int y = 171; y < DS_H; y++) {
                for (int x = 0; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if ((env->tmp_behind[idx] >> 24) != 0u) continue;
                    int outside = (x < 10 || x > 245 || y > 190);
                    if (!outside) {
                        int dxl = x - 10, dxr = 245 - x, dyt = y - 171, dyb = 190 - y;
                        if ((dxl + dyt < 4) || (dxr + dyt < 4) || (dxl + dyb < 4) || (dxr + dyb < 4)) outside = 1;
                    }
                    if (outside) g_tmp_shop_sky[idx] = 1;
                }
            }
            for (int y = 0; y < 17; y++) {
                for (int x = 156; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if ((env->tmp_behind[idx] >> 24) != 0u) continue;
                    uint32_t p = g_tmp_shop_e0full[idx];
                    int r = (int)(p & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)((p >> 16) & 0xffu);
                    if (r >= 175 && g >= 195 && b >= 215) g_tmp_shop_sky[idx] = 1;
                }
            }
            for (int i = 0; i < DS_W * DS_H; i++) {
                env->tmp_behind[i] = g_tmp_shop_sky[i] ? 0u : g_tmp_shop_e0full[i];
            }
        }

        psz_compose_shop_3d_hd(out_hd, hd_w, hd_h,
                               g_and_shop_bg_w > 0 ? g_and_shop_bg_3d : NULL,
                               g_and_shop_bg_w, g_and_shop_bg_h,
                               env->tmp_front, env->tmp_behind, g_tmp_shop_fg,
                               scene_mode == PSZ_SCENE_QUEST_COUNTER, 0, 1);
        return;
    }

    if (scene_mode == PSZ_SCENE_STUDIO_ART) {
        render_ds_screen_ex(mem, 0, env->tmp_behind, 4u);
        ensure_studio_cache(hd_w, hd_h, 0);
        memcpy(out_hd, g_studio_cache_rgba, (size_t)hd_w * (size_t)hd_h * sizeof(uint32_t));
        /* Extract clean 256x110 feathered ARGB8888 class art for native Java UI showcase */
        const int src_y0 = 24, art_h = 110;
        for (int dy = 0; dy < art_h; dy++) {
            uint32_t alpha = (dy >= art_h - 14) ? (uint32_t)(((art_h - dy) * 255) / 14) : 255u;
            const uint32_t *srow = env->tmp_behind + (src_y0 + dy) * DS_W;
            uint32_t *drow = env->class_art_argb + dy * DS_W;
            for (int sx = 0; sx < DS_W; sx++) {
                uint32_t p_argb = argb_to_rgba(srow[sx]);
                if (psz_is_ds_magenta_key(p_argb)) {
                    drow[sx] = 0x00f0f6fcu;
                } else {
                    drow[sx] = (alpha << 24) | (p_argb & 0x00ffffffu);
                }
            }
        }
        env->class_art_valid = 1;
        return;
    }

    if (!has_3d) {
        render_ds_screen(mem, 0, env->tmp_behind);
        uint32_t white_rgba = argb_to_rgba(0xffffffffu);
        if (scene_mode == PSZ_SCENE_SPLASH && mb_mode == 2 && evy > 0u) {
            uint32_t c = 255u - ((255u * evy) >> 4);
            white_rgba = argb_to_rgba(0xff000000u | (c << 16) | (c << 8) | c);
        }
        if (x_off > 0) {
            for (int hy = 0; hy < hd_h; hy++) {
                int sy = hy / scale;
                uint32_t *dst = out_hd + hy * hd_w;
                uint32_t col_l = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : env->tmp_behind[sy * DS_W + 0];
                uint32_t col_r = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : env->tmp_behind[sy * DS_W + (DS_W - 1)];
                if (psz_is_ds_magenta_key(argb_to_rgba(col_l))) col_l = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : argb_to_rgba(0xff0a1020u);
                if (psz_is_ds_magenta_key(argb_to_rgba(col_r))) col_r = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : argb_to_rgba(0xff0a1020u);
                for (int hx = 0; hx < x_off; hx++) dst[hx] = col_l;
                for (int hx = x_off + DS_W * scale; hx < hd_w; hx++) dst[hx] = col_r;
            }
        }
        for (int sy = 0; sy < DS_H; sy++) {
            for (int sx = 0; sx < DS_W; sx++) {
                uint32_t px = env->tmp_behind[sy * DS_W + sx];
                if (scene_mode == PSZ_SCENE_SPLASH && psz_is_ds_magenta_key(argb_to_rgba(px))) px = white_rgba;
                for (int dy = 0; dy < scale; dy++) {
                    uint32_t *row = out_hd + (sy * scale + dy) * hd_w + x_off + sx * scale;
                    for (int dx = 0; dx < scale; dx++) row[dx] = px;
                }
            }
        }
        return;
    }

    uint32_t raw_backdrop = rgb555_to_argb8888(rd16(mem, pal));
    int bad_bg = psz_is_ds_magenta_key(raw_backdrop);
    uint32_t backdrop = (scene_mode == PSZ_SCENE_SPLASH && bad_bg) ? 0xffffffffu
                      : (bad_bg ? 0xff141c2au : raw_backdrop);
    if ((dispcnt & 0x0e00u) == 0u && (dispcnt & (1u << 12)) == 0u) {
        uint32_t bg = (scene_mode == PSZ_SCENE_SPLASH) ? 0xffffffffu : backdrop;
        uint32_t bg_rgba = argb_to_rgba(bg);
        int do_fade = ((mb_mode == 1 || mb_mode == 2) && evy > 0u);
        int npix = hd_w * hd_h;
        int premul = g_gx.fb_premul;
        const uint32_t *gxp = g_gx.fb_front;
        for (int i = 0; i < npix; i++) {
            uint32_t px3 = gxp[i];
            uint32_t a = px3 >> 24;
            uint32_t p;
            if (a == 0u) {
                if (!do_fade) { out_hd[i] = bg_rgba; continue; }
                p = bg;
            } else {
                p = and_composite_3d_over_bg(px3, bg, premul);
            }
            if (do_fade) {
                uint32_t r = (p >> 16) & 0xffu, g = (p >> 8) & 0xffu, b = p & 0xffu;
                if (mb_mode == 1) { r += ((255u - r) * evy) >> 4; g += ((255u - g) * evy) >> 4; b += ((255u - b) * evy) >> 4; }
                else              { r -= (r * evy) >> 4; g -= (g * evy) >> 4; b -= (b * evy) >> 4; }
                p = 0xff000000u | (r << 16) | (g << 8) | b;
            }
            out_hd[i] = argb_to_rgba(p);
        }
        if (env->cur_fe.gs == 1 && !do_fade) {
            memcpy(g_and_shop_bg_3d, out_hd, (size_t)npix * sizeof(uint32_t));
            g_and_shop_bg_w = hd_w;
            g_and_shop_bg_h = hd_h;
        }
        return;
    }

    for (int i = 0; i < DS_W * DS_H; i++) {
        env->tmp_behind[i] = backdrop;
        env->tmp_front[i] = 0u;
    }

    uint32_t char_step = ((dispcnt >> 24) & 7u) * 0x10000u;
    uint32_t scr_step  = ((dispcnt >> 27) & 7u) * 0x10000u;
    int seen_3d = 0;
    for (int prio = 3; prio >= 0; prio--) {
        for (int bg = 3; bg >= 0; bg--) {
            if (!(dispcnt & (1u << (8 + bg)))) continue;
            uint16_t bgcnt = rd16(mem, io + 0x08u + (uint32_t)bg * 2u);
            if ((bgcnt & 3u) != (uint32_t)prio) continue;
            if (bg == 0 && (dispcnt & 8u)) { seen_3d = 1; continue; }
            uint32_t *dst2d = seen_3d ? env->tmp_front : env->tmp_behind;
            uint32_t char_base = bg_vram_base + char_step + ((bgcnt >> 2) & 0xfu) * 0x4000u;
            uint32_t scr_base  = bg_vram_base + scr_step  + ((bgcnt >> 8) & 0x1fu) * 0x0800u;
            int is_8bpp = (bgcnt >> 7) & 1;
            uint32_t ext_pal_base = (is_8bpp && ext_pltt_en) ? find_bg_ext_pltt_base(mem, 0, bg) : 0u;
            uint32_t hofs = rd16(mem, io + 0x10u + (uint32_t)bg * 4u) & 0x1ffu;
            uint32_t vofs = rd16(mem, io + 0x12u + (uint32_t)bg * 4u) & 0x1ffu;
            uint32_t sz = (bgcnt >> 14) & 3u;
            uint32_t w_mask = (sz & 1) ? 511u : 255u;
            uint32_t h_mask = (sz & 2) ? 511u : 255u;
            for (int y = 0; y < DS_H; y++) {
                uint32_t sy = ((uint32_t)y + vofs) & h_mask;
                uint32_t ty = sy >> 3, py = sy & 7u;
                for (int x = 0; x < DS_W; x++) {
                    uint32_t sx = ((uint32_t)x + hofs) & w_mask;
                    uint32_t tx = sx >> 3, px = sx & 7u;
                    uint32_t sb = 0;
                    if (tx >= 32) sb += 1;
                    if (ty >= 32) sb += (sz & 1) ? 2 : 1;
                    uint32_t map_addr = scr_base + sb * 0x800u + (((ty & 31u) * 32u + (tx & 31u)) * 2u);
                    uint16_t entry = rd16(mem, map_addr);
                    uint32_t tile = entry & 0x3ffu;
                    uint32_t fx = (entry & 0x400u) ? (7u - px) : px;
                    uint32_t fy = (entry & 0x800u) ? (7u - py) : py;
                    uint32_t cidx;
                    if (is_8bpp) {
                        cidx = mem[char_base + tile * 64u + fy * 8u + fx];
                        if (cidx == 0) continue;
                        if (ext_pal_base) {
                            uint32_t pslot = (entry >> 12) & 0xfu;
                            dst2d[y * DS_W + x] = rgb555_to_argb8888(rd16(mem, ext_pal_base + (pslot * 256u + cidx) * 2u));
                        } else {
                            dst2d[y * DS_W + x] = rgb555_to_argb8888(rd16(mem, pal + cidx * 2u));
                        }
                    } else {
                        uint8_t b = mem[char_base + tile * 32u + fy * 4u + (fx >> 1)];
                        cidx = (fx & 1u) ? (b >> 4) : (b & 0xfu);
                        if (cidx == 0) continue;
                        uint32_t pbank = (entry >> 12) & 0xfu;
                        dst2d[y * DS_W + x] = rgb555_to_argb8888(rd16(mem, pal + (pbank * 16u + cidx) * 2u));
                    }
                }
            }
        }
        if (dispcnt & (1u << 12)) {
            render_ds_oam_prio(mem, 0, dispcnt, prio, seen_3d ? env->tmp_front : env->tmp_behind);
        }
    }

    int premul = g_gx.fb_premul;
    if (x_off > 0) {
        for (int hy = 0; hy < hd_h; hy++) {
            int sy = hy / scale;
            uint32_t *dst = out_hd + hy * hd_w;
            const uint32_t *gxr = g_gx.fb_front + hy * hd_w;
            for (int side = 0; side < 2; side++) {
                int x0 = side == 0 ? 0 : (x_off + DS_W * scale);
                int x1 = side == 0 ? x_off : hd_w;
                uint32_t wbg = backdrop;
                if (scene_mode == PSZ_SCENE_SPLASH) {
                    wbg = 0xffffffffu;
                } else if (bad_bg) {
                    uint32_t edge = env->tmp_behind[sy * DS_W + (side == 0 ? 0 : (DS_W - 1))];
                    wbg = psz_is_ds_magenta_key(edge) ? 0xff141c2au : edge;
                }
                for (int hx = x0; hx < x1; hx++) {
                    dst[hx] = and_composite_3d_over_bg(gxr[hx], wbg, premul);
                }
            }
        }
    }

    for (int sy = 0; sy < DS_H; sy++) {
        const uint32_t *fg_row = env->tmp_front + sy * DS_W;
        const uint32_t *bg_row = env->tmp_behind + sy * DS_W;
        for (int dy = 0; dy < scale; dy++) {
            int hy = sy * scale + dy;
            uint32_t *dst_line = out_hd + hy * hd_w + x_off;
            const uint32_t *gx_line = g_gx.fb_front + hy * hd_w + x_off;
            for (int sx = 0; sx < DS_W; sx++) {
                uint32_t fg = fg_row[sx];
                uint32_t *row = dst_line + sx * scale;
                if (fg != 0u) {
                    for (int dx = 0; dx < scale; dx++) row[dx] = fg;
                } else {
                    uint32_t bg = bg_row[sx];
                    const uint32_t *gxr = gx_line + sx * scale;
                    for (int dx = 0; dx < scale; dx++) {
                        row[dx] = and_composite_3d_over_bg(gxr[dx], bg, premul);
                    }
                }
            }
        }
    }

    int npix = hd_w * hd_h;
    if ((mb_mode == 1 || mb_mode == 2) && evy > 0) {
        for (int i = 0; i < npix; i++) {
            uint32_t p = out_hd[i];
            uint32_t r = (p >> 16) & 0xffu, g = (p >> 8) & 0xffu, b = p & 0xffu;
            if (mb_mode == 1) { r += ((255u - r) * evy) >> 4; g += ((255u - g) * evy) >> 4; b += ((255u - b) * evy) >> 4; }
            else { r -= (r * evy) >> 4; g -= (g * evy) >> 4; b -= (b * evy) >> 4; }
            out_hd[i] = argb_to_rgba(0xff000000u | (r << 16) | (g << 8) | b);
        }
    } else {
        for (int i = 0; i < npix; i++) out_hd[i] = argb_to_rgba(out_hd[i]);
        if (env->cur_fe.gs == 1) {
            memcpy(g_and_shop_bg_3d, out_hd, (size_t)npix * sizeof(uint32_t));
            g_and_shop_bg_w = hd_w;
            g_and_shop_bg_h = hd_h;
        }
    }
}

static void render_ds_sub_transparent_rgba(const uint8_t *mem, uint32_t *out) {
    render_ds_screen_layers(mem, 1, out, 0x0fu, 1, 0, 16u);
}

static void pump_input_and_render(struct w2c_env *env) {
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    m->data[DS_KEYINPUT_ADDR + 0] = (uint8_t)(env->cur_keyinput & 0xffu);
    m->data[DS_KEYINPUT_ADDR + 1] = (uint8_t)(env->cur_keyinput >> 8);
    m->data[DS_KEYXY_ADDR + 0]    = (uint8_t)(env->cur_keyxy & 0xffu);
    m->data[DS_KEYXY_ADDR + 1]    = (uint8_t)(env->cur_keyxy >> 8);
    uint32_t powcnt = rd32(m->data, DS_IO_BASE + 0x304u);
    env->swap_lcd = (powcnt >> 15) & 1;

    memset(&env->cur_fe, 0, sizeof(env->cur_fe));
    env->cur_fe.gs = -1;
    env->cur_fe.page_id = -1;
    {
        u32 fe_ptr = w2c_psz__game_psz_port_query_frontend_ui(env->game);
        if (fe_ptr && (size_t)fe_ptr + sizeof(env->cur_fe) <= m->size) {
            memcpy(&env->cur_fe, m->data + fe_ptr, sizeof(env->cur_fe));
        }
        memset(&env->cur_fmap, 0, sizeof(env->cur_fmap));
        u32 fm_ptr = w2c_psz__game_psz_port_query_field_map(env->game);
        if (fm_ptr && (size_t)fm_ptr + sizeof(env->cur_fmap) <= m->size) {
            memcpy(&env->cur_fmap, m->data + fm_ptr, sizeof(env->cur_fmap));
        }
        memset(&env->cur_shop, 0, sizeof(env->cur_shop));
        if (env->cur_fe.gs == 1 || env->cur_fe.gs == 8) {
            u32 sh_ptr = w2c_psz__game_psz_port_query_shop_ui(env->game);
            if (sh_ptr && (size_t)sh_ptr + sizeof(env->cur_shop) <= m->size) {
                memcpy(&env->cur_shop, m->data + sh_ptr, sizeof(env->cur_shop));
            }
        }
        memset(&env->cur_sub, 0, sizeof(env->cur_sub));
        if (env->cur_fe.gs == 1 && (env->cur_fe.hud_id == 3 || env->cur_fe.hud_id == 4 ||
                                    env->cur_fe.hud_id == 5 || env->cur_fe.hud_id == 6 ||
                                    env->cur_fe.hud_id == 11 || env->cur_fe.hud_id == 12)) {
            u32 sm_ptr = w2c_psz__game_psz_port_query_submenu_ui(env->game);
            if (sm_ptr && (size_t)sm_ptr + sizeof(env->cur_sub) <= m->size) {
                memcpy(&env->cur_sub, m->data + sm_ptr, sizeof(env->cur_sub));
            }
        }
    }
    if (env->cur_fe.gs < 0 && env->arm9_ptr && (size_t)env->arm9_ptr + 0x101dfcu <= m->size) {
        uint32_t gsm = rd32(m->data, env->arm9_ptr + 0x101df8u);
        if (gsm >= 0x10000u && (size_t)gsm + 16u <= m->size) {
            env->cur_fe.gs = (int32_t)rd32(m->data, gsm + 12u);
        }
    }

    int scene_mode = psz_select_single_scene_mode(env->single_mode != 0,
                                                  env->single_swapped != 0,
                                                  env->cur_fe.gs,
                                                  env->cur_fe.page_id);
    gx_set_scene_shift_x(psz_scene_3d_shift_x(scene_mode, env->cur_fe.gs));
    gx_set_vn_wide_bg(scene_mode == PSZ_SCENE_VN ? 1 : 0);

    int sc = (env->res_scale >= 1 && env->res_scale <= GX_MAX_SCALE) ? env->res_scale : 1;
    psz_gpu_present_if_dirty();
    render_ds_eng0_hd(env, m->data, env->fb_eng0_hd, sc, env->base_w, scene_mode);

    int gs = env->cur_fe.gs;
    int hud_id = env->cur_fe.hud_id;
    int is_native_sub = (hud_id == 3 || hud_id == 4 || hud_id == 5 || hud_id == 6 ||
                         hud_id == 7 || hud_id == 11 || hud_id == 12 ||
                         hud_id == 15 || hud_id == 16 || hud_id == 19);
    int want_hud0_widgets = (env->single_mode && !env->single_swapped &&
                             gs == 1 && hud_id <= 0 && env->vblank_pumped_this_frame == 0);
    int want_start_sub_cards = (env->single_mode && !env->single_swapped &&
                                gs == 1 && hud_id >= 3 && hud_id != 14 && !is_native_sub);
    int need_eng1 = (!env->single_mode || env->single_swapped ||
                     (gs == 1 && hud_id >= 2 && !is_native_sub) ||
                     gs == 4 || gs == 5 || gs == 6 ||
                     (gs == 9 && env->cur_fe.page_id == 2) ||
                     want_hud0_widgets);
    if (need_eng1) {
        render_ds_screen(m->data, 1, env->fb_eng1);
        if (want_hud0_widgets) {
            psz_extract_eng1_hud_widgets(env->fb_eng1, env->fb_eng1_alpha);
        } else if (want_start_sub_cards) {
            psz_extract_eng1_start_submenu(env->fb_eng1, env->fb_eng1_alpha, 1);
        }
    }
    if (env->single_mode && !env->single_swapped && scene_mode == PSZ_SCENE_NORMAL &&
        gs != 1 && gs != 8 && gs != 12 && gs != 14 && env->swap_lcd) {
        render_ds_sub_transparent_rgba(m->data, env->fb_eng1_alpha);
    }
    env->frame_count++;
}

/* ---- 3D GX MMIO + FIFO Hooks ---- */
void psz_gx_mmio_write32(uint8_t *ram, uint32_t addr, uint32_t val) {
    gx_process_mmio_write32(ram, addr, val);
}

void w2c_env_psz_host_gx_fifo(struct w2c_env *env, u32 src_ptr, u32 byte_len) {
    if (!env || !env->game || !src_ptr || byte_len < 4) return;
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    uint32_t words = byte_len >> 2;
    if ((uint64_t)src_ptr + (uint64_t)words * 4u > m->size) return;
    for (uint32_t i = 0; i < words; i++) {
        psz_gx_mmio_write32(m->data, 0x04000400u, rd32(m->data, src_ptr + i * 4u));
    }
}

/* ---- wasm2c Host Import Implementations ---- */
void w2c_env_psz_host_log(struct w2c_env *env, u32 msg_ptr) {
    const char *s = (const char *)mem_ptr(env, msg_ptr);
    if (s) LOGI("%s", s);
}
void w2c_env_psz_host_log_hex(struct w2c_env *env, u32 tag_ptr, u32 a, u32 b) {
    const char *s = (const char *)mem_ptr(env, tag_ptr);
    LOGI("%s: 0x%08x 0x%08x", s ? s : "?", a, b);
}
void w2c_env_psz_host_stub_hit(struct w2c_env *env, u32 name_ptr) { (void)env; (void)name_ptr; }
void w2c_env_psz_host_vblank_wait(struct w2c_env *env) {
    {
        wasm_rt_memory_t *em = w2c_psz__game_memory(env->game);
        psz_ds_update_entropy(em->data, (uint64_t)time(NULL), now_ns() / 1000ULL,
                              (uint32_t)env->frame_count, 0);
    }
    if (env->vblank_pumped_this_frame == 0) {
        pump_input_and_render(env);
        if (env->fps_mode == 60) {
            int sc = (env->res_scale >= 1 && env->res_scale <= GX_MAX_SCALE) ? env->res_scale : 1;
            int bw = gx_clamp_base_w(env->base_w);
            size_t hd_bytes = (size_t)(bw * sc) * (size_t)(DS_H * sc) * sizeof(uint32_t);
            memcpy(env->fb_eng0_hd_v0, env->fb_eng0_hd, hd_bytes);
            memcpy(env->fb_eng1_v0, env->fb_eng1, sizeof(env->fb_eng1));
            memcpy(env->fb_eng1_alpha_v0, env->fb_eng1_alpha, sizeof(env->fb_eng1_alpha));
            env->has_v0 = 1;
        }
    } else if (env->fps_mode == 60 && env->vblank_pumped_this_frame == 1) {
        /* Render interpolated t=0.5 midpoint 3D frame into fb_top / fb_bot */
        pump_input_and_render(env);
    } else {
        env->frame_count++;
    }
    env->vblank_pumped_this_frame++;
}
u32 w2c_env_psz_host_get_ticks_lo(struct w2c_env *env) { return (u32)(ds_ticks(env) & 0xffffffffu); }
u32 w2c_env_psz_host_get_ticks_hi(struct w2c_env *env) { return (u32)(ds_ticks(env) >> 32); }

static int rom_fid_bounds(struct w2c_env *env, uint32_t fid, uint32_t *out_start, uint32_t *out_size) {
    if (!env->rom_buf || (fid + 1u) * 8u > env->fat_sz) return 0;
    uint32_t fs = rd32(env->rom_buf, env->fat_off + fid * 8u);
    uint32_t fe = rd32(env->rom_buf, env->fat_off + fid * 8u + 4u);
    if (fe < fs || fe > env->rom_size) return 0;
    *out_start = fs; *out_size = fe - fs; return 1;
}
u32 w2c_env_psz_host_fs_open(struct w2c_env *env, u32 path_ptr) {
    const char *rel = (const char *)mem_ptr(env, path_ptr);
    if (!rel) return (u32)-1;
    while (*rel == '/') rel++;
    int fid = nds_fnt_find_file_id(env, rel);
    if (fid < 0) return (u32)-1;
    uint32_t fs = 0, fsz = 0;
    return rom_fid_bounds(env, (uint32_t)fid, &fs, &fsz) ? (0x40000000u | (uint32_t)fid) : (u32)-1;
}
u32 w2c_env_psz_host_fs_open_by_id(struct w2c_env *env, u32 fid) {
    uint32_t fs = 0, fsz = 0;
    return rom_fid_bounds(env, fid, &fs, &fsz) ? (0x40000000u | fid) : (u32)-1;
}
u32 w2c_env_psz_host_fs_close(struct w2c_env *env, u32 h) { (void)env; return (h & 0x40000000u) ? 1u : 0u; }
u32 w2c_env_psz_host_fs_read(struct w2c_env *env, u32 h, u32 dst_ptr, u32 len) {
    uint8_t *dst = mem_ptr(env, dst_ptr);
    if (!dst || !(h & 0x40000000u)) return (u32)-1;
    uint32_t fs = 0, fsz = 0;
    if (!rom_fid_bounds(env, h & 0x3fffffffu, &fs, &fsz)) return (u32)-1;
    if (env->rom_seek_pos >= fsz) return 0;
    uint32_t avail = fsz - env->rom_seek_pos;
    uint32_t to_read = (len < avail) ? len : avail;
    memcpy(dst, env->rom_buf + fs + env->rom_seek_pos, to_read);
    env->rom_seek_pos += to_read;
    return to_read;
}
u32 w2c_env_psz_host_fs_seek(struct w2c_env *env, u32 h, u32 off, u32 mode) {
    if (!(h & 0x40000000u)) return 0;
    uint32_t fs = 0, fsz = 0;
    if (!rom_fid_bounds(env, h & 0x3fffffffu, &fs, &fsz)) return 0;
    int64_t np = env->rom_seek_pos;
    int32_t soff = (int32_t)off;
    if (mode == 0) np = soff; else if (mode == 1) np += soff; else if (mode == 2) np = (int64_t)fsz + soff;
    if (np < 0) np = 0; if (np > (int64_t)fsz) np = fsz;
    env->rom_seek_pos = (uint32_t)np;
    return 1;
}
u32 w2c_env_psz_host_fs_size(struct w2c_env *env, u32 h) {
    if (!(h & 0x40000000u)) return 0;
    uint32_t fs = 0, fsz = 0;
    return rom_fid_bounds(env, h & 0x3fffffffu, &fs, &fsz) ? fsz : 0u;
}
u32 w2c_env_psz_host_fs_tell(struct w2c_env *env, u32 h) { return (h & 0x40000000u) ? env->rom_seek_pos : 0u; }
u32 w2c_env_psz_host_debug_flags(struct w2c_env *env) { (void)env; return 0u; }
u32 w2c_env_psz_host_overlay_load(struct w2c_env *env, u32 oid) { (void)env; (void)oid; return 1u; }
static void android_build_ext_save_path(const struct w2c_env *env, char *out, size_t cap) {
    const char *base = (env && env->save_path[0]) ? env->save_path : "psz_save.sav";
    const char *dot = strrchr(base, '.');
    const char *sl = strrchr(base, '/');
    if (dot && (!sl || dot > sl)) {
        size_t pfx = (size_t)(dot - base);
        if (pfx + 9 < cap) {
            memcpy(out, base, pfx);
            snprintf(out + pfx, cap - pfx, "_ext.sav");
            return;
        }
    }
    snprintf(out, cap, "%s.ext", base);
}

u32 w2c_env_psz_host_save_read(struct w2c_env *env, u32 off, u32 dst_ptr, u32 len) {
    uint8_t *dst = mem_ptr(env, dst_ptr);
    if (!dst) return 0;
    char ext_path[512];
    const char *spath = env->save_path;
    u32 foff = off;
    if (off >= 0x10000u) {
        android_build_ext_save_path(env, ext_path, sizeof(ext_path));
        spath = ext_path;
        foff = off - 0x10000u;
    }
    FILE *f = fopen(spath, "rb");
    if (!f) { memset(dst, 0xff, len); return len; }
    fseek(f, (long)foff, SEEK_SET);
    size_t n = fread(dst, 1, len, f);
    if (n < len) memset(dst + n, 0xff, len - n);
    fclose(f);
    return len;
}
u32 w2c_env_psz_host_save_write(struct w2c_env *env, u32 off, u32 src_ptr, u32 len) {
    const uint8_t *src = mem_ptr(env, src_ptr);
    if (!src) return 0;
    char ext_path[512];
    const char *spath = env->save_path;
    u32 foff = off;
    int init_pages = 16;
    if (off >= 0x10000u) {
        android_build_ext_save_path(env, ext_path, sizeof(ext_path));
        spath = ext_path;
        foff = off - 0x10000u;
        init_pages = 32;
    }
    FILE *f = fopen(spath, "r+b");
    if (!f) {
        f = fopen(spath, "w+b");
        if (!f) return 0;
        uint8_t blank[4096];
        memset(blank, 0xff, sizeof(blank));
        for (int i = 0; i < init_pages; i++) fwrite(blank, 1, sizeof(blank), f);
        fflush(f);
    }
    fseek(f, (long)foff, SEEK_SET);
    size_t n = fwrite(src, 1, len, f);
    fclose(f);
    return (u32)n;
}
u32 w2c_env_psz_host_touch_read(struct w2c_env *env, u32 out_ptr) {
    uint8_t *p = mem_ptr(env, out_ptr);
    if (!p) return 0;
    uint16_t vals[4] = { env->touch_x, env->touch_y, env->touch_down, 0 };
    memcpy(p, vals, sizeof(vals));
    return env->touch_down;
}
u32 w2c_env_psz_host_net_host(struct w2c_env *env, u32 beacon_ptr, u32 beacon_len) {
    JNIEnv *jenv = g_step_jenv;
    if (!jenv || !g_net_cls || !g_mid_net_host) return (u32)-1;
    uint32_t n = beacon_len > 80u ? 80u : beacon_len;
    jbyteArray arr = (*jenv)->NewByteArray(jenv, (jsize)n);
    if (!arr) return (u32)-1;
    const uint8_t *src = beacon_ptr ? mem_ptr(env, beacon_ptr) : NULL;
    if (src && n > 0) (*jenv)->SetByteArrayRegion(jenv, arr, 0, (jsize)n, (const jbyte *)src);
    jint rc = (*jenv)->CallStaticIntMethod(jenv, g_net_cls, g_mid_net_host, arr);
    (*jenv)->DeleteLocalRef(jenv, arr);
    return (u32)rc;
}
u32 w2c_env_psz_host_net_scan(struct w2c_env *env) {
    (void)env;
    JNIEnv *jenv = g_step_jenv;
    if (!jenv || !g_net_cls || !g_mid_net_scan) return (u32)-1;
    return (u32)(*jenv)->CallStaticIntMethod(jenv, g_net_cls, g_mid_net_scan);
}
u32 w2c_env_psz_host_net_join(struct w2c_env *env, u32 room_idx) {
    (void)env;
    JNIEnv *jenv = g_step_jenv;
    if (!jenv || !g_net_cls || !g_mid_net_join) return (u32)-1;
    return (u32)(*jenv)->CallStaticIntMethod(jenv, g_net_cls, g_mid_net_join, (jint)room_idx);
}
void w2c_env_psz_host_net_disconnect(struct w2c_env *env) {
    (void)env;
    JNIEnv *jenv = g_step_jenv;
    if (!jenv || !g_net_cls || !g_mid_net_disc) return;
    (*jenv)->CallStaticVoidMethod(jenv, g_net_cls, g_mid_net_disc);
}
void w2c_env_psz_host_net_set_entry(struct w2c_env *env, u32 allow) {
    (void)env;
    JNIEnv *jenv = g_step_jenv;
    if (!jenv || !g_net_cls || !g_mid_net_entry) return;
    (*jenv)->CallStaticVoidMethod(jenv, g_net_cls, g_mid_net_entry, (jint)(allow ? 1 : 0));
}
u32 w2c_env_psz_host_net_send(struct w2c_env *env, u32 buf_ptr, u32 len) {
    JNIEnv *jenv = g_step_jenv;
    const uint8_t *src = buf_ptr ? mem_ptr(env, buf_ptr) : NULL;
    if (!jenv || !g_net_cls || !g_mid_net_send || !src || len == 0 || len > 1020u) return (u32)-1;
    jbyteArray arr = (*jenv)->NewByteArray(jenv, (jsize)len);
    if (!arr) return (u32)-1;
    (*jenv)->SetByteArrayRegion(jenv, arr, 0, (jsize)len, (const jbyte *)src);
    jint rc = (*jenv)->CallStaticIntMethod(jenv, g_net_cls, g_mid_net_send, arr);
    (*jenv)->DeleteLocalRef(jenv, arr);
    return (u32)rc;
}
u32 w2c_env_psz_host_net_poll(struct w2c_env *env, u32 out_ptr, u32 max_len) {
    JNIEnv *jenv = g_step_jenv;
    uint8_t *dst = out_ptr ? mem_ptr(env, out_ptr) : NULL;
    if (!jenv || !g_net_cls || !g_mid_net_poll || !dst || max_len == 0) return 0u;
    jbyteArray arr = (jbyteArray)(*jenv)->CallStaticObjectMethod(jenv, g_net_cls, g_mid_net_poll);
    if (!arr) return 0u;
    jsize n = (*jenv)->GetArrayLength(jenv, arr);
    if ((u32)n > max_len) n = (jsize)max_len;
    if (n > 0) (*jenv)->GetByteArrayRegion(jenv, arr, 0, n, (jbyte *)dst);
    (*jenv)->DeleteLocalRef(jenv, arr);
    return (u32)n;
}

/* ---- DS Audio Engine (SDAT / SSEQ / SSAR / SBNK / SWAR / STRM) & 60 FPS ---- */
void w2c_env_psz_host_snd_init(struct w2c_env *env) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    psz_audio_init_state();
    pthread_mutex_unlock(&g_aud_mtx);
    LOGI("[audio] Android DS audio engine initialized (44.1 kHz stereo)");
}

u32 w2c_env_psz_host_snd_open_sdat(struct w2c_env *env, u32 slot, u32 path_ptr) {
    const char *raw = (const char *)mem_ptr(env, path_ptr);
    if (!raw || !env->rom_buf) return 0u;
    const char *rel = raw;
    if (strncmp(rel, "rom:", 4) == 0) rel += 4;
    while (*rel == '/') rel++;
    int fid = nds_fnt_find_file_id(env, rel);
    uint32_t fstart = 0, fsize = 0;
    int ok = 0;
    if (fid >= 0 && rom_fid_bounds(env, (uint32_t)fid, &fstart, &fsize)) {
        pthread_mutex_lock(&g_aud_mtx);
        ok = psz_audio_load_sdat_mem((int)slot, rel, env->rom_buf + fstart, fsize, 0);
        pthread_mutex_unlock(&g_aud_mtx);
    }
    if (ok) LOGI("[audio] SDAT slot %u loaded: %s", slot, rel);
    else    LOGE("[audio] SDAT slot %u FAILED: %s", slot, rel);
    return (u32)ok;
}

void w2c_env_psz_host_snd_select_sdat(struct w2c_env *env, u32 slot) {
    (void)env;
    if (slot < PSZ_AUDIO_MAX_SDATS) {
        pthread_mutex_lock(&g_aud_mtx);
        g_audio.cur_sdat = (int)slot;
        pthread_mutex_unlock(&g_aud_mtx);
    }
}

u32 w2c_env_psz_host_snd_play_seq(struct w2c_env *env, u32 handle, u32 seq_no) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    int ok = psz_audio_start_seq(handle, seq_no);
    pthread_mutex_unlock(&g_aud_mtx);
    return (u32)ok;
}

u32 w2c_env_psz_host_snd_play_seqarc(struct w2c_env *env, u32 handle, u32 arc_no, u32 idx) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    int ok = psz_audio_start_seqarc(handle, arc_no, idx);
    pthread_mutex_unlock(&g_aud_mtx);
    return (u32)ok;
}

u32 w2c_env_psz_host_snd_play_strm(struct w2c_env *env, u32 handle, u32 strm_no, u32 start_pos) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    int ok = psz_audio_start_strm(handle, strm_no, start_pos);
    pthread_mutex_unlock(&g_aud_mtx);
    return (u32)ok;
}

void w2c_env_psz_host_snd_stop(struct w2c_env *env, u32 handle, u32 fade_frames) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    psz_audio_stop_handle(handle, (int)fade_frames);
    pthread_mutex_unlock(&g_aud_mtx);
}

void w2c_env_psz_host_snd_stop_all(struct w2c_env *env, u32 fade_frames) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    psz_audio_stop_all((int)fade_frames);
    pthread_mutex_unlock(&g_aud_mtx);
}

void w2c_env_psz_host_snd_set_vol(struct w2c_env *env, u32 handle, u32 vol, u32 fade_frames) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    if ((int)fade_frames > 0) psz_audio_move_vol(handle, (int)vol, (int)fade_frames);
    else                      psz_audio_set_vol(handle, (int)vol);
    pthread_mutex_unlock(&g_aud_mtx);
}

void w2c_env_psz_host_snd_set_pan(struct w2c_env *env, u32 handle, u32 track_mask, u32 pan) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    psz_audio_set_pan(handle, track_mask, (int)pan);
    pthread_mutex_unlock(&g_aud_mtx);
}

void w2c_env_psz_host_snd_set_master_vol(struct w2c_env *env, u32 vol) {
    (void)env;
    int v = (int)vol;
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    pthread_mutex_lock(&g_aud_mtx);
    g_audio.master_vol = (float)v / 127.0f;
    pthread_mutex_unlock(&g_aud_mtx);
}

u32 w2c_env_psz_host_snd_is_active(struct w2c_env *env, u32 handle) {
    (void)env;
    pthread_mutex_lock(&g_aud_mtx);
    int act = psz_audio_is_active(handle);
    pthread_mutex_unlock(&g_aud_mtx);
    return (u32)act;
}

u32 w2c_env_psz_host_snd_var(struct w2c_env *env, u32 handle, u32 var_no, u32 write_flag, u32 val) {
    (void)env;
    int16_t res = 0;
    pthread_mutex_lock(&g_aud_mtx);
    if (write_flag) psz_audio_write_var(handle, (int)var_no, (int16_t)val);
    else            res = psz_audio_read_var(handle, (int)var_no);
    pthread_mutex_unlock(&g_aud_mtx);
    return (u32)(int32_t)res;
}

u32 w2c_env_psz_host_fps_mode(struct w2c_env *env) {
    return (env && env->fps_mode == 60) ? 60u : 30u;
}

static uint8_t *and_rom_read_file(void *ctx, const char *rel_path, size_t *out_len) {
    struct w2c_env *env = (struct w2c_env *)ctx;
    if (out_len) *out_len = 0;
    if (!env || !env->rom_buf || !rel_path) return NULL;
    int fid = nds_fnt_find_file_id(env, rel_path);
    if (fid < 0) return NULL;
    uint32_t fs = 0, fsz = 0;
    if (!rom_fid_bounds(env, (uint32_t)fid, &fs, &fsz) || fsz == 0) return NULL;
    uint8_t *buf = (uint8_t *)malloc(fsz);
    if (!buf) return NULL;
    memcpy(buf, env->rom_buf + fs, fsz);
    if (out_len) *out_len = fsz;
    return buf;
}

static void and_free_rom_art(struct w2c_env *env) {
    if (!env) return;
    free(env->menu_icons_argb); env->menu_icons_argb = NULL;
    env->menu_icons_w = env->menu_icons_h = 0;
    for (int i = 0; i < 2; i++) {
        free(env->act_icons_argb[i]); env->act_icons_argb[i] = NULL;
        env->act_icons_w[i] = env->act_icons_h[i] = 0;
    }
    for (int i = 0; i < 3; i++) {
        free(env->race_art_argb[i]); env->race_art_argb[i] = NULL;
    }
    env->race_art_ready = 0;
    env->class_art_valid = 0;
}

/* ---- JNI Entry Points ---- */
JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeInit(JNIEnv *jenv, jobject thiz, jstring jRomPath, jstring jSavePath) {
    (void)thiz;
    if (g_game) {
        pthread_mutex_lock(&g_aud_mtx);
        g_booted = 0;
        psz_audio_shutdown_state();
        pthread_mutex_unlock(&g_aud_mtx);
        wasm2c_psz__game_free(g_game);
        free(g_game);
        g_game = NULL;
    }
    and_free_rom_art(&g_env);
    free(g_env.rom_buf);
    memset(&g_env, 0, sizeof(g_env));
    g_booted = 0;

    const char *romPath = (*jenv)->GetStringUTFChars(jenv, jRomPath, NULL);
    const char *savePath = (*jenv)->GetStringUTFChars(jenv, jSavePath, NULL);
    snprintf(g_env.save_path, sizeof(g_env.save_path), "%s", savePath ? savePath : "psz_save.sav");

    FILE *f = fopen(romPath, "rb");
    (*jenv)->ReleaseStringUTFChars(jenv, jRomPath, romPath);
    (*jenv)->ReleaseStringUTFChars(jenv, jSavePath, savePath);
    if (!f) return -1;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0x100000) { fclose(f); return -2; }
    g_env.rom_buf = (uint8_t *)malloc((size_t)sz);
    if (!g_env.rom_buf) { fclose(f); return -3; }
    if (fread(g_env.rom_buf, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); free(g_env.rom_buf); g_env.rom_buf = NULL; return -4; }
    fclose(f);
    g_env.rom_size = (size_t)sz;
    if (memcmp(g_env.rom_buf + 0x0c, "C24E", 4) != 0) { free(g_env.rom_buf); g_env.rom_buf = NULL; return -5; }

    g_env.cur_keyinput = 0x03ffu;
    g_env.cur_keyxy = 0x2c00u;
    g_env.fps_mode = 60; /* Default 60 FPS 3D midpoint interpolation */
    g_env.res_scale = 2; /* Default 2x HD 3D resolution on Android */
    g_env.base_w = GX_WIDE_W;
    g_env.single_mode = 1;
    g_env.single_swapped = 0;
    g_env.swap_lcd = 1;
    g_env.t0_ns = now_ns();

    if (!wasm_rt_is_initialized()) wasm_rt_init();
    gx_init();
    psz_gpu_init_backend(g_env.gpu_backend, 0);
    LOGI("Android 3D Renderer initialized: requested=%s -> active=%s",
         psz_gpu_id_to_ini(g_env.gpu_backend), psz_gpu_active_tag());
    gx_set_viewport_mode(g_env.res_scale, g_env.base_w);
    g_game = (w2c_psz__game *)calloc(1, sizeof(w2c_psz__game));
    g_env.game = g_game;
    wasm2c_psz__game_instantiate(g_game, &g_env);
    wasm_rt_memory_t *m = w2c_psz__game_memory(g_game);

    uint32_t arm9_off  = rd32(g_env.rom_buf, 0x20);
    uint32_t arm9_ram  = rd32(g_env.rom_buf, 0x28);
    uint32_t arm9_size = rd32(g_env.rom_buf, 0x2c);
    g_env.fnt_off      = rd32(g_env.rom_buf, 0x40);
    g_env.fnt_sz       = rd32(g_env.rom_buf, 0x44);
    g_env.fat_off      = rd32(g_env.rom_buf, 0x48);
    g_env.fat_sz       = rd32(g_env.rom_buf, 0x4c);
    uint32_t ov9_off   = rd32(g_env.rom_buf, 0x50);
    uint32_t ov9_sz    = rd32(g_env.rom_buf, 0x54);
    uint32_t num_ov    = ov9_sz / 32u;

    memcpy(m->data + DS_HEADER_BASE, g_env.rom_buf, 0x170);

    u32 a0_ptr = w2c_psz__game_psz_port_arena_ptr(g_game, 0);
    g_env.arm9_ptr = a0_ptr;
    u32 a0_rsz = w2c_psz__game_psz_port_arena_rom_size(g_game, 0);
    u32 a0_tsz = w2c_psz__game_psz_port_arena_total_size(g_game, 0);
    memset(m->data + a0_ptr, 0, a0_tsz);
    const uint8_t *raw_arm9 = g_env.rom_buf + arm9_off;
    uint32_t comp_end = 0;
    for (uint32_t k = 0x20; k + 0x20 < arm9_size && k < 0x4000; k += 4) {
        if (rd32(raw_arm9, k) == 0xdec00621u) { comp_end = rd32(raw_arm9, k - 0x10); break; }
    }
    size_t dec_len = arm9_size;
    uint8_t *dec_arm9 = NULL;
    if (comp_end > arm9_ram) {
        size_t clen = ((comp_end - arm9_ram) <= arm9_size) ? (size_t)(comp_end - arm9_ram) : (size_t)arm9_size;
        dec_arm9 = blz_decompress(raw_arm9, clen, &dec_len);
    } else {
        dec_arm9 = (uint8_t *)malloc(arm9_size);
        if (dec_arm9) memcpy(dec_arm9, raw_arm9, arm9_size);
    }
    if (!dec_arm9 || dec_len < a0_rsz || a0_rsz > a0_tsz) { free(dec_arm9); return -6; }
    memcpy(m->data + a0_ptr, dec_arm9, a0_rsz);
    free(dec_arm9);
    w2c_psz__game_psz_port_set_arena_meta(g_game, 0u, a0_rsz, a0_tsz - a0_rsz, 0u, 0u);

    u32 count = w2c_psz__game_psz_port_arena_count(g_game);
    for (uint32_t i = 0; i < num_ov && (i + 1u) < count; i++) {
        uint32_t oid    = rd32(g_env.rom_buf, ov9_off + i * 32u + 0);
        uint32_t rsz    = rd32(g_env.rom_buf, ov9_off + i * 32u + 8);
        uint32_t bsz    = rd32(g_env.rom_buf, ov9_off + i * 32u + 12);
        uint32_t ctor_s = rd32(g_env.rom_buf, ov9_off + i * 32u + 16);
        uint32_t ctor_e = rd32(g_env.rom_buf, ov9_off + i * 32u + 20);
        uint32_t fid    = rd32(g_env.rom_buf, ov9_off + i * 32u + 24);
        uint32_t flags  = rd32(g_env.rom_buf, ov9_off + i * 32u + 28);
        if (oid + 1u >= count) continue;
        u32 ptr = w2c_psz__game_psz_port_arena_ptr(g_game, oid + 1u);
        u32 tsz = w2c_psz__game_psz_port_arena_total_size(g_game, oid + 1u);
        if ((uint64_t)rsz + bsz > tsz) return -7;
        memset(m->data + ptr, 0, tsz);
        uint32_t fo = 0, raw_len = 0;
        if (!rom_fid_bounds(&g_env, fid, &fo, &raw_len)) return -8;
        const uint8_t *raw_ov = g_env.rom_buf + fo;
        if (flags & 0x01000000u) {
            uint32_t csz = flags & 0x00ffffffu;
            size_t dlen = 0;
            uint8_t *dec = blz_decompress(raw_ov, csz <= raw_len ? csz : raw_len, &dlen);
            if (!dec || dlen < rsz) { free(dec); return -9; }
            memcpy(m->data + ptr, dec, rsz);
            free(dec);
        } else {
            memcpy(m->data + ptr, raw_ov, rsz <= raw_len ? rsz : raw_len);
        }
        w2c_psz__game_psz_port_set_arena_meta(g_game, oid + 1u, rsz, bsz, ctor_s, ctor_e);
    }

    m->data[DS_IO_BASE + 0x304 + 0] = 0x0f;
    m->data[DS_IO_BASE + 0x304 + 1] = 0x82;
    m->data[DS_KEYINPUT_ADDR + 0] = 0xff;
    m->data[DS_KEYINPUT_ADDR + 1] = 0x03;
    m->data[DS_KEYXY_ADDR + 0] = 0x00;
    m->data[DS_KEYXY_ADDR + 1] = 0x2c;

    net_jni_bind(jenv);
    g_step_jenv = jenv;
    u32 patched = w2c_psz__game_psz_port_apply_relocs(g_game);
    psz_ds_update_entropy(m->data, (uint64_t)time(NULL), now_ns() / 1000ULL, 0u, 1);
    LOGI("Android runtime relocator patched %u pointers; booting PSZ...", patched);
    u32 ok = w2c_psz__game_psz_boot_init(g_game);
    g_step_jenv = NULL;
    g_booted = (ok == 1u);
    return g_booted ? 0 : -10;
}

static void copy_bitmap_checked(JNIEnv *jenv, jobject bmp, const uint32_t *src, uint32_t w, uint32_t h) {
    if (!bmp || !src) return;
    AndroidBitmapInfo info;
    if (AndroidBitmap_getInfo(jenv, bmp, &info) != ANDROID_BITMAP_RESULT_SUCCESS) return;
    if (info.width != w || info.height != h) return;
    void *pix = NULL;
    if (AndroidBitmap_lockPixels(jenv, bmp, &pix) == ANDROID_BITMAP_RESULT_SUCCESS) {
        memcpy(pix, src, (size_t)w * (size_t)h * sizeof(uint32_t));
        AndroidBitmap_unlockPixels(jenv, bmp);
    }
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetScale(JNIEnv *jenv, jobject thiz, jint scale) {
    (void)jenv; (void)thiz;
    if (scale < 1) scale = 1;
    if (scale > GX_MAX_SCALE) scale = GX_MAX_SCALE;
    g_env.res_scale = (int)scale;
    gx_set_viewport_mode((int)scale, g_env.base_w);
    g_gpu.front_dirty = 1;
    g_gpu.vp_cache_valid = 0;
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetBaseWidth(JNIEnv *jenv, jobject thiz, jint baseW) {
    (void)jenv; (void)thiz;
    g_env.base_w = gx_clamp_base_w((int)baseW);
    gx_set_viewport_mode(g_env.res_scale, g_env.base_w);
    g_gpu.front_dirty = 1;
    g_gpu.vp_cache_valid = 0;
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetWidescreen(JNIEnv *jenv, jobject thiz, jint ws) {
    (void)jenv; (void)thiz;
    g_env.base_w = ws ? GX_WIDE_W : DS_W;
    gx_set_viewport_mode(g_env.res_scale, g_env.base_w);
    g_gpu.front_dirty = 1;
    g_gpu.vp_cache_valid = 0;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetRenderer(JNIEnv *jenv, jobject thiz, jint backendId) {
    (void)jenv; (void)thiz;
    /* Avoid redundant eglTerminate + eglInitialize on startup (Mali EGL driver hazard, #86) */
    if ((int)backendId == g_gpu.requested_id && (g_gpu.ops != NULL || (int)backendId == PSZ_GPU_SOFTWARE)) {
        g_env.gpu_backend = (int)backendId;
        return (jint)g_gpu.active_id;
    }
    g_env.gpu_backend = (int)backendId;
    int active = psz_gpu_init_backend(g_env.gpu_backend, 0);
    LOGI("Android 3D Renderer switched: requested=%s -> active=%s",
         psz_gpu_id_to_ini(g_env.gpu_backend), psz_gpu_active_tag());
    return (jint)active;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetActiveRenderer(JNIEnv *jenv, jobject thiz) {
    (void)jenv; (void)thiz;
    return (jint)g_gpu.active_id;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetSwapLcd(JNIEnv *jenv, jobject thiz) {
    (void)jenv; (void)thiz;
    return (jint)g_env.swap_lcd;
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetSingleMode(JNIEnv *jenv, jobject thiz, jint singleMode, jint singleSwapped) {
    (void)jenv; (void)thiz;
    g_env.single_mode = singleMode ? 1 : 0;
    g_env.single_swapped = singleSwapped ? 1 : 0;
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetFpsMode(JNIEnv *jenv, jobject thiz, jint fps) {
    (void)jenv; (void)thiz;
    g_env.fps_mode = (fps >= 60) ? 60 : 30;
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeCopyEng1Alpha(JNIEnv *jenv, jobject thiz, jobject eng1AlphaBmp) {
    (void)thiz;
    if (!g_booted) return;
    const uint32_t *src = (g_env.has_v0 && g_env.vblank_pumped_this_frame >= 2)
        ? g_env.fb_eng1_alpha_v0 : g_env.fb_eng1_alpha;
    copy_bitmap_checked(jenv, eng1AlphaBmp, src, DS_W, DS_H);
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetFrontendUi(JNIEnv *jenv, jobject thiz, jintArray jOutInts, jbyteArray jOutNames) {
    (void)thiz;
    if (!g_booted || !jOutInts || !jOutNames) return 0;
    if ((*jenv)->GetArrayLength(jenv, jOutInts) < 96 || (*jenv)->GetArrayLength(jenv, jOutNames) < 464) return 0;
    const PszFrontendUiState *fe = &g_env.cur_fe;
    jint v[96];
    v[0]  = fe->gs;
    v[1]  = fe->page_id;
    v[2]  = fe->cursor;
    v[3]  = fe->sub_cursor;
    v[4]  = fe->item_count;
    v[5]  = fe->active_slot;
    v[6]  = fe->dressing_room;
    v[7]  = fe->can_input;
    v[8]  = fe->cc_class_id;
    v[9]  = fe->cc_head;
    v[10] = fe->cc_hair_col;
    v[11] = fe->cc_skin;
    v[12] = fe->cc_costume;
    v[13] = fe->cc_voice;
    v[14] = fe->cc_mag_col;
    v[15] = fe->frame_tick;
    for (int i = 0; i < 3; i++) {
        int b = 16 + i * 5;
        v[b + 0] = fe->slots[i].occupied;
        v[b + 1] = fe->slots[i].class_id;
        v[b + 2] = fe->slots[i].level;
        v[b + 3] = fe->slots[i].playtime_sec;
        v[b + 4] = fe->slots[i].meseta;
    }
    v[31] = fe->hud_id;
    v[32] = fe->play_lv;
    v[33] = fe->play_hp;
    v[34] = fe->play_max_hp;
    v[35] = fe->play_pp;
    v[36] = fe->play_max_pp;
    v[37] = fe->play_pb;
    v[38] = fe->play_meseta;
    v[39] = fe->play_exp;
    v[40] = fe->play_next_exp;
    v[41] = fe->play_atp;
    v[42] = fe->play_dfp;
    v[43] = fe->play_mst;
    v[44] = fe->play_evp;
    v[45] = fe->play_ata;
    v[46] = fe->pal_page;
    for (int i = 0; i < 6; i++) v[47 + i] = fe->pal_slots[i];
    for (int i = 0; i < 3; i++) v[53 + i] = fe->pal_states[i];
    v[56] = fe->sm_state;
    v[57] = fe->sm_cursor;
    v[58] = fe->sm_sub_cursor;
    v[59] = fe->sm_count;
    for (int i = 0; i < 9; i++) v[60 + i] = fe->sm_ids[i];
    for (int i = 0; i < 9; i++) v[69 + i] = fe->sm_enabled[i];
    v[78] = fe->target_active;
    v[79] = fe->target_mode;
    v[80] = fe->target_attr;
    v[81] = fe->target_extra;
    v[82] = fe->party_count;
    for (int i = 0; i < 3; i++) {
        int b = 83 + i * 4;
        v[b + 0] = fe->party[i].hp;
        v[b + 1] = fe->party[i].max_hp;
        v[b + 2] = fe->party[i].flags;
        v[b + 3] = fe->party[i].status;
    }
    v[95] = fe->save_page;
    (*jenv)->SetIntArrayRegion(jenv, jOutInts, 0, 96, v);

    jbyte names[464];
    memcpy(names +   0, fe->cc_name, 16);
    memcpy(names +  16, fe->slots[0].name, 16);
    memcpy(names +  32, fe->slots[1].name, 16);
    memcpy(names +  48, fe->slots[2].name, 16);
    memcpy(names +  64, fe->target_name, 32);
    memcpy(names +  96, fe->target_desc, 64);
    memcpy(names + 160, fe->party[0].name, 16);
    memcpy(names + 176, fe->party[1].name, 16);
    memcpy(names + 192, fe->party[2].name, 16);
    memcpy(names + 208, fe->msg_text, 256);
    (*jenv)->SetByteArrayRegion(jenv, jOutNames, 0, 464, names);
    return 1;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetShopUi(JNIEnv *jenv, jobject thiz, jbyteArray jOut) {
    (void)thiz;
    if (!g_booted || !g_env.cur_shop.active || !jOut) return 0;
    jsize n = (*jenv)->GetArrayLength(jenv, jOut);
    if (n < (jsize)sizeof(PszShopUiState)) return 0;
    (*jenv)->SetByteArrayRegion(jenv, jOut, 0, (jsize)sizeof(PszShopUiState), (const jbyte *)&g_env.cur_shop);
    return g_env.cur_shop.view_mode;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetSubmenuUi(JNIEnv *jenv, jobject thiz, jbyteArray jOut) {
    (void)thiz;
    if (!g_booted || !g_env.cur_sub.active || !jOut) return 0;
    jsize n = (*jenv)->GetArrayLength(jenv, jOut);
    if (n < (jsize)sizeof(PszSubmenuUiState)) return 0;
    (*jenv)->SetByteArrayRegion(jenv, jOut, 0, (jsize)sizeof(PszSubmenuUiState), (const jbyte *)&g_env.cur_sub);
    return 1;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetAllSlots(JNIEnv *jenv, jobject thiz, jintArray jOutInts, jbyteArray jOutNames) {
    (void)thiz;
    if (!g_booted || !g_env.cur_fe.all_slots_valid || !jOutInts || !jOutNames) return 0;
    if ((*jenv)->GetArrayLength(jenv, jOutInts) < 75 || (*jenv)->GetArrayLength(jenv, jOutNames) < 240) return 0;
    jint v[75];
    jbyte names[240];
    for (int i = 0; i < 15; i++) {
        v[i * 5 + 0] = g_env.cur_fe.all_slots[i].occupied;
        v[i * 5 + 1] = g_env.cur_fe.all_slots[i].class_id;
        v[i * 5 + 2] = g_env.cur_fe.all_slots[i].level;
        v[i * 5 + 3] = g_env.cur_fe.all_slots[i].playtime_sec;
        v[i * 5 + 4] = g_env.cur_fe.all_slots[i].meseta;
        memcpy(names + i * 16, g_env.cur_fe.all_slots[i].name, 16);
    }
    (*jenv)->SetIntArrayRegion(jenv, jOutInts, 0, 75, v);
    (*jenv)->SetByteArrayRegion(jenv, jOutNames, 0, 240, names);
    return 1;
}

JNIEXPORT jintArray JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetMenuIconsArgb(JNIEnv *jenv, jobject thiz) {
    (void)thiz;
    if (!g_booted || !g_env.rom_buf) return NULL;
    if (!g_env.menu_icons_argb) {
        g_env.menu_icons_argb = psz_rom_decode_menu_icons(and_rom_read_file, &g_env,
                                                          &g_env.menu_icons_w, &g_env.menu_icons_h);
    }
    if (!g_env.menu_icons_argb || g_env.menu_icons_w <= 0 || g_env.menu_icons_h <= 0) return NULL;
    jsize len = (jsize)(g_env.menu_icons_w * g_env.menu_icons_h);
    jintArray arr = (*jenv)->NewIntArray(jenv, len);
    if (arr) (*jenv)->SetIntArrayRegion(jenv, arr, 0, len, (const jint *)g_env.menu_icons_argb);
    return arr;
}

JNIEXPORT jintArray JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetActIconsArgb(JNIEnv *jenv, jobject thiz, jint bank) {
    (void)thiz;
    if (!g_booted || !g_env.rom_buf || bank < 0 || bank > 1) return NULL;
    if (!g_env.act_icons_argb[bank]) {
        g_env.act_icons_argb[bank] = psz_rom_decode_act_icons(and_rom_read_file, &g_env, (int)bank,
                                                              &g_env.act_icons_w[bank], &g_env.act_icons_h[bank]);
    }
    if (!g_env.act_icons_argb[bank] || g_env.act_icons_w[bank] <= 0 || g_env.act_icons_h[bank] <= 0) return NULL;
    jsize len = (jsize)(g_env.act_icons_w[bank] * g_env.act_icons_h[bank]);
    jintArray arr = (*jenv)->NewIntArray(jenv, len);
    if (arr) (*jenv)->SetIntArrayRegion(jenv, arr, 0, len, (const jint *)g_env.act_icons_argb[bank]);
    return arr;
}

JNIEXPORT jintArray JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetRaceArtArgb(JNIEnv *jenv, jobject thiz, jint race) {
    (void)thiz;
    if (!g_booted || !g_env.rom_buf || race < 0 || race > 2) return NULL;
    if (!g_env.race_art_ready) {
        g_env.race_art_ready = psz_rom_decode_race_art(and_rom_read_file, &g_env, g_env.race_art_argb) ? 1 : -1;
    }
    if (g_env.race_art_ready <= 0 || !g_env.race_art_argb[race]) return NULL;
    jsize len = (jsize)(252 * 116);
    jintArray arr = (*jenv)->NewIntArray(jenv, len);
    if (arr) (*jenv)->SetIntArrayRegion(jenv, arr, 0, len, (const jint *)g_env.race_art_argb[race]);
    return arr;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeCopyClassArtArgb(JNIEnv *jenv, jobject thiz, jintArray jDst) {
    (void)thiz;
    if (!g_booted || !g_env.class_art_valid || !jDst) return 0;
    if ((*jenv)->GetArrayLength(jenv, jDst) < DS_W * 110) return 0;
    (*jenv)->SetIntArrayRegion(jenv, jDst, 0, DS_W * 110, (const jint *)g_env.class_art_argb);
    return 1;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeGetFieldMap(JNIEnv *jenv, jobject thiz, jintArray jOutHdr, jbyteArray jOutRooms) {
    (void)thiz;
    if (!g_booted || !jOutHdr || !jOutRooms) return 0;
    const PszFieldMapState *fm = &g_env.cur_fmap;
    if (!fm->visible) return 0;
    if ((*jenv)->GetArrayLength(jenv, jOutHdr) < 10 || (*jenv)->GetArrayLength(jenv, jOutRooms) < PSZ_MAP_MAX_ROOMS * 8) return 0;
    jint h[10] = {
        fm->visible, fm->is_grid, fm->room_count,
        fm->cur_col, fm->cur_row,
        fm->min_col, fm->max_col, fm->min_row, fm->max_row,
        fm->player_yaw
    };
    (*jenv)->SetIntArrayRegion(jenv, jOutHdr, 0, 10, h);
    int n = fm->room_count;
    if (n < 0) n = 0;
    if (n > PSZ_MAP_MAX_ROOMS) n = PSZ_MAP_MAX_ROOMS;
    if (n > 0) {
        (*jenv)->SetByteArrayRegion(jenv, jOutRooms, 0, n * 8, (const jbyte *)fm->rooms);
    }
    return 1;
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetAnalog(JNIEnv *jenv, jobject thiz, jint lx, jint ly, jint rx) {
    (void)jenv; (void)thiz;
    if (!g_booted || !g_game) return;
    int in_free_roam = 0;
    wasm_rt_memory_t *m = w2c_psz__game_memory(g_game);
    u32 fe_ptr = w2c_psz__game_psz_port_query_frontend_ui(g_game);
    if (fe_ptr && (size_t)fe_ptr + sizeof(PszFrontendUiState) <= m->size) {
        PszFrontendUiState fe;
        int shop_active = 0;
        memcpy(&fe, m->data + fe_ptr, sizeof(fe));
        if (fe.gs == 1) {
            u32 sh_ptr = w2c_psz__game_psz_port_query_shop_ui(g_game);
            if (sh_ptr && (size_t)sh_ptr + sizeof(PszShopUiState) <= m->size) {
                PszShopUiState sh;
                memcpy(&sh, m->data + sh_ptr, sizeof(sh));
                if (sh.active && sh.view_mode > 0) shop_active = 1;
            }
        }
        int h = fe.hud_id;
        int walk_hud = (h <= 0 || h == 1 || h == 3 || h == 4 || h == 5 || h == 6 ||
                        h == 8 || h == 9 || h == 11 || h == 13 || h == 17);
        in_free_roam = (fe.gs == 1 && walk_hud && !g_env.single_swapped && !shop_active);
    }
    if (in_free_roam) {
        w2c_psz__game_psz_port_set_analog(g_game, (u32)lx, (u32)ly, (u32)rx);
    } else {
        w2c_psz__game_psz_port_set_analog(g_game, 0u, 0u, 0u);
    }
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetCameraOpts(JNIEnv *jenv, jobject thiz, jint autoFollow, jint rstickSens) {
    (void)jenv; (void)thiz;
    if (!g_booted || !g_game) return;
    w2c_psz__game_psz_port_set_camera_opts(g_game, (u32)(autoFollow ? 1 : 0), (u32)rstickSens);
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetControlOpts(JNIEnv *jenv, jobject thiz, jint confirmSouth, jint liveMenuWalk) {
    (void)jenv; (void)thiz;
    if (!g_booted || !g_game) return;
    w2c_psz__game_psz_port_set_control_opts(g_game, (u32)(confirmSouth ? 1 : 0), (u32)(liveMenuWalk ? 1 : 0));
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetSavePage(JNIEnv *jenv, jobject thiz, jint page) {
    (void)jenv; (void)thiz;
    if (!g_booted || !g_game) return;
    w2c_psz__game_psz_port_set_save_page(g_game, (u32)page);
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeSetExtraBtns(JNIEnv *jenv, jobject thiz, jint mask) {
    (void)jenv; (void)thiz;
    if (!g_booted || !g_game) return;
    w2c_psz__game_psz_port_set_extra_btns(g_game, (u32)mask);
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeConsumeOptionsRequest(JNIEnv *jenv, jobject thiz) {
    (void)jenv; (void)thiz;
    if (!g_booted || !g_game) return 0;
    return (jint)w2c_psz__game_psz_port_consume_options_request(g_game);
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeStepFrame(
    JNIEnv *jenv, jobject thiz,
    jint keyLo, jint keyXy, jint touchX, jint touchY, jint touchDown,
    jobject eng0Bmp, jobject eng1Bmp
) {
    (void)thiz;
    if (!g_booted || !g_game) return 0;
    g_env.cur_keyinput = (uint16_t)(keyLo & 0x03ffu);
    g_env.cur_keyxy = (uint16_t)(keyXy & 0xffffu);
    g_env.touch_x = (uint16_t)touchX;
    g_env.touch_y = (uint16_t)touchY;
    g_env.touch_down = (uint16_t)(touchDown ? 1u : 0u);
    {
        wasm_rt_memory_t *m = w2c_psz__game_memory(g_env.game);
        m->data[DS_KEYINPUT_ADDR + 0] = (uint8_t)(g_env.cur_keyinput & 0xffu);
        m->data[DS_KEYINPUT_ADDR + 1] = (uint8_t)(g_env.cur_keyinput >> 8);
        m->data[DS_KEYXY_ADDR + 0]    = (uint8_t)(g_env.cur_keyxy & 0xffu);
        m->data[DS_KEYXY_ADDR + 1]    = (uint8_t)(g_env.cur_keyxy >> 8);
    }
    g_env.vblank_pumped_this_frame = 0;
    g_env.has_v0 = 0;
    g_step_jenv = jenv;

    u32 cont = w2c_psz__game_psz_boot_frame(g_game);
    g_step_jenv = NULL;
    if (!g_env.vblank_pumped_this_frame) {
        pump_input_and_render(&g_env);
    }

    int sc = (g_env.res_scale >= 1 && g_env.res_scale <= GX_MAX_SCALE) ? g_env.res_scale : 1;
    uint32_t bw = (uint32_t)gx_clamp_base_w(g_env.base_w);
    const uint32_t *src0 = (g_env.has_v0 && g_env.vblank_pumped_this_frame >= 2) ? g_env.fb_eng0_hd_v0 : g_env.fb_eng0_hd;
    const uint32_t *src1 = (g_env.has_v0 && g_env.vblank_pumped_this_frame >= 2) ? g_env.fb_eng1_v0    : g_env.fb_eng1;
    copy_bitmap_checked(jenv, eng0Bmp, src0, bw * (uint32_t)sc, (uint32_t)(DS_H * sc));
    if (!g_env.single_mode || g_env.single_swapped ||
        (g_env.cur_fe.gs == 1 && (g_env.cur_fe.hud_id == 14 || g_env.cur_fe.hud_id == 15)) ||
        g_env.cur_fe.gs == 4 || g_env.cur_fe.gs == 5 || g_env.cur_fe.gs == 6 ||
        (g_env.cur_fe.gs == 9 && g_env.cur_fe.page_id == 2)) {
        copy_bitmap_checked(jenv, eng1Bmp, src1, DS_W, DS_H);
    }
    if (!cont) return 0;
    return (jint)(g_env.vblank_pumped_this_frame > 0 ? g_env.vblank_pumped_this_frame : 1);
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeCopyMidpoint(JNIEnv *jenv, jobject thiz, jobject eng0Bmp, jobject eng1Bmp) {
    (void)thiz;
    if (!g_booted || !g_env.has_v0 || g_env.vblank_pumped_this_frame < 2) return 0;
    int sc = (g_env.res_scale >= 1 && g_env.res_scale <= GX_MAX_SCALE) ? g_env.res_scale : 1;
    uint32_t bw = (uint32_t)gx_clamp_base_w(g_env.base_w);
    copy_bitmap_checked(jenv, eng0Bmp, g_env.fb_eng0_hd, bw * (uint32_t)sc, (uint32_t)(DS_H * sc));
    if (!g_env.single_mode || g_env.single_swapped ||
        (g_env.cur_fe.gs == 1 && (g_env.cur_fe.hud_id == 14 || g_env.cur_fe.hud_id == 15)) ||
        g_env.cur_fe.gs == 4 || g_env.cur_fe.gs == 5 || g_env.cur_fe.gs == 6 ||
        (g_env.cur_fe.gs == 9 && g_env.cur_fe.page_id == 2)) {
        copy_bitmap_checked(jenv, eng1Bmp, g_env.fb_eng1, DS_W, DS_H);
    }
    return 1;
}

JNIEXPORT jint JNICALL
Java_com_dashgl_psz_MainActivity_nativeAudioMix(JNIEnv *jenv, jobject thiz, jshortArray jOut, jint numFrames) {
    (void)thiz;
    if (!jOut || numFrames <= 0) return 0;
    jsize cap = (*jenv)->GetArrayLength(jenv, jOut);
    if ((jsize)numFrames * 2 > cap) numFrames = cap / 2;
    jshort *buf = (*jenv)->GetShortArrayElements(jenv, jOut, NULL);
    if (!buf) return 0;
    pthread_mutex_lock(&g_aud_mtx);
    if (g_booted && g_audio.inited) {
        psz_audio_mix_s16((int16_t *)buf, (int)numFrames);
    } else {
        memset(buf, 0, (size_t)numFrames * 2u * sizeof(int16_t));
    }
    pthread_mutex_unlock(&g_aud_mtx);
    (*jenv)->ReleaseShortArrayElements(jenv, jOut, buf, 0);
    return numFrames;
}

JNIEXPORT void JNICALL
Java_com_dashgl_psz_MainActivity_nativeShutdown(JNIEnv *jenv, jobject thiz) {
    (void)thiz;
    if (g_net_cls && g_mid_net_disc) {
        (*jenv)->CallStaticVoidMethod(jenv, g_net_cls, g_mid_net_disc);
    }
    pthread_mutex_lock(&g_aud_mtx);
    g_booted = 0;
    psz_audio_shutdown_state();
    pthread_mutex_unlock(&g_aud_mtx);
    psz_gpu_shutdown();
    if (g_game) {
        wasm2c_psz__game_free(g_game);
        free(g_game);
        g_game = NULL;
    }
    and_free_rom_art(&g_env);
    free(g_env.rom_buf);
    g_env.rom_buf = NULL;
}
