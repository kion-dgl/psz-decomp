/* Browser WebAssembly host for Phantasy Star Zero (clean-room BYO-ROM).
 *
 * Runs the full 13,600-function decompiled C/C++ game + 3D GX software renderer
 * + dual-screen 2D compositor directly in any modern browser. Players drag and
 * drop their own legal Phantasy Star 0 (USA).nds ROM (C24E) locally.
 */
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>

#include "wasm-rt.h"
#include "psz_game.h"
#define GX_MAX_SCALE 4
#define PSZ_GX_RUNTIME_HW
static int arca_refresh;
static int arca_current(void);
static u32 link_shape(void);
#define PSZ_ARCA_LINK
#include "psz_gx3d.h"

/* ---- WebGL2 GPU 3D JS Bridge Imports ---- */
__attribute__((import_module("env"), import_name("js_gpu_init")))
extern int32_t js_gpu_init(void);

__attribute__((import_module("env"), import_name("js_gpu_shutdown")))
extern void js_gpu_shutdown(void);

__attribute__((import_module("env"), import_name("js_gpu_upload_tex")))
extern void js_gpu_upload_tex(int32_t slot, int32_t w, int32_t h, uint32_t rgba_ptr,
                              int32_t addr_u, int32_t addr_v);

__attribute__((import_module("env"), import_name("js_gpu_clear_tex")))
extern void js_gpu_clear_tex(void);

__attribute__((import_module("env"), import_name("js_gpu_render")))
extern int32_t js_gpu_render(int32_t w, int32_t h, uint32_t clear_argb,
                             uint32_t verts_ptr, uint32_t vert_cnt,
                             uint32_t batches_ptr, uint32_t batch_cnt,
                             uint32_t out_argb_ptr);

__attribute__((import_module("env"), import_name("js_gpu_composite")))
extern int32_t js_gpu_composite(int32_t slot, int32_t w, int32_t h,
                                int32_t x_off, int32_t scale,
                                int32_t mode, uint32_t backdrop_argb,
                                uint32_t behind_ptr, int32_t has_behind,
                                uint32_t front_ptr, int32_t has_front,
                                int32_t mb_mode, int32_t evy,
                                int32_t flags);

#include "gpu/psz_gpu_types.h"

static int webgl_init(void) { return js_gpu_init() != 0; }
static void webgl_shutdown(void) { js_gpu_shutdown(); }
static void webgl_upload_tex(int slot, int w, int h, const uint32_t *rgba, int addr_u, int addr_v) {
    js_gpu_upload_tex(slot, w, h, (uint32_t)(uintptr_t)rgba, addr_u, addr_v);
}
static void webgl_clear_tex(void) { js_gpu_clear_tex(); }
static int webgl_render(int w, int h, uint32_t clear_argb,
                        const PszGpuVert *verts, uint32_t vert_cnt,
                        const PszGpuBatch *batches, uint32_t batch_cnt,
                        uint32_t *out_argb) {
    return js_gpu_render(w, h, clear_argb,
                         (uint32_t)(uintptr_t)verts, vert_cnt,
                         (uint32_t)(uintptr_t)batches, batch_cnt,
                         (uint32_t)(uintptr_t)out_argb) != 0;
}

const PszGpuOps g_psz_gpu_webgl = {
    PSZ_GPU_WEBGL,
    "WEBGL",
    "WEBGL",
    NULL,
    webgl_init,
    webgl_shutdown,
    webgl_upload_tex,
    webgl_clear_tex,
    webgl_render,
};

#include "psz_gpu_3d.h"
#define PSZ_AUDIO_FREESTANDING
#include "psz_audio.h"
#include "psz_frontend_state.h"
#include "psz_field_map.h"
#include "psz_shop_state.h"
#include "psz_submenu_state.h"
#include "psz_rom_icons.h"

extern void psz_web_scratch_reset(void);

/* ---- JS Host Imports ---- */
__attribute__((import_module("env"), import_name("js_rom_read")))
extern void js_rom_read(uint32_t rom_off, uint32_t dst_ptr, uint32_t len);

__attribute__((import_module("env"), import_name("js_now_ms")))
extern double js_now_ms(void);

__attribute__((import_module("env"), import_name("js_log")))
extern void js_log(uint32_t ptr, uint32_t len);

__attribute__((import_module("env"), import_name("js_save_read")))
extern uint32_t js_save_read(uint32_t off, uint32_t dst_ptr, uint32_t len);

__attribute__((import_module("env"), import_name("js_save_write")))
extern uint32_t js_save_write(uint32_t off, uint32_t src_ptr, uint32_t len);

__attribute__((import_module("env"), import_name("js_net_host")))
extern int32_t js_net_host(uint32_t beacon_ptr, uint32_t beacon_len);

__attribute__((import_module("env"), import_name("js_net_scan")))
extern int32_t js_net_scan(void);

__attribute__((import_module("env"), import_name("js_net_join")))
extern int32_t js_net_join(uint32_t room_idx);

__attribute__((import_module("env"), import_name("js_net_disconnect")))
extern void js_net_disconnect(void);

__attribute__((import_module("env"), import_name("js_net_set_entry")))
extern void js_net_set_entry(uint32_t allow);

__attribute__((import_module("env"), import_name("js_net_send")))
extern int32_t js_net_send(uint32_t buf_ptr, uint32_t len);

__attribute__((import_module("env"), import_name("js_net_poll")))
extern int32_t js_net_poll(uint32_t out_ptr, uint32_t max_len);

/* ---- DS Screen & Memory Map Constants ---- */
#define DS_W 256
#define DS_H 192
#define DS_IO_BASE       0x04000000u
#define DS_PAL_BASE      0x05000000u
#define DS_VRAM_BASE     0x06000000u
#define DS_OAM_BASE      0x07000000u
#define DS_HEADER_BASE   0x027ffe00u
#define DS_KEYXY_ADDR    0x027fffa8u
#define DS_KEYINPUT_ADDR 0x04000130u

#define MAX_FNT_BYTES (512u * 1024u)
#define MAX_FAT_BYTES (256u * 1024u)

static uint8_t  g_fnt_buf[MAX_FNT_BYTES];
static uint8_t  g_fat_buf[MAX_FAT_BYTES];
static uint32_t g_fb_eng0_hd[GX_MAX_W * GX_MAX_H];
static uint32_t g_fb_eng0_hd_v0[GX_MAX_W * GX_MAX_H];
static uint32_t g_fb_eng1_rgba[DS_W * DS_H];
static uint32_t g_fb_eng1_v0_rgba[DS_W * DS_H];
static uint32_t g_fb_eng1_alpha_rgba[DS_W * DS_H];
static uint32_t g_tmp_behind[DS_W * DS_H];
static uint32_t g_tmp_front[DS_W * DS_H];
static int16_t  g_web_audio_buf[4096 * 2];
static uint32_t g_web_fps_mode = 60u;
static uint32_t g_web_want_gpu = 1u;        /* 1 = WebGL GPU 3D (default), 0 = Software CPU */
static uint32_t g_web_res_scale = 2u;       /* Default 2x HD, supports 1..4 */
static uint32_t g_web_base_w = GX_WIDE_W;   /* 256 (4:3), 308 (16:10), 342 (16:9), 448 (21:9), or Fit-to-Device */
static uint32_t g_web_swap_lcd = 1u;        /* 1 = Main 3D on Top screen, 0 = Main 3D on Bottom screen */
static uint32_t g_web_single_mode = 1u;     /* 1 = Single-Screen controlled scene mode, 0 = Dual-Screen */
static uint32_t g_web_single_swapped = 0u;  /* 1 = Tab/R3 full DS sub-screen view */
static uint32_t g_web_arm9_ptr = 0u;
static int32_t  g_web_gamestate = -1;
static int      g_web_gpu_cur_slot = 0;
static uint8_t  g_web_gpu_slot_valid[2] = { 0, 0 };
static int      g_web_gpu_slot_alias1 = 0;
static uint32_t g_studio_gpu_argb[DS_W * DS_H];
static int      g_studio_gpu_starry = -1;
static PszFrontendUiState g_web_frontend_ui;
static PszFieldMapState   g_web_field_map;
static PszShopUiState     g_web_shop_ui;
static PszSubmenuUiState  g_web_submenu_ui;
static uint32_t g_web_class_art_rgba[DS_W * 110];
static uint32_t *g_web_race_art_rgba[3] = { NULL, NULL, NULL };
static int       g_web_race_art_loaded = 0;
static uint32_t *g_web_act_icons_rgba[2] = { NULL, NULL };
static int       g_web_act_icons_w[2] = { 0, 0 };
static int       g_web_act_icons_loaded = 0;
static uint32_t *g_web_menu_icons_rgba = NULL;
static int       g_web_menu_icons_w = 0;
static int       g_web_menu_icons_loaded = 0;
static uint32_t g_web_shop_bg_3d[GX_MAX_W * GX_MAX_H];
static int      g_web_shop_bg_w = 0, g_web_shop_bg_h = 0;

/* Cache SDAT ROM slices in g_aud_pool by NitroFS file_id so re-opening never grows RAM */
#define WEB_MAX_SDAT_CACHE 16
static struct {
    int      fid;
    uint8_t *buf;
    uint32_t sz;
} g_web_sdat_cache[WEB_MAX_SDAT_CACHE];
static int g_web_sdat_cache_cnt = 0;

struct w2c_env {
    w2c_psz__game *game;
    uint32_t rom_size;
    uint32_t fnt_off, fnt_sz;
    uint32_t fat_off, fat_sz;
    uint32_t rom_seek_pos;
    uint64_t frame_count;
    double t0_ms;
    int vblank_pumped_this_frame;
    uint16_t cur_keyinput;
    uint16_t cur_keyxy;
    uint16_t touch_x, touch_y, touch_down;
    int dbg_one_hit;
    int dbg_turbo;
    int dbg_kill_wave;
    int dbg_play_credits;
    char logged_stubs[128][48];
    int logged_stub_count;
};

static w2c_psz__game g_game_inst;
static u32 link_shape(void) { return w2c_psz__game_psz_link_shape(&g_game_inst); }
static int arca_current(void) { return (int)w2c_psz__game_psz_arca_link(&g_game_inst); }
static struct w2c_env g_env;
static int g_booted = 0;

static void web_log_str(const char *s) {
    if (!s) return;
    js_log((uint32_t)(uintptr_t)s, (uint32_t)strlen(s));
}

void psz_log_call_indirect_fail(unsigned int idx, unsigned int table_size) {
    (void)idx;
    (void)table_size;
    web_log_str("[CALL_INDIRECT FAIL]");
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

static uint64_t ds_ticks(struct w2c_env *env) {
    double elapsed_ms = js_now_ms() - env->t0_ms;
    if (elapsed_ms < 0.0) elapsed_ms = 0.0;
    /* DS OS_GetTick runs at 523,655.97 Hz */
    return (uint64_t)(elapsed_ms * 523.65597);
}

/* ---- BLZ Decompressor ---- */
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

static inline int to_lower_ascii(int c) {
    return (c >= 'A' && c <= 'Z') ? (c + ('a' - 'A')) : c;
}

static int nds_ci_eq(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (to_lower_ascii((unsigned char)a[i]) != to_lower_ascii((unsigned char)b[i])) return 0;
    }
    return 1;
}

static int nds_fnt_find_file_id(const struct w2c_env *env, const char *rel) {
    if (env->fnt_sz < 8) return -1;
    while (*rel == '/') rel++;
    uint16_t dir_id = 0xf000u;
    const uint8_t *fnt = g_fnt_buf;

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

/* ---- DS 2D + 3D GX Compositor (matches host_mac.c) ---- */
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
        int obj_prio = (a2 >> 10) & 3;
        if (obj_prio != prio) continue;

        int affine = (a0 >> 8) & 1;
        int dbl_or_dis = (a0 >> 9) & 1;
        if (!affine && dbl_or_dis) continue;
        int mode = (a0 >> 10) & 3;
        if (mode == 2 || mode == 3) continue;

        int shape = (a0 >> 14) & 3;
        int size  = (a1 >> 14) & 3;
        if (shape >= 3) continue;
        int w = kObjW[shape][size];
        int h = kObjH[shape][size];
        int bw = (affine && dbl_or_dis) ? (w * 2) : w;
        int bh = (affine && dbl_or_dis) ? (h * 2) : h;

        int oy = (int)(a0 & 0xffu);
        if (oy >= 192) oy -= 256;
        int ox = (int)(a1 & 0x1ffu);
        if (ox >= 256) ox -= 512;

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
            int sy = oy + dy;
            if (sy < 0 || sy >= DS_H) continue;
            for (int dx = 0; dx < bw; dx++) {
                int sx = ox + dx;
                if (sx < 0 || sx >= DS_W) continue;
                int tx_p, ty_p;
                if (affine) {
                    int rx = dx - (bw >> 1);
                    int ry = dy - (bh >> 1);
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
                    if (obj_1d) {
                        addr = obj_vram + tile0 * tile_step + (uint32_t)(ty * tiles_per_row + tx) * 64u + (uint32_t)py * 8u + (uint32_t)px;
                    } else {
                        uint32_t t = (tile0 & ~1u) + (uint32_t)ty * 32u + (uint32_t)tx * 2u;
                        addr = obj_vram + t * 32u + (uint32_t)py * 8u + (uint32_t)px;
                    }
                    uint32_t cidx = mem[addr];
                    if (cidx == 0) continue;
                    uint16_t col = obj_ext_base
                        ? rd16(mem, obj_ext_base + (pbank * 256u + cidx) * 2u)
                        : rd16(mem, obj_pal + cidx * 2u);
                    out[sy * DS_W + sx] = rgb555_to_argb8888(col);
                } else {
                    if (obj_1d) {
                        addr = obj_vram + tile0 * tile_step + (uint32_t)(ty * tiles_per_row + tx) * 32u + (uint32_t)py * 4u + (uint32_t)(px >> 1);
                    } else {
                        uint32_t t = tile0 + (uint32_t)ty * 32u + (uint32_t)tx;
                        addr = obj_vram + t * 32u + (uint32_t)py * 4u + (uint32_t)(px >> 1);
                    }
                    uint8_t b = mem[addr];
                    uint32_t cidx = (px & 1) ? (b >> 4) : (b & 0xfu);
                    if (cidx == 0) continue;
                    out[sy * DS_W + sx] = rgb555_to_argb8888(rd16(mem, obj_pal + (pbank * 16u + cidx) * 2u));
                }
            }
        }
    }
}

static inline uint32_t web_composite_3d_over_bg(uint32_t px3, uint32_t bg, int premul) {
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
                                    uint32_t bg_mask, int with_oam, int opaque_backdrop,
                                    uint32_t max_white_evy) {
    uint32_t io = DS_IO_BASE + (eng ? 0x1000u : 0x0000u);
    uint32_t pal = DS_PAL_BASE + (eng ? 0x0400u : 0x0000u);
    uint32_t bg_vram_base = eng ? 0x06200000u : 0x06000000u;
    uint32_t dispcnt = rd32(mem, io + 0x00);
    uint32_t disp_mode = (dispcnt >> 16) & 3u;
    uint32_t ext_pltt_en = (dispcnt >> 30) & 1u;
    uint16_t master_bright = rd16(mem, io + 0x6c);

    uint32_t backdrop = 0u;
    if (opaque_backdrop) {
        backdrop = rgb555_to_argb8888(rd16(mem, pal));
        if (disp_mode == 0) backdrop = 0xff101420u;
    }
    for (int i = 0; i < DS_W * DS_H; i++) out[i] = backdrop;

    if (eng == 0 && disp_mode == 2) {
        if (opaque_backdrop) {
            uint32_t bank = (dispcnt >> 18) & 3u;
            uint32_t vbase = 0x06800000u + bank * 0x20000u;
            for (int i = 0; i < DS_W * DS_H; i++) {
                out[i] = rgb555_to_argb8888(rd16(mem, vbase + (uint32_t)i * 2u));
            }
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
                                out[idx] = web_composite_3d_over_bg(px3, (out[idx] >> 24) == 0u ? 0xff000000u : out[idx], premul);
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
                    uint32_t ty = sy >> 3;
                    uint32_t py = sy & 7u;
                    for (int x = 0; x < DS_W; x++) {
                        uint32_t sx = ((uint32_t)x + hofs) & w_mask;
                        uint32_t tx = sx >> 3;
                        uint32_t px = sx & 7u;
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
            if (with_oam && (dispcnt & (1u << 12))) {
                render_ds_oam_prio(mem, eng, dispcnt, prio, out);
            }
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
            if (mb_mode == 1) {
                r += ((255u - r) * evy) >> 4;
                g += ((255u - g) * evy) >> 4;
                b += ((255u - b) * evy) >> 4;
            } else {
                r -= (r * evy) >> 4;
                g -= (g * evy) >> 4;
                b -= (b * evy) >> 4;
            }
            out[i] = 0xff000000u | (r << 16) | (g << 8) | b;
        }
    }

    /* Swizzle ARGB -> RGBA for zero-copy HTML5 Canvas ImageData */
    for (int i = 0; i < DS_W * DS_H; i++) {
        out[i] = argb_to_rgba(out[i]);
    }
}

static void render_ds_screen_ex(const uint8_t *mem, int eng, uint32_t *out, uint32_t max_white_evy) {
    render_ds_screen_layers(mem, eng, out, 0x0fu, 1, 1, max_white_evy);
}

static void render_ds_screen(const uint8_t *mem, int eng, uint32_t *out) {
    render_ds_screen_ex(mem, eng, out, 16u);
}

/* Composite Main Engine (eng 0) at native HD 3D scale (base_w*S x 192*S, 4:3..21:9)
 * with controlled Single-Screen scenes (Splash/Title/3D Studio/Race Art) & anti-magenta wing clamping,
 * swizzled to RGBA8888 for zero-copy HTML5 Canvas ImageData. */
static uint32_t g_studio_cache_argb[GX_MAX_W * GX_MAX_H];
static uint32_t g_studio_cache_rgba[GX_MAX_W * GX_MAX_H];
static int g_studio_cache_w = 0, g_studio_cache_h = 0, g_studio_cache_starry = -1;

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

static void ensure_studio_gpu_cache(int starry) {
    if (g_studio_gpu_starry == starry) return;
    for (int y = 0; y < DS_H; y++) {
        uint32_t *dst = g_studio_gpu_argb + y * DS_W;
        for (int x = 0; x < DS_W; x++) {
            dst[x] = psz_studio_bg_pixel(x, y, DS_W, DS_H, starry);
        }
    }
    g_studio_gpu_starry = starry;
}

static void render_ds_eng0_hd(const uint8_t *mem, uint32_t *out_hd, int scale, int base_w, int scene_mode) {
    int gpu_slot = g_web_gpu_cur_slot & 1;
    g_web_gpu_slot_valid[gpu_slot] = 0;
    base_w = gx_clamp_base_w(base_w);
    if (!g_gx.hw_enabled && scale <= 1 && base_w == DS_W && scene_mode == PSZ_SCENE_NORMAL) {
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
        if (g_gx.hw_enabled) {
            ensure_studio_gpu_cache(starry);
            int gflags = (has_3d ? 16 : 0) | (cover_title ? 8 : 0) | (starry ? 4 : 0);
            if (js_gpu_composite(gpu_slot, hd_w, hd_h, x_off, scale, 2, 0xff0a1020u,
                                 (uint32_t)(uintptr_t)g_studio_gpu_argb, 1, 0u, 0,
                                 (int32_t)mb_mode, (int32_t)use_evy, gflags)) {
                g_web_gpu_slot_valid[gpu_slot] = 1;
                return;
            }
        }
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
                        p = web_composite_3d_over_bg(px3, p, premul);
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
        /* Unified Seamless Single-Screen City Shop / Facility (GS 8):
         * Separate DS PPU hardware layers (BG3 vs BG0..2 + OAM) on BOTH engines so every
         * native PSZ panel floats seamlessly on one screen with ZERO PiP and ZERO overlap:
         *   - Full-bleed BG: eng1 BG3 ONLY (pure Shopkeeper Portrait + Stall, no overlaid boxes)
         *   - Center (30..79.5% X): eng0 BG0..2 + OAM cutout (Shop Header, Buy/Sell, Item List, Qty, Meseta, Prompt)
         *   - Bottom-Left (1..29.2% X, 70..97.5% Y): eng1 fg Item Description card (auto-hidden when empty)
         *   - Right (80.5..99% X, 11..81% Y): eng1 fg L/R Stats, Capacity & Rarity card (auto-hidden when empty) */
        static uint32_t g_tmp_shop_fg[DS_W * DS_H];
        static uint32_t g_tmp_shop_e0full[DS_W * DS_H];
        static uint8_t  g_tmp_shop_sky[DS_W * DS_H];
        static uint16_t g_tmp_shop_q[DS_W * DS_H];
        if (g_web_shop_ui.active && g_web_shop_ui.view_mode > 0) {
            /* Native psz-godot ShopColumns mode (1=Root, 2=List+Detail, 3=Transition):
             * Render the captured 4x HD 3D Dairon City scene directly on the WebGL GPU! */
            if (g_gx.hw_enabled &&
                js_gpu_composite(gpu_slot, hd_w, hd_h, x_off, scale, 4, 0xff0a1020u,
                                 0u, 0, 0u, 0, 0, 0, 0)) {
                g_web_gpu_slot_valid[gpu_slot] = 1;
                return;
            }
            render_ds_screen_layers(mem, 1, g_tmp_front, 0x08u, 0, 1, 4u);
            psz_compose_shop_3d_hd(out_hd, hd_w, hd_h,
                                   g_web_shop_bg_w > 0 ? g_web_shop_bg_3d : NULL,
                                   g_web_shop_bg_w, g_web_shop_bg_h,
                                   g_tmp_front, NULL, NULL, 0, 1, 1);
            return;
        }
        render_ds_screen_layers(mem, 1, g_tmp_front,       0x08u, 0, 1, 4u); /* eng1 BG3 fallback */
        render_ds_screen_layers(mem, 1, g_tmp_shop_fg,     0x07u, 1, 0, 4u); /* eng1 fg  = Description + Stats/Capacity */
        render_ds_screen_layers(mem, 0, g_tmp_behind,      0x07u, 1, 0, 4u); /* eng0 fg  = text, icons, OAM buttons */
        render_ds_screen_ex    (mem, 0, g_tmp_shop_e0full,              4u); /* eng0 full (includes BG3 window frames) */

        /* Extract seamless transparent cutout of eng0 Shop Menu:
         * ov012 draws the snowy sky AND the crisp dark-bordered window panels on eng0 BG3.
         * Flood-fill from the outer perimeter of y=26..170 stopping at dark window borders,
         * foreground OAM/text, and the Buy/Sell white pill so ONLY the snowy wallpaper is keyed out! */
        memset(g_tmp_shop_sky, 0, sizeof(g_tmp_shop_sky));
        {
            int qh = 0, qt = 0;
            /* Seed perimeter of middle zone y=26..170 */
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
                /* Check whether current pixel is actually a barrier (if seeded on border) */
                uint32_t fg = g_tmp_behind[idx];
                uint32_t p  = g_tmp_shop_e0full[idx]; /* RGBA */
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
                    uint32_t nfg = g_tmp_behind[ni];
                    if ((nfg >> 24) != 0u) continue;
                    uint32_t np = g_tmp_shop_e0full[ni];
                    int nr = (int)(np & 0xffu), ng = (int)((np >> 8) & 0xffu), nb = (int)((np >> 16) & 0xffu);
                    if (nr < 142 && ng < 142 && nb < 142) continue;
                    if (ny >= 27 && ny <= 47 && nx >= 6 && nx <= 140 && nr >= 220 && (nb - nr) <= 32) continue;
                    g_tmp_shop_sky[ni] = 1;
                    g_tmp_shop_q[qt++] = (uint16_t)ni;
                }
            }
            /* Also trim the snowy sky margin around the notched Bottom Prompt Pill (y=171..191) */
            for (int y = 171; y < DS_H; y++) {
                for (int x = 0; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if ((g_tmp_behind[idx] >> 24) != 0u) continue;
                    int outside = (x < 10 || x > 245 || y > 190);
                    if (!outside) {
                        int dxl = x - 10, dxr = 245 - x, dyt = y - 171, dyb = 190 - y;
                        if ((dxl + dyt < 4) || (dxr + dyt < 4) || (dxl + dyb < 4) || (dxr + dyb < 4)) outside = 1;
                    }
                    if (outside) g_tmp_shop_sky[idx] = 1;
                }
            }
            /* Trim top-right open sky notch above the angled dark bevel on the header bar (y=0..16, x>156) */
            for (int y = 0; y < 17; y++) {
                for (int x = 156; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if ((g_tmp_behind[idx] >> 24) != 0u) continue;
                    uint32_t p = g_tmp_shop_e0full[idx];
                    int r = (int)(p & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)((p >> 16) & 0xffu);
                    if (r >= 175 && g >= 195 && b >= 215) g_tmp_shop_sky[idx] = 1;
                }
            }
            /* Compose final eng0 transparent cutout into g_tmp_behind */
            for (int i = 0; i < DS_W * DS_H; i++) {
                g_tmp_behind[i] = g_tmp_shop_sky[i] ? 0u : g_tmp_shop_e0full[i];
            }
        }

        /* Fallback facilities (Guild Counter / Password Machine / Title Collector):
         * Float the translucent glass DS menu over the captured 3D Dairon City / Guild Hall scene! */
        if (g_gx.hw_enabled && scene_mode != PSZ_SCENE_QUEST_COUNTER &&
            js_gpu_composite(gpu_slot, hd_w, hd_h, x_off, scale, 5, 0xff0a1020u,
                             0u, 0, (uint32_t)(uintptr_t)g_tmp_behind, 1, 0, 0, 0)) {
            g_web_gpu_slot_valid[gpu_slot] = 1;
            return;
        }
        psz_compose_shop_3d_hd(out_hd, hd_w, hd_h,
                               g_web_shop_bg_w > 0 ? g_web_shop_bg_3d : NULL,
                               g_web_shop_bg_w, g_web_shop_bg_h,
                               g_tmp_front, g_tmp_behind, g_tmp_shop_fg,
                               scene_mode == PSZ_SCENE_QUEST_COUNTER, 0, 1);
        return;
    }

    if (scene_mode == PSZ_SCENE_STUDIO_ART) {
        render_ds_screen_ex(mem, 0, g_tmp_behind, 4u); /* RGBA8888, capped white fade */
        ensure_studio_cache(hd_w, hd_h, 0);
        memcpy(out_hd, g_studio_cache_rgba, (size_t)hd_w * (size_t)hd_h * sizeof(uint32_t));
        /* Extract clean cropped official Class artwork (y=26..135, 256x110 RGBA) with smooth bottom feather */
        for (int y = 0; y < 110; y++) {
            const uint32_t *src = g_tmp_behind + (26 + y) * DS_W;
            uint32_t *dst = g_web_class_art_rgba + y * DS_W;
            uint32_t alpha = (y >= 94) ? (uint32_t)(((110 - y) * 255) / 16) : 255u;
            for (int x = 0; x < DS_W; x++) {
                uint32_t p_rgba = src[x];
                uint32_t p_argb = argb_to_rgba(p_rgba);
                if (psz_is_ds_magenta_key(p_argb)) {
                    dst[x] = 0x00fef8f2u;
                } else {
                    dst[x] = (alpha << 24) | (p_rgba & 0x00ffffffu);
                }
            }
        }
        return;
    }

    if (!has_3d) {
        render_ds_screen(mem, 0, g_tmp_behind); /* already RGBA8888 + master_bright */
        if (g_gx.hw_enabled) {
            uint32_t splash_argb = 0xffffffffu;
            if (scene_mode == PSZ_SCENE_SPLASH && mb_mode == 2 && evy > 0u) {
                uint32_t c = 255u - ((255u * evy) >> 4);
                splash_argb = 0xff000000u | (c << 16) | (c << 8) | c;
            }
            int gflags = (scene_mode == PSZ_SCENE_SPLASH) ? 1 : 2;
            if (js_gpu_composite(gpu_slot, hd_w, hd_h, x_off, scale, 3, splash_argb,
                                 (uint32_t)(uintptr_t)g_tmp_behind, 1, 0u, 0, 0, 0, gflags)) {
                g_web_gpu_slot_valid[gpu_slot] = 1;
                return;
            }
        }
        if (x_off > 0) {
            uint32_t white_rgba = argb_to_rgba(0xffffffffu);
            if (scene_mode == PSZ_SCENE_SPLASH && mb_mode == 2 && evy > 0u) {
                uint32_t c = 255u - ((255u * evy) >> 4);
                white_rgba = argb_to_rgba(0xff000000u | (c << 16) | (c << 8) | c);
            }
            for (int hy = 0; hy < hd_h; hy++) {
                int sy = hy / scale;
                uint32_t *dst = out_hd + hy * hd_w;
                uint32_t col_l = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : g_tmp_behind[sy * DS_W + 0];
                uint32_t col_r = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : g_tmp_behind[sy * DS_W + (DS_W - 1)];
                if (psz_is_ds_magenta_key(argb_to_rgba(col_l))) col_l = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : argb_to_rgba(0xff0a1020u);
                if (psz_is_ds_magenta_key(argb_to_rgba(col_r))) col_r = (scene_mode == PSZ_SCENE_SPLASH) ? white_rgba : argb_to_rgba(0xff0a1020u);
                for (int hx = 0; hx < x_off; hx++) dst[hx] = col_l;
                for (int hx = x_off + DS_W * scale; hx < hd_w; hx++) dst[hx] = col_r;
            }
        }
        uint32_t white_rgba = argb_to_rgba(0xffffffffu);
        for (int sy = 0; sy < DS_H; sy++) {
            for (int sx = 0; sx < DS_W; sx++) {
                uint32_t px = g_tmp_behind[sy * DS_W + sx];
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
    /* Pure-3D fast path (City/Field gameplay with no 2D BGs & no OAM on Engine A):
     * skips 2D tilemap/OAM scan and fuses ARGB->RGBA + brightness fade into ONE linear pass! */
    int cap_shop_3d = (g_web_gamestate == 1 && (mb_mode == 0u || evy == 0u)) ? 32 : 0;
    if ((dispcnt & 0x0e00u) == 0u && (dispcnt & (1u << 12)) == 0u) {
        uint32_t bg = (scene_mode == PSZ_SCENE_SPLASH) ? 0xffffffffu : backdrop;
        if (g_gx.hw_enabled) {
            if (js_gpu_composite(gpu_slot, hd_w, hd_h, x_off, scale, 0, bg,
                                 0u, 0, 0u, 0, (int32_t)mb_mode, (int32_t)evy, cap_shop_3d)) {
                g_web_gpu_slot_valid[gpu_slot] = 1;
                return;
            }
        }
        uint32_t bg_rgba = argb_to_rgba(bg);
        int do_fade = ((mb_mode == 1 || mb_mode == 2) && evy > 0u);
        int npix = hd_w * hd_h;
        const uint32_t *gxp = g_gx.fb_front;
        for (int i = 0; i < npix; i++) {
            uint32_t px3 = gxp[i];
            uint32_t a = px3 >> 24;
            uint32_t p;
            if (a == 0u) {
                if (!do_fade) { out_hd[i] = bg_rgba; continue; }
                p = bg;
            } else if (a >= 250u) {
                p = 0xff000000u | (px3 & 0x00ffffffu);
            } else {
                uint32_t ia = 255u - a;
                uint32_t r = (((px3 >> 16) & 0xffu) * a + ((bg >> 16) & 0xffu) * ia) / 255u;
                uint32_t g = (((px3 >> 8) & 0xffu) * a + ((bg >> 8) & 0xffu) * ia) / 255u;
                uint32_t b = ((px3 & 0xffu) * a + (bg & 0xffu) * ia) / 255u;
                p = 0xff000000u | (r << 16) | (g << 8) | b;
            }
            if (do_fade) {
                uint32_t r = (p >> 16) & 0xffu, g = (p >> 8) & 0xffu, b = p & 0xffu;
                if (mb_mode == 1) { r += ((255u - r) * evy) >> 4; g += ((255u - g) * evy) >> 4; b += ((255u - b) * evy) >> 4; }
                else              { r -= (r * evy) >> 4; g -= (g * evy) >> 4; b -= (b * evy) >> 4; }
                p = 0xff000000u | (r << 16) | (g << 8) | b;
            }
            out_hd[i] = argb_to_rgba(p);
        }
        if (cap_shop_3d) {
            memcpy(g_web_shop_bg_3d, out_hd, (size_t)npix * sizeof(uint32_t));
            g_web_shop_bg_w = hd_w;
            g_web_shop_bg_h = hd_h;
        }
        return;
    }
    for (int i = 0; i < DS_W * DS_H; i++) {
        g_tmp_behind[i] = backdrop;
        g_tmp_front[i] = 0u;
    }

    uint32_t char_step = ((dispcnt >> 24) & 7u) * 0x10000u;
    uint32_t scr_step  = ((dispcnt >> 27) & 7u) * 0x10000u;
    int seen_3d = 0;
    for (int prio = 3; prio >= 0; prio--) {
        for (int bg = 3; bg >= 0; bg--) {
            if (!(dispcnt & (1u << (8 + bg)))) continue;
            uint16_t bgcnt = rd16(mem, io + 0x08u + (uint32_t)bg * 2u);
            if ((bgcnt & 3u) != (uint32_t)prio) continue;
            if (bg == 0 && (dispcnt & 8u)) {
                seen_3d = 1;
                continue;
            }
            uint32_t *dst2d = seen_3d ? g_tmp_front : g_tmp_behind;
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
                uint32_t ty = sy >> 3;
                uint32_t py = sy & 7u;
                for (int x = 0; x < DS_W; x++) {
                    uint32_t sx = ((uint32_t)x + hofs) & w_mask;
                    uint32_t tx = sx >> 3;
                    uint32_t px = sx & 7u;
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
            render_ds_oam_prio(mem, 0, dispcnt, prio, seen_3d ? g_tmp_front : g_tmp_behind);
        }
    }

    if (g_gx.hw_enabled) {
        int gflags = ((scene_mode == PSZ_SCENE_SPLASH) ? 1 : 0) | (bad_bg ? 2 : 0) | cap_shop_3d;
        if (js_gpu_composite(gpu_slot, hd_w, hd_h, x_off, scale, 1, backdrop,
                             (uint32_t)(uintptr_t)g_tmp_behind, 1,
                             (uint32_t)(uintptr_t)g_tmp_front, 1,
                             (int32_t)mb_mode, (int32_t)evy, gflags)) {
            g_web_gpu_slot_valid[gpu_slot] = 1;
            return;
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
                    uint32_t edge = g_tmp_behind[sy * DS_W + (side == 0 ? 0 : (DS_W - 1))];
                    wbg = psz_is_ds_magenta_key(edge) ? 0xff141c2au : edge;
                }
                for (int hx = x0; hx < x1; hx++) {
                    dst[hx] = web_composite_3d_over_bg(gxr[hx], wbg, premul);
                }
            }
        }
    }

    for (int sy = 0; sy < DS_H; sy++) {
        const uint32_t *fg_row = g_tmp_front + sy * DS_W;
        const uint32_t *bg_row = g_tmp_behind + sy * DS_W;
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
                        row[dx] = web_composite_3d_over_bg(gxr[dx], bg, premul);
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
            if (mb_mode == 1) {
                r += ((255u - r) * evy) >> 4;
                g += ((255u - g) * evy) >> 4;
                b += ((255u - b) * evy) >> 4;
            } else {
                r -= (r * evy) >> 4;
                g -= (g * evy) >> 4;
                b -= (b * evy) >> 4;
            }
            out_hd[i] = argb_to_rgba(0xff000000u | (r << 16) | (g << 8) | b);
        }
    } else {
        for (int i = 0; i < npix; i++) out_hd[i] = argb_to_rgba(out_hd[i]);
    }
    if (cap_shop_3d) {
        memcpy(g_web_shop_bg_3d, out_hd, (size_t)npix * sizeof(uint32_t));
        g_web_shop_bg_w = hd_w;
        g_web_shop_bg_h = hd_h;
    }
}

/* Render Sub 2D engine (eng=1) with alpha=0 backdrop for transparent Single-Screen menu/title overlay */
static void render_ds_sub_transparent_rgba(const uint8_t *mem, uint32_t *out) {
    uint32_t io = DS_IO_BASE + 0x1000u;
    uint32_t pal = DS_PAL_BASE + 0x0400u;
    uint32_t bg_vram_base = 0x06200000u;
    uint32_t dispcnt = rd32(mem, io + 0x00);
    uint32_t disp_mode = (dispcnt >> 16) & 3u;
    uint32_t ext_pltt_en = (dispcnt >> 30) & 1u;
    uint16_t master_bright = rd16(mem, io + 0x6c);

    memset(out, 0, DS_W * DS_H * sizeof(uint32_t));
    if (disp_mode != 1) return;

    for (int prio = 3; prio >= 0; prio--) {
        for (int bg = 3; bg >= 0; bg--) {
            if (!(dispcnt & (1u << (8 + bg)))) continue;
            uint16_t bgcnt = rd16(mem, io + 0x08u + (uint32_t)bg * 2u);
            if ((bgcnt & 3u) != (uint32_t)prio) continue;
            uint32_t char_base = bg_vram_base + ((bgcnt >> 2) & 0xfu) * 0x4000u;
            uint32_t scr_base  = bg_vram_base + ((bgcnt >> 8) & 0x1fu) * 0x0800u;
            int is_8bpp = (bgcnt >> 7) & 1;
            uint32_t ext_pal_base = (is_8bpp && ext_pltt_en) ? find_bg_ext_pltt_base(mem, 1, bg) : 0u;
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
        if (dispcnt & (1u << 12)) {
            render_ds_oam_prio(mem, 1, dispcnt, prio, out);
        }
    }

    uint32_t mb_mode = (master_bright >> 14) & 3u;
    uint32_t evy = master_bright & 0x1fu;
    if (evy > 16) evy = 16;
    for (int i = 0; i < DS_W * DS_H; i++) {
        uint32_t p = out[i];
        if ((p >> 24) == 0u) continue;
        if ((mb_mode == 1 || mb_mode == 2) && evy > 0) {
            uint32_t r = (p >> 16) & 0xffu, g = (p >> 8) & 0xffu, b = p & 0xffu;
            if (mb_mode == 1) { r += ((255u - r) * evy) >> 4; g += ((255u - g) * evy) >> 4; b += ((255u - b) * evy) >> 4; }
            else { r -= (r * evy) >> 4; g -= (g * evy) >> 4; b -= (b * evy) >> 4; }
            p = (p & 0xff000000u) | (r << 16) | (g << 8) | b;
        }
        out[i] = argb_to_rgba(p);
    }
}

static void pump_input_and_render(struct w2c_env *env) {
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    m->data[DS_KEYINPUT_ADDR + 0] = (uint8_t)(env->cur_keyinput & 0xffu);
    m->data[DS_KEYINPUT_ADDR + 1] = (uint8_t)(env->cur_keyinput >> 8);
    m->data[DS_KEYXY_ADDR + 0]    = (uint8_t)(env->cur_keyxy & 0xffu);
    m->data[DS_KEYXY_ADDR + 1]    = (uint8_t)(env->cur_keyxy >> 8);

    uint32_t powcnt = rd32(m->data, DS_IO_BASE + 0x304u);
    g_web_swap_lcd = (powcnt >> 15) & 1u;
    g_web_gamestate = -1;
    memset(&g_web_frontend_ui, 0, sizeof(g_web_frontend_ui));
    g_web_frontend_ui.gs = -1;
    g_web_frontend_ui.page_id = -1;
    {
        u32 fe_ptr = w2c_psz__game_psz_port_query_frontend_ui(env->game);
        if (fe_ptr && (size_t)fe_ptr + sizeof(g_web_frontend_ui) <= m->size) {
            memcpy(&g_web_frontend_ui, m->data + fe_ptr, sizeof(g_web_frontend_ui));
            g_web_gamestate = g_web_frontend_ui.gs;
        }
        memset(&g_web_field_map, 0, sizeof(g_web_field_map));
        u32 fm_ptr = w2c_psz__game_psz_port_query_field_map(env->game);
        if (fm_ptr && (size_t)fm_ptr + sizeof(g_web_field_map) <= m->size) {
            memcpy(&g_web_field_map, m->data + fm_ptr, sizeof(g_web_field_map));
        }
        memset(&g_web_shop_ui, 0, sizeof(g_web_shop_ui));
        u32 sh_ptr = w2c_psz__game_psz_port_query_shop_ui(env->game);
        if (sh_ptr && (size_t)sh_ptr + sizeof(g_web_shop_ui) <= m->size) {
            memcpy(&g_web_shop_ui, m->data + sh_ptr, sizeof(g_web_shop_ui));
        }
        memset(&g_web_submenu_ui, 0, sizeof(g_web_submenu_ui));
        if (g_web_gamestate == 1) {
            int hid = g_web_frontend_ui.hud_id;
            if (hid == 3 || hid == 4 || hid == 5 || hid == 6 || hid == 11 || hid == 12) {
                u32 sp = w2c_psz__game_psz_port_query_submenu_ui(env->game);
                if (sp && (size_t)sp + sizeof(g_web_submenu_ui) <= m->size) {
                    memcpy(&g_web_submenu_ui, m->data + sp, sizeof(g_web_submenu_ui));
                }
            }
        }
    }
    if (g_web_gamestate < 0 && g_web_arm9_ptr && (size_t)g_web_arm9_ptr + 0x101dfcu <= m->size) {
        uint32_t gsm = rd32(m->data, g_web_arm9_ptr + 0x101df8u);
        if (gsm >= 0x10000u && (size_t)gsm + 16u <= m->size) {
            g_web_gamestate = (int32_t)rd32(m->data, gsm + 12u);
            g_web_frontend_ui.gs = g_web_gamestate;
        }
    }
    int scene_mode = psz_select_single_scene_mode(g_web_single_mode != 0u,
                                                  g_web_single_swapped != 0u,
                                                  g_web_frontend_ui.gs,
                                                  g_web_frontend_ui.page_id);
    gx_set_scene_shift_x(psz_scene_3d_shift_x(scene_mode, g_web_frontend_ui.gs));
    gx_set_vn_wide_bg(scene_mode == PSZ_SCENE_VN ? 1 : 0);

    int sc = (g_web_res_scale >= 1u && g_web_res_scale <= (uint32_t)GX_MAX_SCALE) ? (int)g_web_res_scale : 1;
    psz_gpu_present_if_dirty();
    render_ds_eng0_hd(m->data, g_fb_eng0_hd, sc, (int)g_web_base_w, scene_mode);
    /* Only render Engine B (bottom screen) when actually visible:
     * - In Single-Screen GS1 HUD[0] (live Gameplay), render eng1 ONCE per logic tick (VBlank 0)
     *   and extract the 3 pixel-exact official PSZ HUD widgets (HP/PP, Action Palette, Radar)
     *   into g_fb_eng1_alpha_rgba with transparent notched corners (< 0.4ms total)!
     * - In GS1 HUD[2..18] (deep submenus), render full eng1 for PSO L-frame docking.
     * - In GS0/GS3/GS8/GS9(studio)/GS12 and GS1 HUD[1] (PSO Start Menu), skip eng1 completely! */
    int want_hud0_widgets = (g_web_single_mode && !g_web_single_swapped &&
                             g_web_gamestate == 1 && g_web_frontend_ui.hud_id <= 0 &&
                             env->vblank_pumped_this_frame == 0);
    int native_sub = (g_web_gamestate == 1 &&
                      (g_web_frontend_ui.hud_id == 3 || g_web_frontend_ui.hud_id == 4 ||
                       g_web_frontend_ui.hud_id == 5 || g_web_frontend_ui.hud_id == 6 ||
                       g_web_frontend_ui.hud_id == 7 || g_web_frontend_ui.hud_id == 11 ||
                       g_web_frontend_ui.hud_id == 12));
    int want_start_sub_cards = (g_web_single_mode && !g_web_single_swapped &&
                                g_web_gamestate == 1 && g_web_frontend_ui.hud_id >= 2 &&
                                !native_sub &&
                                g_web_frontend_ui.hud_id != 14 && g_web_frontend_ui.hud_id != 15 &&
                                g_web_frontend_ui.hud_id != 16 && g_web_frontend_ui.hud_id != 19);
    int need_eng1 = (!g_web_single_mode || g_web_single_swapped ||
                     (g_web_gamestate == 1 && g_web_frontend_ui.hud_id >= 2 && !native_sub && g_web_frontend_ui.hud_id != 19) ||
                     g_web_gamestate == 4 || g_web_gamestate == 5 || g_web_gamestate == 6 ||
                     want_hud0_widgets);
    if (need_eng1) {
        render_ds_screen(m->data, 1, g_fb_eng1_rgba);
        if (want_hud0_widgets) {
            psz_extract_eng1_hud_widgets(g_fb_eng1_rgba, g_fb_eng1_alpha_rgba);
        } else if (want_start_sub_cards) {
            psz_extract_eng1_start_submenu(g_fb_eng1_rgba, g_fb_eng1_alpha_rgba, 1);
        }
    }
    if (g_web_single_mode && !g_web_single_swapped && scene_mode == PSZ_SCENE_NORMAL &&
        g_web_gamestate != 1 && g_web_gamestate != 8 && g_web_gamestate != 12 &&
        g_web_gamestate != 14 && g_web_swap_lcd) {
        render_ds_sub_transparent_rgba(m->data, g_fb_eng1_alpha_rgba);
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
        uint32_t w = rd32(m->data, src_ptr + i * 4u);
        psz_gx_mmio_write32(m->data, 0x04000400u, w);
    }
}

/* ---- wasm2c Host Import Implementations (env module) ---- */
void w2c_env_psz_host_log(struct w2c_env *env, u32 msg_ptr) {
    const char *s = (const char *)mem_ptr(env, msg_ptr);
    if (s) web_log_str(s);
}

void w2c_env_psz_host_log_hex(struct w2c_env *env, u32 tag_ptr, u32 a, u32 b) {
    (void)a;
    (void)b;
    const char *s = (const char *)mem_ptr(env, tag_ptr);
    if (s) web_log_str(s);
}

void w2c_env_psz_host_stub_hit(struct w2c_env *env, u32 name_ptr) {
    const char *s = (const char *)mem_ptr(env, name_ptr);
    if (!s) return;
    for (int i = 0; i < env->logged_stub_count; i++) {
        if (strcmp(env->logged_stubs[i], s) == 0) return;
    }
    if (env->logged_stub_count < 128) {
        size_t n = strlen(s);
        if (n > 47) n = 47;
        memcpy(env->logged_stubs[env->logged_stub_count], s, n);
        env->logged_stubs[env->logged_stub_count][n] = '\0';
        env->logged_stub_count++;
    }
}

void w2c_env_psz_host_vblank_wait(struct w2c_env *env) {
    {
        wasm_rt_memory_t *em = w2c_psz__game_memory(env->game);
        double ms = js_now_ms();
        psz_ds_update_entropy(em->data, (uint64_t)(ms / 1000.0), (uint64_t)(ms * 1000.0),
                              (uint32_t)env->frame_count, 0);
    }
    /* PSZ's App_TickFrame waits 2 DS VBlanks per 30fps logic tick (FUN_0200d024(2)).
     * In 60 FPS mode, VBlank 0 captures state[N-1] into fb_*_v0 and VBlank 1 captures
     * the interpolated midpoint state[N-0.5] into fb_* so JS presents both at 60 Hz! */
    if (env->vblank_pumped_this_frame == 0) {
        g_web_gpu_cur_slot = 0;
        pump_input_and_render(env);
        g_web_gpu_slot_alias1 = 0;
        if (!g_web_gpu_slot_valid[0]) {
            uint32_t bw = (uint32_t)gx_clamp_base_w((int)g_web_base_w);
            size_t hd_bytes = (size_t)(bw * g_web_res_scale) * (size_t)(DS_H * g_web_res_scale) * sizeof(uint32_t);
            memcpy(g_fb_eng0_hd_v0, g_fb_eng0_hd, hd_bytes);
        }
        if (!g_web_single_mode || g_web_single_swapped ||
            (g_web_gamestate == 1 && g_web_frontend_ui.hud_id >= 2) ||
            g_web_gamestate == 4 || g_web_gamestate == 5 || g_web_gamestate == 6) {
            memcpy(g_fb_eng1_v0_rgba, g_fb_eng1_rgba, sizeof(g_fb_eng1_rgba));
        }
    } else if (env->vblank_pumped_this_frame == 1 && g_web_fps_mode == 60u && g_web_gamestate == 1) {
        g_web_gpu_cur_slot = 1;
        pump_input_and_render(env);
        g_web_gpu_slot_alias1 = 1;
    } else {
        env->frame_count++;
    }
    env->vblank_pumped_this_frame++;
}

u32 w2c_env_psz_host_get_ticks_lo(struct w2c_env *env) {
    return (u32)(ds_ticks(env) & 0xffffffffu);
}

u32 w2c_env_psz_host_get_ticks_hi(struct w2c_env *env) {
    return (u32)(ds_ticks(env) >> 32);
}

static int rom_fid_bounds(struct w2c_env *env, uint32_t fid, uint32_t *out_start, uint32_t *out_size) {
    if ((fid + 1u) * 8u > env->fat_sz) return 0;
    uint32_t fstart = rd32(g_fat_buf, fid * 8u);
    uint32_t fend   = rd32(g_fat_buf, fid * 8u + 4u);
    if (fend < fstart || fend > env->rom_size) return 0;
    *out_start = fstart;
    *out_size = fend - fstart;
    return 1;
}

u32 w2c_env_psz_host_fs_open(struct w2c_env *env, u32 path_ptr) {
    const char *rel = (const char *)mem_ptr(env, path_ptr);
    if (!rel) return (u32)-1;
    while (*rel == '/') rel++;
    int fid = nds_fnt_find_file_id(env, rel);
    if (fid < 0) return (u32)-1;
    uint32_t fs = 0, fsz = 0;
    if (!rom_fid_bounds(env, (uint32_t)fid, &fs, &fsz)) return (u32)-1;
    return 0x40000000u | (uint32_t)fid;
}

u32 w2c_env_psz_host_fs_open_by_id(struct w2c_env *env, u32 file_id) {
    uint32_t fs = 0, fsz = 0;
    if (!rom_fid_bounds(env, file_id, &fs, &fsz)) return (u32)-1;
    return 0x40000000u | file_id;
}

u32 w2c_env_psz_host_fs_close(struct w2c_env *env, u32 handle) {
    (void)env;
    return (handle & 0x40000000u) ? 1u : 0u;
}

u32 w2c_env_psz_host_fs_read(struct w2c_env *env, u32 handle, u32 dst_ptr, u32 len) {
    uint8_t *dst = mem_ptr(env, dst_ptr);
    if (!dst || !(handle & 0x40000000u)) return (u32)-1;
    uint32_t fstart = 0, fsize = 0;
    if (!rom_fid_bounds(env, handle & 0x3fffffffu, &fstart, &fsize)) return (u32)-1;
    if (env->rom_seek_pos >= fsize) return 0;
    uint32_t avail = fsize - env->rom_seek_pos;
    uint32_t to_read = (len < avail) ? len : avail;
    js_rom_read(fstart + env->rom_seek_pos, (uint32_t)(uintptr_t)dst, to_read);
    env->rom_seek_pos += to_read;
    return to_read;
}

u32 w2c_env_psz_host_fs_seek(struct w2c_env *env, u32 handle, u32 off, u32 mode) {
    int32_t soff = (int32_t)off;
    if (!(handle & 0x40000000u)) return 0;
    uint32_t fstart = 0, fsize = 0;
    if (!rom_fid_bounds(env, handle & 0x3fffffffu, &fstart, &fsize)) return 0;
    int64_t np = env->rom_seek_pos;
    if (mode == 0) np = soff;
    else if (mode == 1) np += soff;
    else if (mode == 2) np = (int64_t)fsize + soff;
    if (np < 0) np = 0;
    if (np > (int64_t)fsize) np = fsize;
    env->rom_seek_pos = (uint32_t)np;
    return 1;
}

u32 w2c_env_psz_host_fs_size(struct w2c_env *env, u32 handle) {
    if (!(handle & 0x40000000u)) return 0;
    uint32_t fstart = 0, fsize = 0;
    return rom_fid_bounds(env, handle & 0x3fffffffu, &fstart, &fsize) ? fsize : 0u;
}

u32 w2c_env_psz_host_fs_tell(struct w2c_env *env, u32 handle) {
    return (handle & 0x40000000u) ? env->rom_seek_pos : 0u;
}

static int native_field_enabled;
__attribute__((export_name("psz_web_native_field"))) void psz_web_native_field(int enabled) { native_field_enabled=enabled; }

u32 w2c_env_psz_host_debug_flags(struct w2c_env *env) {
    u32 flags = 0;
    if (env->dbg_one_hit) flags |= 1u;
    if (env->dbg_kill_wave) flags |= 2u;
    if (env->dbg_play_credits) flags |= 4u;
    if (native_field_enabled) flags |= 8u;
    return flags;
}

u32 w2c_env_psz_host_overlay_load(struct w2c_env *env, u32 ov_id) {
    (void)env;
    (void)ov_id;
    return 1;
}

u32 w2c_env_psz_host_save_read(struct w2c_env *env, u32 off, u32 dst_ptr, u32 len) {
    uint8_t *dst = mem_ptr(env, dst_ptr);
    if (!dst) return 0;
    return js_save_read(off, (uint32_t)(uintptr_t)dst, len);
}

u32 w2c_env_psz_host_save_write(struct w2c_env *env, u32 off, u32 src_ptr, u32 len) {
    const uint8_t *src = mem_ptr(env, src_ptr);
    if (!src) return 0;
    return js_save_write(off, (uint32_t)(uintptr_t)src, len);
}

u32 w2c_env_psz_host_touch_read(struct w2c_env *env, u32 out_ptr) {
    uint8_t *p = mem_ptr(env, out_ptr);
    if (!p) return 0;
    uint16_t vals[4] = { env->touch_x, env->touch_y, env->touch_down, 0 };
    memcpy(p, vals, sizeof(vals));
    return env->touch_down;
}

u32 w2c_env_psz_host_net_host(struct w2c_env *env, u32 beacon_ptr, u32 beacon_len) {
    const uint8_t *b = beacon_ptr ? mem_ptr(env, beacon_ptr) : NULL;
    return (u32)js_net_host((uint32_t)(uintptr_t)b, beacon_len);
}

u32 w2c_env_psz_host_net_scan(struct w2c_env *env) {
    (void)env;
    return (u32)js_net_scan();
}

u32 w2c_env_psz_host_net_join(struct w2c_env *env, u32 room_idx) {
    (void)env;
    return (u32)js_net_join(room_idx);
}

void w2c_env_psz_host_net_disconnect(struct w2c_env *env) {
    (void)env;
    js_net_disconnect();
}

void w2c_env_psz_host_net_set_entry(struct w2c_env *env, u32 allow) {
    (void)env;
    js_net_set_entry(allow);
}

u32 w2c_env_psz_host_net_send(struct w2c_env *env, u32 buf_ptr, u32 len) {
    const uint8_t *p = mem_ptr(env, buf_ptr);
    if (!p || len == 0) return (u32)-1;
    return (u32)js_net_send((uint32_t)(uintptr_t)p, len);
}

u32 w2c_env_psz_host_net_poll(struct w2c_env *env, u32 out_ptr, u32 max_len) {
    uint8_t *p = mem_ptr(env, out_ptr);
    if (!p || max_len == 0) return 0;
    return (u32)js_net_poll((uint32_t)(uintptr_t)p, max_len);
}

/* ---- DS Audio Engine & 60 FPS (WebAssembly freestanding psz_audio.h) ---- */
void w2c_env_psz_host_snd_init(struct w2c_env *env) {
    (void)env;
    g_web_sdat_cache_cnt = 0;
    psz_audio_init_state();
}

u32 w2c_env_psz_host_snd_open_sdat(struct w2c_env *env, u32 slot, u32 path_ptr) {
    const char *raw = (const char *)mem_ptr(env, path_ptr);
    if (!raw) return 0u;
    const char *rel = raw;
    if (rel[0] == 'r' && rel[1] == 'o' && rel[2] == 'm' && rel[3] == ':') rel += 4;
    while (*rel == '/') rel++;

    int fid = nds_fnt_find_file_id(env, rel);
    if (fid < 0) return 0u;

    /* Reuse already-cached SDAT buffer if previously loaded from ROM */
    for (int i = 0; i < g_web_sdat_cache_cnt; i++) {
        if (g_web_sdat_cache[i].fid == fid) {
            return (u32)psz_audio_load_sdat_mem((int)slot, rel, g_web_sdat_cache[i].buf, g_web_sdat_cache[i].sz, 0);
        }
    }

    uint32_t fstart = 0, fsize = 0;
    if (!rom_fid_bounds(env, (uint32_t)fid, &fstart, &fsize) || fsize < 0x40u) return 0u;
    uint8_t *buf = (uint8_t *)aud_malloc(fsize);
    if (!buf) return 0u;
    js_rom_read(fstart, (uint32_t)(uintptr_t)buf, fsize);

    if (g_web_sdat_cache_cnt < WEB_MAX_SDAT_CACHE) {
        g_web_sdat_cache[g_web_sdat_cache_cnt].fid = fid;
        g_web_sdat_cache[g_web_sdat_cache_cnt].buf = buf;
        g_web_sdat_cache[g_web_sdat_cache_cnt].sz  = fsize;
        g_web_sdat_cache_cnt++;
    }
    return (u32)psz_audio_load_sdat_mem((int)slot, rel, buf, fsize, 0);
}

void w2c_env_psz_host_snd_select_sdat(struct w2c_env *env, u32 slot) {
    (void)env;
    if (slot < PSZ_AUDIO_MAX_SDATS) g_audio.cur_sdat = (int)slot;
}

u32 w2c_env_psz_host_snd_play_seq(struct w2c_env *env, u32 handle, u32 seq_no) {
    (void)env;
    return (u32)psz_audio_start_seq(handle, seq_no);
}

u32 w2c_env_psz_host_snd_play_seqarc(struct w2c_env *env, u32 handle, u32 arc_no, u32 idx) {
    (void)env;
    return (u32)psz_audio_start_seqarc(handle, arc_no, idx);
}

u32 w2c_env_psz_host_snd_play_strm(struct w2c_env *env, u32 handle, u32 strm_no, u32 start_pos) {
    (void)env;
    return (u32)psz_audio_start_strm(handle, strm_no, start_pos);
}

void w2c_env_psz_host_snd_stop(struct w2c_env *env, u32 handle, u32 fade_frames) {
    (void)env;
    psz_audio_stop_handle(handle, (int)fade_frames);
}

void w2c_env_psz_host_snd_stop_all(struct w2c_env *env, u32 fade_frames) {
    (void)env;
    psz_audio_stop_all((int)fade_frames);
}

void w2c_env_psz_host_snd_set_vol(struct w2c_env *env, u32 handle, u32 vol, u32 fade_frames) {
    (void)env;
    if ((int)fade_frames > 0) psz_audio_move_vol(handle, (int)vol, (int)fade_frames);
    else                      psz_audio_set_vol(handle, (int)vol);
}

void w2c_env_psz_host_snd_set_pan(struct w2c_env *env, u32 handle, u32 track_mask, u32 pan) {
    (void)env;
    psz_audio_set_pan(handle, track_mask, (int)pan);
}

void w2c_env_psz_host_snd_set_master_vol(struct w2c_env *env, u32 vol) {
    (void)env;
    int v = (int)vol;
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    g_audio.master_vol = (float)v / 127.0f;
}

u32 w2c_env_psz_host_snd_is_active(struct w2c_env *env, u32 handle) {
    (void)env;
    return (u32)psz_audio_is_active(handle);
}

u32 w2c_env_psz_host_snd_var(struct w2c_env *env, u32 handle, u32 var_no, u32 write_flag, u32 val) {
    (void)env;
    if (write_flag) { psz_audio_write_var(handle, (int)var_no, (int16_t)val); return 0u; }
    return (u32)(int32_t)psz_audio_read_var(handle, (int)var_no);
}

u32 w2c_env_psz_host_fps_mode(struct w2c_env *env) {
    (void)env;
    return g_web_fps_mode;
}

__attribute__((export_name("psz_web_fb_eng0_ptr")))
uint32_t psz_web_fb_eng0_ptr(void) { return (uint32_t)(uintptr_t)g_fb_eng0_hd; }

__attribute__((export_name("psz_web_fb_eng0_v0_ptr")))
uint32_t psz_web_fb_eng0_v0_ptr(void) { return (uint32_t)(uintptr_t)g_fb_eng0_hd_v0; }

__attribute__((export_name("psz_web_fb_eng1_ptr")))
uint32_t psz_web_fb_eng1_ptr(void) { return (uint32_t)(uintptr_t)g_fb_eng1_rgba; }

__attribute__((export_name("psz_web_fb_eng1_v0_ptr")))
uint32_t psz_web_fb_eng1_v0_ptr(void) { return (uint32_t)(uintptr_t)g_fb_eng1_v0_rgba; }

__attribute__((export_name("psz_web_fb_eng1_alpha_ptr")))
uint32_t psz_web_fb_eng1_alpha_ptr(void) { return (uint32_t)(uintptr_t)g_fb_eng1_alpha_rgba; }

__attribute__((export_name("psz_web_gamestate")))
int32_t psz_web_gamestate(void) { return g_web_gamestate; }

__attribute__((export_name("psz_web_frontend_ui_ptr")))
uint32_t psz_web_frontend_ui_ptr(void) { return (uint32_t)(uintptr_t)&g_web_frontend_ui; }

/* Take a read-only snapshot on demand. All pointers in the game arena are
 * inner wasm offsets, not pointers into the browser host's address space. */
__attribute__((export_name("psz_web_field_snapshot")))
uint32_t psz_web_field_snapshot(void) {
    static uint8_t snapshot[2 + 20 * 52];
    if (!g_web_arm9_ptr || g_web_gamestate != 1) return 0;
    wasm_rt_memory_t *m = w2c_psz__game_memory(&g_game_inst);
    if ((uint64_t)g_web_arm9_ptr + 0x108c68u > m->size) return 0;
    uint32_t stage = rd32(m->data, g_web_arm9_ptr + 0x108c64u);
    if (!stage || (uint64_t)stage + 23 > m->size) return 0;
    uint32_t field = rd32(m->data, stage);
    if (!field || (uint64_t)field + 0x4f4 > m->size) return 0;
    /* FUN_02032ca0 resolves the 52-byte records. FUN_02082a98 reserves 20. */
    uint32_t table = rd32(m->data, field + 0x4ec);
    uint32_t count = rd32(m->data, field + 0x4f0);
    uint8_t current = m->data[stage + 22];
    if (count < 2 || count > 20 || current >= count || !table ||
        (uint64_t)table + count * 52 > m->size) return 0;
    snapshot[0] = count;
    snapshot[1] = current;
    memcpy(snapshot + 2, m->data + table, count * 52);
    return (uint32_t)(uintptr_t)snapshot;
}

__attribute__((export_name("psz_web_field_map_ptr")))
uint32_t psz_web_field_map_ptr(void) { return (uint32_t)(uintptr_t)&g_web_field_map; }

static uint8_t *psz_web_read_rom_cb(void *ctx, const char *rel, size_t *out_len) {
    struct w2c_env *env = (struct w2c_env *)ctx;
    if (out_len) *out_len = 0;
    if (!env || !rel) return NULL;
    while (*rel == '/') rel++;
    int fid = nds_fnt_find_file_id(env, rel);
    if (fid < 0) return NULL;
    uint32_t fstart = 0, fsize = 0;
    if (!rom_fid_bounds(env, (uint32_t)fid, &fstart, &fsize) || fsize == 0) return NULL;
    uint8_t *buf = (uint8_t *)malloc(fsize);
    if (!buf) return NULL;
    js_rom_read(fstart, (uint32_t)(uintptr_t)buf, fsize);
    if (out_len) *out_len = fsize;
    return buf;
}

__attribute__((export_name("psz_web_shop_ui_ptr")))
uint32_t psz_web_shop_ui_ptr(void) { return (uint32_t)(uintptr_t)&g_web_shop_ui; }

__attribute__((export_name("psz_web_submenu_ui_ptr")))
uint32_t psz_web_submenu_ui_ptr(void) { return (uint32_t)(uintptr_t)&g_web_submenu_ui; }

__attribute__((export_name("psz_web_class_art_ptr")))
uint32_t psz_web_class_art_ptr(void) { return (uint32_t)(uintptr_t)g_web_class_art_rgba; }

__attribute__((export_name("psz_web_race_art_ptr")))
uint32_t psz_web_race_art_ptr(uint32_t r) {
    if (r >= 3u) return 0u;
    if (!g_web_race_art_loaded) {
        g_web_race_art_loaded = 1;
        if (psz_rom_decode_race_art(psz_web_read_rom_cb, &g_env, g_web_race_art_rgba)) {
            for (int i = 0; i < 3; i++) {
                if (g_web_race_art_rgba[i]) psz_rom_argb_to_abgr(g_web_race_art_rgba[i], 252u * 116u);
            }
        }
    }
    return (uint32_t)(uintptr_t)g_web_race_art_rgba[r];
}

__attribute__((export_name("psz_web_act_icons_ptr")))
uint32_t psz_web_act_icons_ptr(uint32_t bank) {
    if (bank >= 2u) return 0u;
    if (!g_web_act_icons_loaded) {
        g_web_act_icons_loaded = 1;
        for (int b = 0; b < 2; b++) {
            int sw = 0, sh = 0;
            uint32_t *px = psz_rom_decode_act_icons(psz_web_read_rom_cb, &g_env, b, &sw, &sh);
            if (px && sw > 0 && sh > 0) {
                psz_rom_argb_to_abgr(px, (size_t)sw * (size_t)sh);
                g_web_act_icons_rgba[b] = px;
                g_web_act_icons_w[b] = sw;
            } else {
                free(px);
            }
        }
    }
    return (uint32_t)(uintptr_t)g_web_act_icons_rgba[bank];
}

__attribute__((export_name("psz_web_act_icons_w")))
uint32_t psz_web_act_icons_w(uint32_t bank) {
    if (bank >= 2u) return 0u;
    if (!g_web_act_icons_loaded) (void)psz_web_act_icons_ptr(bank);
    return (uint32_t)g_web_act_icons_w[bank];
}

__attribute__((export_name("psz_web_menu_icons_ptr")))
uint32_t psz_web_menu_icons_ptr(void) {
    if (!g_web_menu_icons_loaded) {
        g_web_menu_icons_loaded = 1;
        int sw = 0, sh = 0;
        uint32_t *px = psz_rom_decode_menu_icons(psz_web_read_rom_cb, &g_env, &sw, &sh);
        if (px && sw > 0 && sh > 0) {
            psz_rom_argb_to_abgr(px, (size_t)sw * (size_t)sh);
            g_web_menu_icons_rgba = px;
            g_web_menu_icons_w = sw;
        } else {
            free(px);
        }
    }
    return (uint32_t)(uintptr_t)g_web_menu_icons_rgba;
}

__attribute__((export_name("psz_web_menu_icons_w")))
uint32_t psz_web_menu_icons_w(void) {
    if (!g_web_menu_icons_loaded) (void)psz_web_menu_icons_ptr();
    return (uint32_t)g_web_menu_icons_w;
}

__attribute__((export_name("psz_web_swap_lcd")))
uint32_t psz_web_swap_lcd(void) { return g_web_swap_lcd; }

__attribute__((export_name("psz_web_get_scale")))
uint32_t psz_web_get_scale(void) { return g_web_res_scale; }

__attribute__((export_name("psz_web_set_scale")))
void psz_web_set_scale(uint32_t scale) {
    if (scale < 1u) scale = 1u;
    if (scale > (uint32_t)GX_MAX_SCALE) scale = (uint32_t)GX_MAX_SCALE;
    g_web_res_scale = scale;
    gx_set_viewport_mode((int)scale, (int)g_web_base_w);
    g_gpu.front_dirty = 1;
    g_gpu.vp_cache_valid = 0;
    g_web_gpu_slot_valid[0] = 0;
    g_web_gpu_slot_valid[1] = 0;
}

__attribute__((export_name("psz_web_set_base_w")))
void psz_web_set_base_w(uint32_t base_w) {
    g_web_base_w = (uint32_t)gx_clamp_base_w((int)base_w);
    gx_set_viewport_mode((int)g_web_res_scale, (int)g_web_base_w);
    g_gpu.front_dirty = 1;
    g_gpu.vp_cache_valid = 0;
    g_web_gpu_slot_valid[0] = 0;
    g_web_gpu_slot_valid[1] = 0;
}

__attribute__((export_name("psz_web_set_renderer")))
uint32_t psz_web_set_renderer(uint32_t use_gpu) {
    g_web_want_gpu = use_gpu ? 1u : 0u;
    psz_gpu_init_backend(g_web_want_gpu ? PSZ_GPU_WEBGL : PSZ_GPU_SOFTWARE, 0);
    g_web_gpu_slot_valid[0] = 0;
    g_web_gpu_slot_valid[1] = 0;
    return (uint32_t)(g_gx.hw_enabled ? 1u : 0u);
}

__attribute__((export_name("psz_web_gpu_slot")))
int32_t psz_web_gpu_slot(uint32_t is_v0) {
    if (!g_gx.hw_enabled) return -1;
    if (is_v0) return g_web_gpu_slot_valid[0] ? 0 : -1;
    int s = g_web_gpu_slot_alias1 ? 1 : 0;
    return g_web_gpu_slot_valid[s] ? s : -1;
}

__attribute__((export_name("psz_web_get_renderer")))
uint32_t psz_web_get_renderer(void) {
    return (uint32_t)(g_gx.hw_enabled ? 1u : 0u);
}

__attribute__((export_name("psz_web_set_single_mode")))
void psz_web_set_single_mode(uint32_t single, uint32_t swapped) {
    g_web_single_mode = single ? 1u : 0u;
    g_web_single_swapped = swapped ? 1u : 0u;
    if (!g_web_single_mode || g_web_single_swapped) {
        gx_set_scene_shift_x(0.0f);
    }
}

__attribute__((export_name("psz_web_set_widescreen")))
void psz_web_set_widescreen(uint32_t ws) {
    psz_web_set_base_w(ws ? (uint32_t)GX_WIDE_W : (uint32_t)DS_W);
}

__attribute__((export_name("psz_web_eng0_w")))
uint32_t psz_web_eng0_w(void) {
    return (uint32_t)gx_clamp_base_w((int)g_web_base_w) * g_web_res_scale;
}

__attribute__((export_name("psz_web_eng0_h")))
uint32_t psz_web_eng0_h(void) {
    return (uint32_t)DS_H * g_web_res_scale;
}

__attribute__((export_name("psz_web_audio_mix")))
uint32_t psz_web_audio_mix(uint32_t num_frames) {
    if (num_frames > 4096u) num_frames = 4096u;
    psz_audio_mix_s16(g_web_audio_buf, (int)num_frames);
    return (uint32_t)(uintptr_t)g_web_audio_buf;
}

__attribute__((export_name("psz_web_set_audio")))
void psz_web_set_audio(uint32_t muted, uint32_t vol_pct) {
    g_audio.user_muted = muted ? 1 : 0;
    if (vol_pct > 100u) vol_pct = 100u;
    g_audio.user_vol = (float)vol_pct / 100.0f;
}

__attribute__((export_name("psz_web_set_fps")))
void psz_web_set_fps(uint32_t fps) {
    g_web_fps_mode = (fps >= 60u) ? 60u : 30u;
}

/* ---- Legacy compatibility aliases ---- */
__attribute__((export_name("psz_web_fb_top_ptr")))
uint32_t psz_web_fb_top_ptr(void) { return (uint32_t)(uintptr_t)g_fb_eng0_hd; }

__attribute__((export_name("psz_web_fb_bot_ptr")))
uint32_t psz_web_fb_bot_ptr(void) { return (uint32_t)(uintptr_t)g_fb_eng1_rgba; }

/* Sample the native actor before the room-change trigger. Its position is in
 * unrotated stage coordinates. The field links and locks use map directions. */
static int32_t arca_lx, arca_ly, arca_rx;
extern u32 w2c_psz__game_FUN_0203d388(w2c_psz__game *, u32, u32);
extern u32 w2c_psz__game_FUN_02032f3c(w2c_psz__game *, u32, u32, u32);
__attribute__((export_name("psz_web_arca_actor")))
uint32_t psz_web_arca_actor(void) {
    static int32_t out[6];
    if (!g_booted || g_web_gamestate != 1 || !g_web_arm9_ptr) return 0;
    wasm_rt_memory_t *m = w2c_psz__game_memory(&g_game_inst);
    if ((uint64_t)g_web_arm9_ptr + 0x10e250u > m->size) return 0;
    u32 stage = rd32(m->data, g_web_arm9_ptr + 0x108c64u);
    u32 actor = rd32(m->data, g_web_arm9_ptr + 0x108d04u);
    if (!stage || !actor || (uint64_t)actor + 0xc4 > m->size ||
        (uint64_t)stage + 23 > m->size || rd32(m->data, stage + 8) ||
        m->data[stage + 20] != 1) return 0;
    u32 room = m->data[stage + 22];
    if (room >= 20) return 0;
    out[0] = rd32(m->data, actor + 0x9c);
    out[1] = rd32(m->data, actor + 0xa4);
    out[2] = 0;
    for (u32 dir = 0; dir < 4; dir++)
        if (!w2c_psz__game_FUN_02032f3c(&g_game_inst, stage, room, dir))
            out[2] |= 1 << dir;
    /* Sample local camera up without adding the analog movement angle.
     * Restore the raw stick through the same deadzone function before stepping. */
    w2c_psz__game_psz_port_set_analog(&g_game_inst, 0, 0, 0);
    out[3] = w2c_psz__game_FUN_0203d388(&g_game_inst, 0, 64);
    w2c_psz__game_psz_port_set_analog(&g_game_inst, arca_lx, arca_ly, arca_rx);
    out[4] = rd32(m->data, actor + 0xa0);
    /* Preserve the six-word header used by the field view. Native combat
     * owns every frame with live enemies, including offscreen enemies. */
    out[5] = 0;
    u32 wm = rd32(m->data, g_web_arm9_ptr + 0x10e24cu);
    if (wm && (uint64_t)wm + 104 <= m->size && rd32(m->data,wm+92)==2) {
        u32 sub = rd32(m->data, wm+100);
        if (sub && (uint64_t)sub+36 <= m->size && rd32(m->data,sub)==4) {
            for (unsigned i=0;i<8;i++) {
                u32 e=rd32(m->data,sub+4+i*4);
                if (!e || (uint64_t)e+72>m->size || (rd32(m->data,e+8)&1) ||
                    (int32_t)rd32(m->data,e+52)<=0) continue;
                out[5]++;
            }
        }
    }
    return (u32)(uintptr_t)out;
}

/* Local FX32 position, yaw, active connector and the current door states.
 * Reading the map must not touch the analog input or camera. */
__attribute__((export_name("psz_web_arca_map")))
uint32_t psz_web_arca_map(void) {
    static int32_t out[5];
    if (!native_field_enabled || !g_booted || g_web_gamestate != 1 || !g_web_arm9_ptr) return 0;
    wasm_rt_memory_t *m = w2c_psz__game_memory(&g_game_inst);
    u32 stage = rd32(m->data, g_web_arm9_ptr + 0x108c64u);
    u32 actor = rd32(m->data, g_web_arm9_ptr + 0x108d04u);
    if (!stage || !actor || (uint64_t)stage + 44 > m->size || (uint64_t)actor + 196 > m->size ||
        m->data[stage + 20] != 1 || rd32(m->data, stage + 8) || (rd32(m->data, stage + 36) != 6 && rd32(m->data, stage + 36) != 4 && rd32(m->data, stage + 36) != 7))
        return 0;
    u32 id = m->data[stage + 22];
    if (!id || id >= 20) return 0;
    out[0] = rd32(m->data, actor + 0x9c);
    out[1] = rd32(m->data, actor + 0xa4);
    out[2] = rd32(m->data, actor + 0xc0) & 0xffff;
    out[3] = arca_current();
    /* The overview is a regular grid. Blend Makara's lateral offset
     * into the room interior so the two ends share the same map line. */
    if (out[3] && m->data[stage + 36] == 4) {
        int dx = ((out[3] >> 1) & 3) - 1, dz = ((out[3] >> 3) & 3) - 1;
        int t = (out[3] >> 6) - 11 * 256;
        if (t < 0) t = 0;
        if (t > 11 * 256) t = 11 * 256;
        int offset = (int8_t)(link_shape() >> 8) * 1024 * t / (11 * 256);
        out[0] -= dz * offset;
        out[1] += dx * offset;
    }
    out[4] = 0;
    for (u32 d = 0; d < 4; ++d) {
        u32 lock = w2c_psz__game_FUN_02032f3c(&g_game_inst, stage, id, d);
        out[4] |= (lock > 1 ? 3 : lock + 1) << (d * 2);
    }
    return (uint32_t)(uintptr_t)out;
}

/* Single-player test launcher only. Use the active profile, never a fixed
 * save slot. The browser redirects all writes to a disposable save copy. */
extern u32 w2c_psz__game_FUN_02086e3c(w2c_psz__game *);
extern u32 w2c_psz__game_FUN_020870c4(w2c_psz__game *, u32);
extern u32 w2c_psz__game_FUN_02087138(w2c_psz__game *, u32);

__attribute__((export_name("psz_web_field_boost")))
uint32_t psz_web_field_boost(void) {
    if (!g_booted || g_web_gamestate != 1 || !g_web_arm9_ptr) return 0;
    wasm_rt_memory_t *m = w2c_psz__game_memory(&g_game_inst);
    if ((uint64_t)g_web_arm9_ptr + 0x108d08u > m->size) return 0;
    u32 stage = rd32(m->data, g_web_arm9_ptr + 0x108c64u);
    if (!stage || (uint64_t)stage + 23 > m->size || rd32(m->data, stage + 8) ||
        !rd32(m->data, g_web_arm9_ptr + 0x108d04u)) return 0;
    u32 sm = w2c_psz__game_FUN_02086e3c(&g_game_inst);
    if (!sm || !w2c_psz__game_FUN_02087138(&g_game_inst, sm)) return 0;
    u32 slot = w2c_psz__game_FUN_020870c4(&g_game_inst, sm);
    if (!slot || (uint64_t)slot + 0xd54 > m->size) return 0;
    uint8_t *profile = m->data + slot;
    /* quest_counter_single.rel, Free Field rows +44. Preserve story flags. */
    for (unsigned bit = 43; bit <= 49; ++bit)
        profile[0xd4c + bit / 8] |= (uint8_t)(1u << (bit % 8));
    for (unsigned i = 0; i < 100 && profile[86] < 100; ++i) {
        unsigned before = profile[86];
        if (w2c_psz__game_psz_port_dev_action(&g_game_inst, 2) <= before) break;
    }
    w2c_psz__game_psz_port_set_dev_opts(&g_game_inst, 1, 1, 1);
    w2c_psz__game_psz_port_dev_action(&g_game_inst, 4);
    return profile[86];
}

__attribute__((export_name("psz_web_set_debug")))
void psz_web_set_debug(uint32_t one_hit, uint32_t turbo, uint32_t kill_wave) {
    g_env.dbg_one_hit = (int)(one_hit != 0);
    g_env.dbg_turbo = (int)(turbo != 0);
    g_env.dbg_kill_wave = (int)(kill_wave != 0);
}

__attribute__((export_name("psz_web_init")))
int32_t psz_web_init(uint32_t rom_size) {
    if (rom_size < 0x100000u) return -1;
    memset(&g_env, 0, sizeof(g_env));
    memset(&g_game_inst, 0, sizeof(g_game_inst));
    g_env.game = &g_game_inst;
    g_env.rom_size = rom_size;
    g_env.cur_keyinput = 0x03ffu;
    g_env.cur_keyxy = 0x2c00u;
    g_env.t0_ms = js_now_ms();

    wasm_rt_init();
    gx_init();
    psz_gpu_init_backend(g_web_want_gpu ? PSZ_GPU_WEBGL : PSZ_GPU_SOFTWARE, 0);
    gx_set_viewport_mode((int)g_web_res_scale, (int)g_web_base_w);
    wasm2c_psz__game_instantiate(&g_game_inst, &g_env);
    wasm_rt_memory_t *m = w2c_psz__game_memory(&g_game_inst);

    /* 1. Read DS ROM header -> 0x027ffe00 */
    uint8_t hdr[0x170];
    js_rom_read(0u, (uint32_t)(uintptr_t)hdr, sizeof(hdr));
    if (memcmp(hdr + 0x0c, "C24E", 4) != 0) return -2;
    memcpy(m->data + DS_HEADER_BASE, hdr, sizeof(hdr));

    uint32_t arm9_off  = rd32(hdr, 0x20);
    uint32_t arm9_ram  = rd32(hdr, 0x28);
    uint32_t arm9_size = rd32(hdr, 0x2c);
    g_env.fnt_off      = rd32(hdr, 0x40);
    g_env.fnt_sz       = rd32(hdr, 0x44);
    g_env.fat_off      = rd32(hdr, 0x48);
    g_env.fat_sz       = rd32(hdr, 0x4c);
    uint32_t ov9_off   = rd32(hdr, 0x50);
    uint32_t ov9_sz    = rd32(hdr, 0x54);
    uint32_t num_ov    = ov9_sz / 32u;

    if (g_env.fnt_sz > MAX_FNT_BYTES || g_env.fat_sz > MAX_FAT_BYTES) return -3;
    js_rom_read(g_env.fnt_off, (uint32_t)(uintptr_t)g_fnt_buf, g_env.fnt_sz);
    js_rom_read(g_env.fat_off, (uint32_t)(uintptr_t)g_fat_buf, g_env.fat_sz);

    /* 2. BLZ-decompress ARM9 binary into arena 0 (clamped to static size 0x101880) */
    psz_web_scratch_reset();
    u32 a0_ptr = w2c_psz__game_psz_port_arena_ptr(&g_game_inst, 0);
    u32 a0_rsz = w2c_psz__game_psz_port_arena_rom_size(&g_game_inst, 0);
    u32 a0_tsz = w2c_psz__game_psz_port_arena_total_size(&g_game_inst, 0);
    memset(m->data + a0_ptr, 0, a0_tsz);
    uint8_t *raw_arm9 = (uint8_t *)malloc(arm9_size);
    if (!raw_arm9) return -4;
    js_rom_read(arm9_off, (uint32_t)(uintptr_t)raw_arm9, arm9_size);
    uint32_t comp_end = 0;
    for (uint32_t k = 0x20; k + 0x20 < arm9_size && k < 0x4000; k += 4) {
        if (rd32(raw_arm9, k) == 0xdec00621u) {
            comp_end = rd32(raw_arm9, k - 0x10);
            break;
        }
    }
    size_t dec_arm9_len = arm9_size;
    uint8_t *dec_arm9 = NULL;
    if (comp_end > arm9_ram) {
        size_t clen = ((comp_end - arm9_ram) <= arm9_size) ? (size_t)(comp_end - arm9_ram) : (size_t)arm9_size;
        dec_arm9 = blz_decompress(raw_arm9, clen, &dec_arm9_len);
    } else {
        dec_arm9 = raw_arm9;
    }
    if (!dec_arm9 || dec_arm9_len < a0_rsz || a0_rsz > a0_tsz) return -5;
    memcpy(m->data + a0_ptr, dec_arm9, a0_rsz);
    w2c_psz__game_psz_port_set_arena_meta(&g_game_inst, 0u, a0_rsz, a0_tsz - a0_rsz, 0u, 0u);

    /* 3. BLZ-decompress all 32 overlays -> arenas 1..32 */
    uint8_t ov_tbl[32 * 32];
    if (num_ov > 32) num_ov = 32;
    js_rom_read(ov9_off, (uint32_t)(uintptr_t)ov_tbl, num_ov * 32u);
    u32 count = w2c_psz__game_psz_port_arena_count(&g_game_inst);
    for (uint32_t i = 0; i < num_ov && (i + 1u) < count; i++) {
        uint32_t oid    = rd32(ov_tbl, i * 32u + 0);
        uint32_t rsz    = rd32(ov_tbl, i * 32u + 8);
        uint32_t bsz    = rd32(ov_tbl, i * 32u + 12);
        uint32_t ctor_s = rd32(ov_tbl, i * 32u + 16);
        uint32_t ctor_e = rd32(ov_tbl, i * 32u + 20);
        uint32_t fid    = rd32(ov_tbl, i * 32u + 24);
        uint32_t flags  = rd32(ov_tbl, i * 32u + 28);
        if (oid + 1u >= count) continue;
        u32 ptr = w2c_psz__game_psz_port_arena_ptr(&g_game_inst, oid + 1u);
        u32 tsz = w2c_psz__game_psz_port_arena_total_size(&g_game_inst, oid + 1u);
        if ((uint64_t)rsz + bsz > tsz) return -6;
        memset(m->data + ptr, 0, tsz);
        uint32_t fo = 0, raw_len = 0;
        if (!rom_fid_bounds(&g_env, fid, &fo, &raw_len)) return -7;
        psz_web_scratch_reset();
        uint8_t *raw_ov = (uint8_t *)malloc(raw_len);
        if (!raw_ov) return -8;
        js_rom_read(fo, (uint32_t)(uintptr_t)raw_ov, raw_len);
        if (flags & 0x01000000u) {
            uint32_t csz = flags & 0x00ffffffu;
            size_t dlen = 0;
            uint8_t *dec = blz_decompress(raw_ov, csz <= raw_len ? csz : raw_len, &dlen);
            if (!dec || dlen < rsz) return -9;
            memcpy(m->data + ptr, dec, rsz);
        } else {
            memcpy(m->data + ptr, raw_ov, rsz <= raw_len ? rsz : raw_len);
        }
        w2c_psz__game_psz_port_set_arena_meta(&g_game_inst, oid + 1u, rsz, bsz, ctor_s, ctor_e);
    }

    /* Default DS I/O register states */
    m->data[DS_IO_BASE + 0x304 + 0] = 0x0f;
    m->data[DS_IO_BASE + 0x304 + 1] = 0x82;
    m->data[DS_KEYINPUT_ADDR + 0] = 0xff;
    m->data[DS_KEYINPUT_ADDR + 1] = 0x03;
    m->data[DS_KEYXY_ADDR + 0] = 0x00;
    m->data[DS_KEYXY_ADDR + 1] = 0x2c;

    /* 4. Apply all runtime data/vtable/dispatch relocations & boot! */
    w2c_psz__game_psz_port_apply_relocs(&g_game_inst);
    g_web_arm9_ptr = w2c_psz__game_psz_port_arena_ptr(&g_game_inst, 0);
    {
        double ms = js_now_ms();
        uint64_t us = (uint64_t)(ms * 1000.0);
        psz_ds_update_entropy(m->data, (uint64_t)(ms / 1000.0), us, 0u, 1);
    }
    web_log_str("[web] Runtime relocations applied; booting Phantasy Star Zero...");
    u32 ok = w2c_psz__game_psz_boot_init(&g_game_inst);
    g_booted = (ok == 1u);
    return g_booted ? 1 : -10;
}

__attribute__((export_name("psz_web_set_analog")))
void psz_web_set_analog(int32_t lx, int32_t ly, int32_t rx) {
    if (!g_booted) return;
    arca_lx = lx; arca_ly = ly; arca_rx = rx;
    w2c_psz__game_psz_port_set_analog(&g_game_inst, (u32)lx, (u32)ly, (u32)rx);
}

__attribute__((export_name("psz_web_set_camera_opts")))
void psz_web_set_camera_opts(int32_t auto_follow, int32_t rstick_sens) {
    if (!g_booted) return;
    w2c_psz__game_psz_port_set_camera_opts(&g_game_inst, (u32)auto_follow, (u32)rstick_sens);
}

__attribute__((export_name("psz_web_set_control_opts")))
void psz_web_set_control_opts(int32_t confirm_south, int32_t live_menu_walk) {
    if (!g_booted) return;
    w2c_psz__game_psz_port_set_control_opts(&g_game_inst, (u32)confirm_south, (u32)live_menu_walk);
}

__attribute__((export_name("psz_web_set_save_page")))
void psz_web_set_save_page(int32_t page) {
    if (!g_booted) return;
    w2c_psz__game_psz_port_set_save_page(&g_game_inst, (u32)page);
}

__attribute__((export_name("psz_web_set_extra_btns")))
void psz_web_set_extra_btns(uint32_t mask) {
    if (!g_booted) return;
    w2c_psz__game_psz_port_set_extra_btns(&g_game_inst, (u32)mask);
}

__attribute__((export_name("psz_web_consume_options_request")))
uint32_t psz_web_consume_options_request(void) {
    if (!g_booted) return 0u;
    return w2c_psz__game_psz_port_consume_options_request(&g_game_inst);
}

__attribute__((export_name("psz_web_step_frame")))
uint32_t psz_web_step_frame(uint32_t keyinput_lo, uint32_t keyxy_hi,
                            uint32_t touch_x, uint32_t touch_y, uint32_t touch_down) {
    if (!g_booted) return 0;
    g_env.cur_keyinput = (uint16_t)(keyinput_lo & 0x03ffu);
    g_env.cur_keyxy = (uint16_t)(keyxy_hi & 0xffffu);
    g_env.touch_x = (uint16_t)touch_x;
    g_env.touch_y = (uint16_t)touch_y;
    g_env.touch_down = (uint16_t)(touch_down ? 1u : 0u);
    {
        wasm_rt_memory_t *m = w2c_psz__game_memory(g_env.game);
        m->data[DS_KEYINPUT_ADDR + 0] = (uint8_t)(g_env.cur_keyinput & 0xffu);
        m->data[DS_KEYINPUT_ADDR + 1] = (uint8_t)(g_env.cur_keyinput >> 8);
        m->data[DS_KEYXY_ADDR + 0]    = (uint8_t)(g_env.cur_keyxy & 0xffu);
        m->data[DS_KEYXY_ADDR + 1]    = (uint8_t)(g_env.cur_keyxy >> 8);
    }
    g_env.vblank_pumped_this_frame = 0;

    if(native_field_enabled) w2c_psz__game_psz_arca_tick(&g_game_inst);
    arca_refresh=1;
    u32 cont = w2c_psz__game_psz_boot_frame(&g_game_inst);
    if (!g_env.vblank_pumped_this_frame) {
        g_web_gpu_cur_slot = 0;
        pump_input_and_render(&g_env);
        g_web_gpu_slot_alias1 = 0;
    }
    if (!cont) return 0;
    return g_env.vblank_pumped_this_frame > 0 ? (uint32_t)g_env.vblank_pumped_this_frame : 1u;
}
