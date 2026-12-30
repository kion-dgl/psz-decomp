/* Native PS Vita (arm-vita-eabi) Host for Phantasy Star Zero — Single-Screen Edition (BYO ROM).
 *
 * Hardware-accelerated SceGxm 3D + 2D renderer (960x544 native resolution, zero libshacccg.suprx),
 * streams the retail USA .nds ROM (C24E) from ux0:data/psz/ without loading 128 MiB into RAM,
 * synthesizes 48 kHz stereo BGM + SE via SceAudioOut on Core 1, and presents the complete
 * Single-Screen UI (Title, Select File, Char Create, Native Field HUD[0], PSO L-Frame Start Menu
 * + Submenus, Unified Seamless Shops, and Widescreen Visual Novel).
 */
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <psp2/audioout.h>
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/gxm.h>
#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#include <psp2/touch.h>

#include "wasm-rt.h"
#include "psz_game.h"
#define GX_MAX_SCALE 2
#define PSZ_AUDIO_RATE 48000
#define PSZ_GX_HW_BACKEND 1
#include "psz_gx3d.h"
#include "vita_gxm.h"
#include "psz_audio.h"
#include "psz_frontend_state.h"
void psz_vita_log(const char *msg);
#define PSZ_VWS_LOG(msg) psz_vita_log(msg)
#include "vita_ws.h"
#include "psz_field_map.h"
#include "psz_shop_state.h"
#include "psz_submenu_state.h"
#include "psz_rom_icons.h"

#define VITA_W      960
#define VITA_H      544
#define VITA_STRIDE 1024

#define DS_W 256
#define DS_H 192
#define DS_IO_BASE       0x04000000u
#define DS_PAL_BASE      0x05000000u
#define DS_VRAM_BASE     0x06000000u
#define DS_OAM_BASE      0x07000000u
#define DS_HEADER_BASE   0x027ffe00u
#define DS_KEYXY_ADDR    0x027fffa8u
#define DS_KEYINPUT_ADDR 0x04000130u

#define MAX_FNT_BYTES (256u * 1024u)
#define MAX_FAT_BYTES (256u * 1024u)
#define MAX_OPEN_FILES 64
#define SAVE_BYTES      65536u
#define SAVE_EXT_BYTES  131072u
#define AUDIO_SAMPLES 1024

#define PSZ_DATA_DIR      "ux0:data/psz"
#define PSZ_SAVE_PATH     "ux0:data/psz/psz_save.sav"
#define PSZ_SAVE_EXT_PATH "ux0:data/psz/psz_save_ext.sav"
#define PSZ_LOG_PATH      "ux0:data/psz/psz_vita.log"
#define PSZ_CFG_PATH      "ux0:data/psz/psz_vita.cfg"

typedef struct {
    int in_use;
    uint32_t rom_off;
    uint32_t size;
    uint32_t pos;
} OpenFile;

struct w2c_env {
    w2c_psz__game *game;
    SceUID rom_fd;
    uint32_t rom_size;
    uint32_t fnt_off, fnt_sz;
    uint32_t fat_off, fat_sz;
    uint32_t rom_seek_pos;
    uint64_t frame_count;
    uint64_t t0_us;
    int vblank_pumped_this_frame;
    uint16_t cur_keyinput;
    uint16_t cur_keyxy;
    uint16_t touch_x, touch_y, touch_down;
};

static struct w2c_env g_env;
static w2c_psz__game  g_game_inst;
static uint8_t  g_fnt_buf[MAX_FNT_BYTES];
static uint8_t  g_fat_buf[MAX_FAT_BYTES];
static uint8_t  g_save_buf[SAVE_BYTES];
static uint8_t  g_save_ext_buf[SAVE_EXT_BYTES];
static int      g_save_dirty = 0;
static int      g_save_ext_dirty = 0;

static uint32_t g_fb_eng1_rgba[DS_W * DS_H];
static uint32_t g_tmp_behind[DS_W * DS_H];
static uint32_t g_tmp_front[DS_W * DS_H];
static uint32_t g_studio_bg_rgba[344 * DS_H];
static int      g_studio_bg_starry = -1;

static uint32_t g_res_scale = 1u; /* Native 960x544 SceGxm 3D; SELECT+R toggles filter/indicator */
static uint32_t g_base_w    = 340u;
static uint32_t g_fps_mode  = 30u;
static uint32_t g_swap_lcd  = 1u;
static uint32_t g_single_swapped = 0u;
static uint32_t g_arm9_ptr  = 0u;
static int32_t  g_gamestate = -1;
static int      g_pso_info_page = 0;
static PszFrontendUiState g_fe;
static PszFieldMapState   g_fmap;
static PszShopUiState     g_shop_ui;
static PszSubmenuUiState  g_sub_ui;

static uint64_t  g_last_present_us = 0;
static uint32_t  g_render_us_avg   = 0;
static uint32_t  g_cdram_us_avg    = 0;
static uint32_t  g_gx_us_avg       = 0;
static uint32_t  g_game_us_avg     = 0;
static uint32_t  g_gx_us_frame     = 0;
static uint32_t  g_pres_us_frame   = 0;
static uint32_t  g_aud_mix_us_avg  = 0;
static uint32_t  g_aud_callbacks   = 0;
static uint64_t  g_fps_win_t0      = 0;
static uint32_t  g_fps_win_frames  = 0;
static uint32_t  g_fps_tenths      = 0;
static int       g_show_fps        = 1;
static int       g_swap_xo         = 0; /* 0: Western (X=Confirm+Interact, O=Cancel), 1: Japanese (O=Confirm+Interact, X=Cancel) */
static int       g_live_menu_walk  = 1; /* 1: PSO/PSU-style left-stick walk while navigating open menus with D-Pad (ON by default) */
static int       g_cam_auto_follow = 1; /* 1: classic auto-follow behind movement, 0: free manual camera */
static int       g_cam_rstick_sens = 100; /* 50..200% right-stick orbit speed */
static int       g_rear_touch_dodge = 1; /* 1: back touchpad left half triggers L2 dodge roll (#103) */
static int       g_skip_intro      = 0; /* 1: auto-skip GS 14 boot logos straight to Title Screen */
static int       g_skip_intro_done = 0;
static int       g_vita_in_game_opt = 0; /* 1: Port Settings overlay opened via TRIANGLE from Start Menu */
static int       g_vita_opt_cur    = 0;
static int       g_vita_opt_tab    = 0; /* 0: Settings, 1: Dev Tools (only when ux0:data/psz/dev.flag exists) */
static int       g_dev_mode        = 0; /* 1 only when ux0:data/psz/dev.flag exists (hidden in public builds) */
static int       g_dev_exp_mult    = 1; /* 1, 5, 20, 100 */
static int       g_dev_god_mode    = 0; /* 0/1 infinite HP */
static int       g_dev_inf_pp      = 0; /* 0/1 infinite PP */
static int       g_prev_gs_for_opt = -1;
static int       g_select_combo    = 0;
static int       g_toast_frames    = 0;
static char      g_toast_msg[64]   = {0};
static int       g_autotest_active = 0;

static void vita_cfg_load(void) {
    SceUID fd = sceIoOpen(PSZ_CFG_PATH, SCE_O_RDONLY, 0);
    if (fd < 0) return;
    char buf[256];
    int n = sceIoRead(fd, buf, sizeof(buf) - 1);
    sceIoClose(fd);
    if (n <= 0) return;
    buf[n] = '\0';
    int v;
    const char *p;
    if ((p = strstr(buf, "swap_xo=")) != NULL && sscanf(p + 8, "%d", &v) == 1) {
        g_swap_xo = v ? 1 : 0;
    }
    if ((p = strstr(buf, "live_menu_walk_v2=")) != NULL && sscanf(p + 18, "%d", &v) == 1) {
        g_live_menu_walk = v ? 1 : 0;
    }
    if ((p = strstr(buf, "show_fps=")) != NULL && sscanf(p + 9, "%d", &v) == 1) {
        g_show_fps = v ? 1 : 0;
    }
    if ((p = strstr(buf, "skip_intro=")) != NULL && sscanf(p + 11, "%d", &v) == 1) {
        g_skip_intro = v ? 1 : 0;
    }
    if ((p = strstr(buf, "cam_auto_follow=")) != NULL && sscanf(p + 16, "%d", &v) == 1) {
        g_cam_auto_follow = v ? 1 : 0;
    }
    if ((p = strstr(buf, "cam_rstick_sens=")) != NULL && sscanf(p + 16, "%d", &v) == 1) {
        if (v >= 50 && v <= 200) g_cam_rstick_sens = v;
    }
    if ((p = strstr(buf, "rear_touch_dodge=")) != NULL && sscanf(p + 17, "%d", &v) == 1) {
        g_rear_touch_dodge = v ? 1 : 0;
    }
    if (g_dev_mode) {
        if ((p = strstr(buf, "dev_exp_mult=")) != NULL && sscanf(p + 13, "%d", &v) == 1) {
            if (v == 1 || v == 5 || v == 20 || v == 100) g_dev_exp_mult = v;
        }
        if ((p = strstr(buf, "dev_god_mode=")) != NULL && sscanf(p + 13, "%d", &v) == 1) {
            g_dev_god_mode = v ? 1 : 0;
        }
        if ((p = strstr(buf, "dev_inf_pp=")) != NULL && sscanf(p + 11, "%d", &v) == 1) {
            g_dev_inf_pp = v ? 1 : 0;
        }
    }
}

static void vita_cfg_save(void) {
    SceUID fd = sceIoOpen(PSZ_CFG_PATH, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    if (fd < 0) return;
    char buf[384];
    int n;
    if (g_dev_mode) {
        n = snprintf(buf, sizeof(buf),
                     "swap_xo=%d\nlive_menu_walk_v2=%d\nshow_fps=%d\nskip_intro=%d\ncam_auto_follow=%d\ncam_rstick_sens=%d\nrear_touch_dodge=%d\n"
                     "dev_exp_mult=%d\ndev_god_mode=%d\ndev_inf_pp=%d\n",
                     g_swap_xo, g_live_menu_walk, g_show_fps, g_skip_intro, g_cam_auto_follow, g_cam_rstick_sens, g_rear_touch_dodge,
                     g_dev_exp_mult, g_dev_god_mode, g_dev_inf_pp);
    } else {
        n = snprintf(buf, sizeof(buf), "swap_xo=%d\nlive_menu_walk_v2=%d\nshow_fps=%d\nskip_intro=%d\ncam_auto_follow=%d\ncam_rstick_sens=%d\nrear_touch_dodge=%d\n",
                     g_swap_xo, g_live_menu_walk, g_show_fps, g_skip_intro, g_cam_auto_follow, g_cam_rstick_sens, g_rear_touch_dodge);
    }
    if (n > 0) sceIoWrite(fd, buf, (SceSize)n);
    sceIoClose(fd);
}
static int       g_autotest_stage  = 0;
static int       g_autotest_timer  = 0;
static int       g_autotest_in_st  = 0;
static int       g_autotest_shot   = 0;
static const char *g_pending_shot_tag = NULL;

void psz_vita_log(const char *msg);

static void vita_dump_fb_raw_now(const char *tag) {
    if (!g_gxm.inited || !tag) return;
    const uint32_t *src = (const uint32_t *)g_gxm.disp_data[g_gxm.front_idx];
    if (!src) return;
    char path[256];
    snprintf(path, sizeof(path), "%s/shot_%02d_%s.raw", PSZ_DATA_DIR, g_autotest_shot++, tag);
    SceUID fd = sceIoOpen(path, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
    uint32_t nz = 0;
    if (fd >= 0) {
        static uint32_t row_buf[VITA_W];
        for (int y = 0; y < VITA_H; y++) {
            memcpy(row_buf, src + y * VITA_STRIDE, VITA_W * sizeof(uint32_t));
            if (y == 272) { for (int x = 0; x < VITA_W; x++) if (row_buf[x] & 0xffffffu) nz++; }
            sceIoWrite(fd, row_buf, VITA_W * sizeof(uint32_t));
        }
        sceIoClose(fd);
    }
    char msg[260];
    snprintf(msg, sizeof(msg),
             "[autotest] SHOT=%02d_%s gs=%d page=%d cur=%d sub=%d hud=%d sm_cnt=%d gm_us=%u gx_us=%u ren_us=%u aud_cb=%u mix_us=%u tri=%u tex_up=%u fps=%u.%u nz=%u\n",
             g_autotest_shot - 1, tag, g_fe.gs, g_fe.page_id, g_fe.cursor, g_fe.sub_cursor, g_fe.hud_id, g_fe.sm_count,
             g_game_us_avg, g_gx_us_avg, g_render_us_avg, g_aud_callbacks, g_aud_mix_us_avg,
             g_gx.tri_drawn_last, g_gxm.dbg_tex_uploads, g_fps_tenths / 10u, g_fps_tenths % 10u, nz);
    psz_vita_log(msg);
}

static void vita_dump_fb_raw(const char *tag) {
    g_pending_shot_tag = tag;
}

/* Audio thread state */
static volatile int g_running = 1;
static SceUID g_aud_thread = -1;
static SceUID g_aud_mtx = -1;
static int16_t g_aud_pcm[2][AUDIO_SAMPLES * 2];

/* Logging to ux0:data/psz/psz_vita.log */
void psz_vita_log(const char *msg) {
    if (!msg) return;
    SceUID fd = sceIoOpen(PSZ_LOG_PATH, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_APPEND, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, msg, (SceSize)strlen(msg));
        sceIoClose(fd);
    }
}

void psz_log_call_indirect_fail(unsigned int idx, unsigned int table_size) {
    char buf[96];
    snprintf(buf, sizeof(buf), "[CALL_INDIRECT FAIL] idx=%u table=%u\n", idx, table_size);
    psz_vita_log(buf);
}

static inline uint32_t vita_rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
}

static inline uint32_t argb_to_rgba(uint32_t p) {
    return (p & 0xff00ff00u) | ((p & 0xffu) << 16) | ((p >> 16) & 0xffu);
}

static inline uint32_t rgb555_to_argb8888(uint16_t c) {
    uint32_t r5 = c & 31u;
    uint32_t g5 = (c >> 5) & 31u;
    uint32_t b5 = (c >> 10) & 31u;
    uint32_t r = (r5 << 3) | (r5 >> 2);
    uint32_t g = (g5 << 3) | (g5 >> 2);
    uint32_t b = (b5 << 3) | (b5 >> 2);
    return 0xff000000u | (r << 16) | (g << 8) | b;
}

static inline uint32_t rgb555_to_abgr8888(uint16_t c) {
    uint32_t r5 = c & 31u;
    uint32_t g5 = (c >> 5) & 31u;
    uint32_t b5 = (c >> 10) & 31u;
    uint32_t r = (r5 << 3) | (r5 >> 2);
    uint32_t g = (g5 << 3) | (g5 >> 2);
    uint32_t b = (b5 << 3) | (b5 >> 2);
    return 0xff000000u | (b << 16) | (g << 8) | r;
}

static inline uint16_t rd16(const uint8_t *m, uint32_t addr) {
    return (uint16_t)m[addr] | ((uint16_t)m[addr + 1] << 8);
}

static inline uint32_t rd32(const uint8_t *m, uint32_t addr) {
    return (uint32_t)m[addr] | ((uint32_t)m[addr + 1] << 8) |
           ((uint32_t)m[addr + 2] << 16) | ((uint32_t)m[addr + 3] << 24);
}

static inline uint8_t *mem_ptr(struct w2c_env *env, uint32_t addr) {
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    if (addr >= m->size) return NULL;
    return m->data + addr;
}

static int vita_rom_read(struct w2c_env *env, uint32_t off, void *dst, uint32_t len) {
    if (env->rom_fd < 0 || off >= env->rom_size || len == 0) return 0;
    if (off + len > env->rom_size) len = env->rom_size - off;
    int got = sceIoPread(env->rom_fd, dst, (SceSize)len, (SceOff)off);
    return got > 0 ? got : 0;
}

static void vita_save_load(void) {
    memset(g_save_buf, 0xff, sizeof(g_save_buf));
    memset(g_save_ext_buf, 0xff, sizeof(g_save_ext_buf));
    SceUID fd = sceIoOpen(PSZ_SAVE_PATH, SCE_O_RDONLY, 0);
    if (fd >= 0) {
        sceIoRead(fd, g_save_buf, sizeof(g_save_buf));
        sceIoClose(fd);
    }
    fd = sceIoOpen(PSZ_SAVE_EXT_PATH, SCE_O_RDONLY, 0);
    if (fd >= 0) {
        sceIoRead(fd, g_save_ext_buf, sizeof(g_save_ext_buf));
        sceIoClose(fd);
    }
}

static void vita_save_flush(void) {
    if (g_save_dirty) {
        SceUID fd = sceIoOpen(PSZ_SAVE_PATH, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
        if (fd >= 0) {
            sceIoWrite(fd, g_save_buf, sizeof(g_save_buf));
            sceIoClose(fd);
            g_save_dirty = 0;
        }
    }
    if (g_save_ext_dirty) {
        SceUID fd = sceIoOpen(PSZ_SAVE_EXT_PATH, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0777);
        if (fd >= 0) {
            sceIoWrite(fd, g_save_ext_buf, sizeof(g_save_ext_buf));
            sceIoClose(fd);
            g_save_ext_dirty = 0;
        }
    }
}

/* ---- Compact 5x7 uppercase/symbol bitmap font (ASCII 32..95) ---- */
static const uint8_t k_font5x7[64][7] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00}, {0x04,0x04,0x04,0x04,0x04,0x00,0x04},
    {0x0A,0x0A,0x00,0x00,0x00,0x00,0x00}, {0x0A,0x1F,0x0A,0x0A,0x1F,0x0A,0x00},
    {0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04}, {0x18,0x19,0x02,0x04,0x08,0x13,0x03},
    {0x0C,0x12,0x14,0x08,0x15,0x12,0x0D}, {0x04,0x04,0x00,0x00,0x00,0x00,0x00},
    {0x02,0x04,0x08,0x08,0x08,0x04,0x02}, {0x08,0x04,0x02,0x02,0x02,0x04,0x08},
    {0x00,0x0A,0x04,0x1F,0x04,0x0A,0x00}, {0x00,0x04,0x04,0x1F,0x04,0x04,0x00},
    {0x00,0x00,0x00,0x00,0x04,0x04,0x08}, {0x00,0x00,0x00,0x1F,0x00,0x00,0x00},
    {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C}, {0x01,0x02,0x02,0x04,0x08,0x08,0x10},
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E},
    {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}, {0x1F,0x02,0x04,0x06,0x01,0x11,0x0E},
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E},
    {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, {0x1F,0x01,0x02,0x04,0x08,0x08,0x08},
    {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C},
    {0x00,0x0C,0x0C,0x00,0x0C,0x0C,0x00}, {0x00,0x0C,0x0C,0x00,0x0C,0x04,0x08},
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02}, {0x00,0x00,0x1F,0x00,0x1F,0x00,0x00},
    {0x08,0x04,0x02,0x01,0x02,0x04,0x08}, {0x0E,0x11,0x01,0x06,0x04,0x00,0x04},
    {0x0E,0x11,0x17,0x15,0x17,0x10,0x0E}, {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11},
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E},
    {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}, {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F},
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F},
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E},
    {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, {0x11,0x12,0x14,0x18,0x14,0x12,0x11},
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, {0x11,0x1B,0x15,0x15,0x11,0x11,0x11},
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E},
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D},
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E},
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, {0x11,0x11,0x11,0x11,0x11,0x11,0x0E},
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, {0x11,0x11,0x11,0x15,0x15,0x1B,0x11},
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, {0x11,0x11,0x0A,0x04,0x04,0x04,0x04},
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, {0x0E,0x08,0x08,0x08,0x08,0x08,0x0E},
    {0x10,0x08,0x08,0x04,0x02,0x02,0x01}, {0x0E,0x02,0x02,0x02,0x02,0x02,0x0E},
    {0x04,0x0A,0x11,0x00,0x00,0x00,0x00}, {0x00,0x00,0x00,0x00,0x00,0x00,0x1F}
};

/* ---- Hardware SceGxm 960x544 2D Drawing Primitives (0% CPU pixel work!) ---- */
static void fb_fill_rect(uint32_t *fb, int x, int y, int w, int h,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    (void)fb;
    if (a == 0 || w <= 0 || h <= 0) return;
    gxm_push_2d_quad(&g_gxm.white_tex, a < 255,
                     (float)x, (float)y, (float)w, (float)h,
                     0.25f, 0.25f, 0.75f, 0.75f, vita_rgba(r, g, b, a));
}

static void fb_draw_rect(uint32_t *fb, int x, int y, int w, int h,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    fb_fill_rect(fb, x, y, w, 1, r, g, b, a);
    fb_fill_rect(fb, x, y + h - 1, w, 1, r, g, b, a);
    fb_fill_rect(fb, x, y, 1, h, r, g, b, a);
    fb_fill_rect(fb, x + w - 1, y, 1, h, r, g, b, a);
}

static int fb_text_width(const char *s, int scale) {
    if (!s || !s[0]) return 0;
    return (int)strlen(s) * 6 * scale - scale;
}

static void fb_draw_text(uint32_t *fb, int x, int y, int scale,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *s) {
    (void)fb;
    if (!s || scale <= 0 || a == 0) return;
    uint32_t col = vita_rgba(r, g, b, a);
    float cx = (float)x;
    float fy = (float)y;
    float gw = (float)(5 * scale);
    float gh = (float)(7 * scale);
    float step = (float)(6 * scale);
    for (const char *p = s; *p; p++, cx += step) {
        int ch = toupper((unsigned char)*p);
        if (ch <= 32 || ch > 95) continue;
        int idx = ch - 32;
        float gx = (float)((idx & 15) * 8 + 1);
        float gy = (float)((idx >> 4) * 16 + 1);
        gxm_push_2d_quad(&g_gxm.font_tex, 1, cx, fy, gw, gh,
                         gx * (1.0f / 128.0f), gy * (1.0f / 64.0f),
                         (gx + 5.0f) * (1.0f / 128.0f), (gy + 7.0f) * (1.0f / 64.0f), col);
    }
}

static void gxm_blit_256(const SceGxmTexture *tex, int blend,
                         int sx0, int sy0, int sw, int sh,
                         int dx0, int dy0, int dw, int dh) {
    if (dw <= 0 || dh <= 0 || sw <= 0 || sh <= 0) return;
    gxm_push_2d_quad(tex, blend, (float)dx0, (float)dy0, (float)dw, (float)dh,
                     (float)sx0 * (1.0f / 256.0f), (float)sy0 * (1.0f / 192.0f),
                     (float)(sx0 + sw) * (1.0f / 256.0f), (float)(sy0 + sh) * (1.0f / 192.0f),
                     0xffffffffu);
}

/* ---- BLZ Decompressor + NitroFS ---- */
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

static int rom_fid_bounds(const struct w2c_env *env, uint32_t fid, uint32_t *off_out, uint32_t *len_out) {
    if ((fid + 1u) * 8u > env->fat_sz) return 0;
    uint32_t start = rd32(g_fat_buf, fid * 8u);
    uint32_t end   = rd32(g_fat_buf, fid * 8u + 4u);
    if (end < start || end > env->rom_size) return 0;
    *off_out = start;
    *len_out = end - start;
    return 1;
}

/* ---- DS 2D PPU + OAM + Layer-Separated Compositor (RGBA8888) ---- */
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

static void render_ds_oam_prio(const uint8_t *mem, int eng, uint32_t dispcnt, int target_prio, uint32_t *out) {
    static const uint8_t kObjW[3][4] = { {8,16,32,64}, {16,32,32,64}, {8,8,16,32} };
    static const uint8_t kObjH[3][4] = { {8,16,32,64}, {8,8,16,32},   {16,32,32,64} };
    uint32_t oam_base = DS_OAM_BASE + (eng ? 0x0400u : 0x0000u);
    uint32_t obj_vram = eng ? 0x06600000u : 0x06400000u;
    uint32_t obj_pal  = DS_PAL_BASE + (eng ? 0x0600u : 0x0200u);
    int obj_1d = (dispcnt >> 4) & 1;
    uint32_t tile_step = 32u << ((dispcnt >> 20) & 3u);
    uint32_t obj_ext_base = ((dispcnt >> 31) & 1u) ? find_obj_ext_pltt_base(mem, eng) : 0u;

    for (int i = 127; i >= 0; i--) {
        uint16_t a0 = rd16(mem, oam_base + (uint32_t)i * 8u + 0u);
        uint16_t a1 = rd16(mem, oam_base + (uint32_t)i * 8u + 2u);
        uint16_t a2 = rd16(mem, oam_base + (uint32_t)i * 8u + 4u);
        int affine = (a0 >> 8) & 1;
        int dbl_or_dis = (a0 >> 9) & 1;
        if (!affine && dbl_or_dis) continue;
        int mode = (a0 >> 10) & 3;
        if (mode == 2 || mode == 3) continue;
        if (((a2 >> 10) & 3) != target_prio) continue;
        int shape = (a0 >> 14) & 3, size = (a1 >> 14) & 3;
        if (shape >= 3) continue;
        int w = kObjW[shape][size], h = kObjH[shape][size];
        int bw = (affine && dbl_or_dis) ? (w * 2) : w;
        int bh = (affine && dbl_or_dis) ? (h * 2) : h;
        int oy = (int)(a0 & 0xffu); if (oy >= 192) oy -= 256;
        int ox = (int)(a1 & 0x1ffu); if (ox >= 256) ox -= 512;
        int is_8bpp = (a0 >> 13) & 1;
        uint32_t tile0 = a2 & 0x3ffu, pbank = (a2 >> 12) & 0xfu;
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
        int tpr = w >> 3;
        for (int dy = 0; dy < bh; dy++) {
            int sy = oy + dy;
            if (sy < 0 || sy >= DS_H) continue;
            for (int dx = 0; dx < bw; dx++) {
                int sx = ox + dx;
                if (sx < 0 || sx >= DS_W) continue;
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
                int tx = tx_p >> 3, ty = ty_p >> 3, px = tx_p & 7, py = ty_p & 7;
                if (is_8bpp) {
                    uint32_t addr = obj_1d
                        ? (obj_vram + tile0 * tile_step + (uint32_t)(ty * tpr + tx) * 64u + (uint32_t)py * 8u + (uint32_t)px)
                        : (obj_vram + ((tile0 & ~1u) + (uint32_t)ty * 32u + (uint32_t)tx * 2u) * 32u + (uint32_t)py * 8u + (uint32_t)px);
                    uint32_t cidx = mem[addr];
                    if (cidx == 0) continue;
                    uint16_t col = obj_ext_base
                        ? rd16(mem, obj_ext_base + (pbank * 256u + cidx) * 2u)
                        : rd16(mem, obj_pal + cidx * 2u);
                    out[sy * DS_W + sx] = rgb555_to_abgr8888(col);
                } else {
                    uint32_t addr = obj_1d
                        ? (obj_vram + tile0 * tile_step + (uint32_t)(ty * tpr + tx) * 32u + (uint32_t)py * 4u + (uint32_t)(px >> 1))
                        : (obj_vram + (tile0 + (uint32_t)ty * 32u + (uint32_t)tx) * 32u + (uint32_t)py * 4u + (uint32_t)(px >> 1));
                    uint8_t b = mem[addr];
                    uint32_t cidx = (px & 1) ? (b >> 4) : (b & 0xfu);
                    if (cidx == 0) continue;
                    out[sy * DS_W + sx] = rgb555_to_abgr8888(rd16(mem, obj_pal + (pbank * 16u + cidx) * 2u));
                }
            }
        }
    }
}

/* Fast tile-row DS 2D BG renderer (outputs ABGR8888 directly; 3x-4x faster on ARM Cortex-A9!) */
static void render_ds_bg_fast(const uint8_t *mem, int eng, int bg, uint32_t dispcnt, uint32_t *out) {
    uint32_t io  = DS_IO_BASE + (eng ? 0x1000u : 0x0000u);
    uint32_t pal = DS_PAL_BASE + (eng ? 0x0400u : 0x0000u);
    uint32_t bg_vram_base = eng ? 0x06200000u : 0x06000000u;
    uint32_t char_step = eng ? 0u : ((dispcnt >> 24) & 7u) * 0x10000u;
    uint32_t scr_step  = eng ? 0u : ((dispcnt >> 27) & 7u) * 0x10000u;
    uint32_t ext_pltt_en = (dispcnt >> 30) & 1u;
    uint16_t bgcnt = rd16(mem, io + 0x08u + (uint32_t)bg * 2u);
    uint32_t char_base = bg_vram_base + char_step + ((bgcnt >> 2) & 0xfu) * 0x4000u;
    uint32_t scr_base  = bg_vram_base + scr_step  + ((bgcnt >> 8) & 0x1fu) * 0x0800u;
    int is_8bpp = (bgcnt >> 7) & 1;
    uint32_t ext_pal_base = (is_8bpp && ext_pltt_en) ? find_bg_ext_pltt_base(mem, eng, bg) : 0u;
    uint32_t hofs = rd16(mem, io + 0x10u + (uint32_t)bg * 4u) & 0x1ffu;
    uint32_t vofs = rd16(mem, io + 0x12u + (uint32_t)bg * 4u) & 0x1ffu;
    uint32_t sz = (bgcnt >> 14) & 3u;
    uint32_t w_mask = (sz & 1) ? 511u : 255u;
    uint32_t h_mask = (sz & 2) ? 511u : 255u;
    uint32_t y_sb_add = (sz & 1) ? 2u : 1u;

    for (int y = 0; y < DS_H; y++) {
        uint32_t sy = ((uint32_t)y + vofs) & h_mask;
        uint32_t ty = sy >> 3, py = sy & 7u;
        uint32_t sb_y = (ty >= 32) ? y_sb_add : 0u;
        uint32_t ty_row = (ty & 31u) * 32u;
        uint32_t *drow = out + y * DS_W;

        int x = 0;
        while (x < DS_W) {
            uint32_t sx = ((uint32_t)x + hofs) & w_mask;
            uint32_t tx = sx >> 3, px0 = sx & 7u;
            int run = 8 - (int)px0;
            if (x + run > DS_W) run = DS_W - x;

            uint32_t sb = sb_y + (tx >= 32 ? 1u : 0u);
            uint16_t entry = rd16(mem, scr_base + sb * 0x800u + (ty_row + (tx & 31u)) * 2u);
            uint32_t tile = entry & 0x3ffu;
            uint32_t fy = (entry & 0x800u) ? (7u - py) : py;
            int hflip = (entry & 0x400u) != 0;

            if (is_8bpp) {
                const uint8_t *trow = mem + char_base + tile * 64u + fy * 8u;
                uint32_t pal_base = ext_pal_base ? (ext_pal_base + ((entry >> 12) & 0xfu) * 512u) : pal;
                if (*(const uint32_t *)trow == 0u && *(const uint32_t *)(trow + 4) == 0u) {
                    x += run;
                    continue;
                }
                for (int k = 0; k < run; k++) {
                    uint32_t fx = hflip ? (7u - (px0 + (uint32_t)k)) : (px0 + (uint32_t)k);
                    uint32_t cidx = trow[fx];
                    if (cidx) drow[x + k] = rgb555_to_abgr8888(rd16(mem, pal_base + cidx * 2u));
                }
            } else {
                const uint8_t *trow = mem + char_base + tile * 32u + fy * 4u;
                if (*(const uint32_t *)trow == 0u) {
                    x += run;
                    continue;
                }
                uint32_t pal_base = pal + ((entry >> 12) & 0xfu) * 32u;
                for (int k = 0; k < run; k++) {
                    uint32_t fx = hflip ? (7u - (px0 + (uint32_t)k)) : (px0 + (uint32_t)k);
                    uint8_t b = trow[fx >> 1];
                    uint32_t cidx = (fx & 1u) ? (b >> 4) : (b & 0xfu);
                    if (cidx) drow[x + k] = rgb555_to_abgr8888(rd16(mem, pal_base + cidx * 2u));
                }
            }
            x += run;
        }
    }
}

static void render_ds_screen_layers(const uint8_t *mem, int eng, uint32_t *out,
                                    uint32_t bg_mask, int with_oam, int opaque_backdrop,
                                    uint32_t max_white_evy) {
    uint32_t io = DS_IO_BASE + (eng ? 0x1000u : 0x0000u);
    uint32_t pal = DS_PAL_BASE + (eng ? 0x0400u : 0x0000u);
    uint32_t dispcnt = rd32(mem, io + 0x00);
    uint32_t disp_mode = (dispcnt >> 16) & 3u;
    uint16_t master_bright = rd16(mem, io + 0x6c);

    uint32_t backdrop = 0u;
    if (opaque_backdrop) {
        backdrop = rgb555_to_abgr8888(rd16(mem, pal));
        if (disp_mode == 0) backdrop = 0xff201410u;
    }
    if (backdrop == 0u) {
        memset(out, 0, DS_W * DS_H * sizeof(uint32_t));
    } else {
        for (int i = 0; i < DS_W * DS_H; i++) out[i] = backdrop;
    }

    if (eng == 0 && disp_mode == 2) {
        if (opaque_backdrop) {
            uint32_t bank = (dispcnt >> 18) & 3u;
            uint32_t vbase = 0x06800000u + bank * 0x20000u;
            for (int i = 0; i < DS_W * DS_H; i++) {
                out[i] = rgb555_to_abgr8888(rd16(mem, vbase + (uint32_t)i * 2u));
            }
        }
    } else if (disp_mode == 1) {
        for (int prio = 3; prio >= 0; prio--) {
            for (int bg = 3; bg >= 0; bg--) {
                if (!(bg_mask & (1u << bg))) continue;
                if (!(dispcnt & (1u << (8 + bg)))) continue;
                if (eng == 0 && bg == 0 && (dispcnt & 8u)) continue; /* 3D BG0 is rendered on SceGxm GPU! */
                uint16_t bgcnt = rd16(mem, io + 0x08u + (uint32_t)bg * 2u);
                if ((bgcnt & 3u) != (uint32_t)prio) continue;
                render_ds_bg_fast(mem, eng, bg, dispcnt, out);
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
            uint32_t r = p & 0xffu, g = (p >> 8) & 0xffu, b = (p >> 16) & 0xffu;
            if (mb_mode == 1) {
                r += ((255u - r) * evy) >> 4;
                g += ((255u - g) * evy) >> 4;
                b += ((255u - b) * evy) >> 4;
            } else {
                r -= (r * evy) >> 4;
                g -= (g * evy) >> 4;
                b -= (b * evy) >> 4;
            }
            out[i] = 0xff000000u | (b << 16) | (g << 8) | r;
        }
    }
}

static void render_ds_screen_ex(const uint8_t *mem, int eng, uint32_t *out, uint32_t max_white_evy) {
    render_ds_screen_layers(mem, eng, out, 0x0fu, 1, 1, max_white_evy);
}

static void ensure_studio_bg_tex(uint32_t slot, int starry) {
    if (g_studio_bg_starry != starry) {
        for (int hy = 0; hy < DS_H; hy++) {
            uint32_t *row = g_studio_bg_rgba + hy * 344;
            for (int hx = 0; hx < 340; hx++) {
                row[hx] = argb_to_rgba(psz_studio_bg_pixel(hx, hy, 340, DS_H, starry));
            }
            for (int hx = 340; hx < 344; hx++) row[hx] = row[339];
        }
        g_studio_bg_starry = starry;
    }
    memcpy(g_gxm.bg_px[slot], g_studio_bg_rgba, 344u * DS_H * sizeof(uint32_t));
}

static void gxm_draw_fade_quad(uint32_t mb_mode, uint32_t evy) {
    if ((mb_mode != 1u && mb_mode != 2u) || evy == 0u) return;
    if (evy > 16u) evy = 16u;
    uint8_t a = (uint8_t)((evy * 255u) >> 4);
    uint8_t c = (mb_mode == 1u) ? 255 : 0;
    fb_fill_rect(NULL, 0, 0, VITA_W, VITA_H, c, c, c, a);
}

/* Hardware SceGxm Scene Compositor (3D at full native 960x544 + GPU-scaled 2D layers) */
static int g_last_2d_any_behind = 0;
static int g_last_2d_any_front  = 0;
static int g_last_2d_bar_top    = 0;
static int g_last_2d_bar_bot    = 0;
static uint32_t g_last_2d_slot  = 0;

static void render_vita_scene_gxm(const uint8_t *mem, int scene_mode, uint32_t slot, int is_midpoint) {
    uint32_t dispcnt = rd32(mem, DS_IO_BASE + 0x00u);
    uint32_t disp_mode = (dispcnt >> 16) & 3u;
    uint16_t master_bright = rd16(mem, DS_IO_BASE + 0x6cu);
    uint32_t mb_mode = (master_bright >> 14) & 3u;
    uint32_t evy = master_bright & 0x1fu;
    if (evy > 16u) evy = 16u;

    int has_3d = (disp_mode == 1 && (dispcnt & (1u << 8)) && (dispcnt & 8u) && g_gx.has_front);

    if (scene_mode == PSZ_SCENE_TITLE || scene_mode == PSZ_SCENE_STUDIO_3D) {
        int starry = (scene_mode == PSZ_SCENE_TITLE) ? 1 : 0;
        uint32_t use_evy = evy;
        if (scene_mode == PSZ_SCENE_STUDIO_3D && mb_mode == 1 && use_evy > 4u) use_evy = 4u;
        ensure_studio_bg_tex(slot, starry);
        gxm_begin_frame(0.02f, 0.02f, 0.10f, 1.0f);
        gxm_push_2d_quad(&g_gxm.bg_tex[slot], 0, 0, 0, (float)VITA_W, (float)VITA_H,
                         0.0f, 0.0f, 340.0f / 344.0f, 1.0f, 0xffffffffu);
        if (has_3d) {
            if (starry) {
                /* Title 16:9 cover zoom (fills full width & top 90% height with 3D clouds!) */
                gxm_draw_3d_scene((float)VITA_W * 0.5f, (float)VITA_W * 0.5f * (340.0f / 256.0f),
                                  (float)VITA_H * 0.5f / 0.90f, -(float)VITA_H * 0.5f / 0.90f,
                                  0, 0, 0, 0, 0);
            } else {
                gxm_draw_3d_scene((float)VITA_W * 0.5f, (float)VITA_W * 0.5f,
                                  (float)VITA_H * 0.5f, -(float)VITA_H * 0.5f,
                                  0, 0, 0, 0, 0);
            }
        }
        gxm_draw_fade_quad(mb_mode, use_evy);
        return;
    }

    if (scene_mode == PSZ_SCENE_STUDIO_ART) {
        /* Select Race (panoramic 2D art in overlay) vs Select Class (3D class art inside right showcase card) */
        ensure_studio_bg_tex(slot, 0);
        gxm_begin_frame(0.75f, 0.85f, 0.93f, 1.0f);
        gxm_push_2d_quad(&g_gxm.bg_tex[slot], 0, 0, 0, (float)VITA_W, (float)VITA_H,
                         0.0f, 0.0f, 340.0f / 344.0f, 1.0f, 0xffffffffu);
        if (!(g_fe.gs == 9 && g_fe.page_id == 0 && g_fe.sub_cursor == 0)) {
            /* Class Select: clip exact 256x110 (y=24..134) artwork into right showcase frame (326, 92, 596, 256) */
            const int ax = 326, ay = 92, aw = 596, ah = 256;
            const float sc = (float)aw / 256.0f; /* 2.328125 */
            const float full_h = 192.0f * sc;
            const float y0_full = (float)ay - 24.0f * sc;
            uint32_t bd_abgr = rgb555_to_abgr8888(rd16(mem, DS_PAL_BASE));
            uint8_t br = (uint8_t)(bd_abgr & 0xffu), bg = (uint8_t)((bd_abgr >> 8) & 0xffu), bb = (uint8_t)((bd_abgr >> 16) & 0xffu);
            render_ds_screen_layers(mem, 0, g_gxm.e0_frt_px[slot], 0x0eu, 1, 0, 4u);
            for (int i = 0; i < DS_W * DS_H; i++) {
                uint32_t p = g_gxm.e0_frt_px[slot][i];
                if (p && psz_is_ds_magenta_key(argb_to_rgba(p))) g_gxm.e0_frt_px[slot][i] = 0u;
            }
            if (!psz_is_ds_magenta_key(argb_to_rgba(bd_abgr))) {
                fb_fill_rect(NULL, ax, ay, aw, ah, br, bg, bb, 255);
            } else {
                fb_fill_rect(NULL, ax, ay, aw, ah, 232, 242, 252, 255);
            }
            if (has_3d) {
                gxm_draw_3d_scene((float)ax + (float)aw * 0.5f, (float)aw * 0.5f * (340.0f / 256.0f),
                                  y0_full + full_h * 0.5f, -full_h * 0.5f,
                                  1, (uint32_t)ax, (uint32_t)ay, (uint32_t)(ax + aw - 1), (uint32_t)(ay + ah - 1));
            }
            gxm_blit_256(&g_gxm.e0_frt_tex[slot], 1, 0, 24, DS_W, 110, ax, ay, aw, ah);
        }
        return;
    }

    if (scene_mode == PSZ_SCENE_FACILITY || scene_mode == PSZ_SCENE_QUEST_COUNTER) {
        /* Unified Seamless Single-Screen City Shop / Facility (GS 8) */
        static uint32_t tmp_shop_e0full[DS_W * DS_H];
        static uint8_t  tmp_shop_sky[DS_W * DS_H];
        static uint16_t tmp_shop_q[DS_W * DS_H];
        uint32_t *shop_m = g_gxm.shop_m_px[slot];
        uint32_t *shop_f = g_gxm.shop_f_px[slot];
        if (g_shop_ui.active && g_shop_ui.view_mode > 0) {
            /* Native psz-godot ShopColumns mode (1=Root, 2=List+Detail, 3=Transition):
             * Render the live 960x544 3D Dairon City scene directly on GXM GPU (falls back to portrait only if no 3D)! */
            if (g_gx.has_front && g_gxm.front_v_cnt > 0 && g_gxm.front_b_cnt > 0) {
                gxm_begin_frame(0.10f, 0.14f, 0.22f, 1.0f);
                gxm_draw_3d_scene((float)VITA_W * 0.54f, (float)VITA_W * 0.55f,
                                  (float)VITA_H * 0.50f, -(float)VITA_H * 0.55f,
                                  0, 0, 0, 0, 0);
                return;
            }
            render_ds_screen_layers(mem, 1, g_tmp_front, 0x08u, 0, 1, 4u);
            memcpy(g_gxm.e0_beh_px[slot], g_tmp_front, DS_W * DS_H * sizeof(uint32_t));
            gxm_begin_frame(0.10f, 0.14f, 0.22f, 1.0f);
            int bg_w = (VITA_H * 256) / 176;
            int bg_x0 = VITA_W - bg_w;
            gxm_blit_256(&g_gxm.e0_beh_tex[slot], 0, 0, 0, 48, 176, 0, 0, bg_x0 + 2, VITA_H);
            gxm_blit_256(&g_gxm.e0_beh_tex[slot], 0, 0, 0, 256, 176, bg_x0, 0, bg_w, VITA_H);
            return;
        }
        render_ds_screen_layers(mem, 1, g_tmp_front,     0x08u, 0, 1, 4u);
        render_ds_screen_layers(mem, 1, shop_f,          0x07u, 1, 0, 4u);
        render_ds_screen_layers(mem, 0, g_tmp_behind,    0x07u, 1, 0, 4u);
        render_ds_screen_ex    (mem, 0, tmp_shop_e0full,              4u);

        memset(tmp_shop_sky, 0, sizeof(tmp_shop_sky));
        {
            int qh = 0, qt = 0;
            for (int y = 26; y <= 170; y++) {
                int lx = y * DS_W + 0, rx = y * DS_W + (DS_W - 1);
                tmp_shop_sky[lx] = 1; tmp_shop_q[qt++] = (uint16_t)lx;
                tmp_shop_sky[rx] = 1; tmp_shop_q[qt++] = (uint16_t)rx;
            }
            for (int x = 1; x < DS_W - 1; x++) {
                int ty = 26 * DS_W + x, by = 170 * DS_W + x;
                tmp_shop_sky[ty] = 1; tmp_shop_q[qt++] = (uint16_t)ty;
                tmp_shop_sky[by] = 1; tmp_shop_q[qt++] = (uint16_t)by;
            }
            while (qh < qt) {
                int idx = tmp_shop_q[qh++];
                int cx = idx & 255, cy = idx >> 8;
                uint32_t fg = g_tmp_behind[idx], p = tmp_shop_e0full[idx];
                int r = (int)(p & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)((p >> 16) & 0xffu);
                int is_dark = (r < 142 && g < 142 && b < 142);
                int is_pill = (cy >= 27 && cy <= 47 && cx >= 6 && cx <= 140 && r >= 220 && (b - r) <= 32);
                if ((fg >> 24) != 0u || is_dark || is_pill) { tmp_shop_sky[idx] = 0; continue; }
                static const int dx4[4] = { -1, 1, 0, 0 }, dy4[4] = { 0, 0, -1, 1 };
                for (int k = 0; k < 4; k++) {
                    int nx = cx + dx4[k], ny = cy + dy4[k];
                    if (nx < 0 || nx >= DS_W || ny < 26 || ny > 170) continue;
                    int ni = ny * DS_W + nx;
                    if (tmp_shop_sky[ni] || (g_tmp_behind[ni] >> 24) != 0u) continue;
                    uint32_t np = tmp_shop_e0full[ni];
                    int nr = (int)(np & 0xffu), ng = (int)((np >> 8) & 0xffu), nb = (int)((np >> 16) & 0xffu);
                    if (nr < 142 && ng < 142 && nb < 142) continue;
                    if (ny >= 27 && ny <= 47 && nx >= 6 && nx <= 140 && nr >= 220 && (nb - nr) <= 32) continue;
                    tmp_shop_sky[ni] = 1; tmp_shop_q[qt++] = (uint16_t)ni;
                }
            }
            for (int y = 171; y < DS_H; y++) {
                for (int x = 0; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if ((g_tmp_behind[idx] >> 24) != 0u) continue;
                    int outside = (x < 10 || x > 245 || y > 190);
                    if (!outside) {
                        int dxl = x - 10, dxr = 245 - x, dyt = y - 171, dyb = 190 - y;
                        if ((dxl + dyt < 4) || (dxr + dyt < 4) || (dxl + dyb < 4) || (dxr + dyb < 4)) outside = 1;
                    }
                    if (outside) tmp_shop_sky[idx] = 1;
                }
            }
            for (int y = 0; y < 17; y++) {
                for (int x = 156; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if ((g_tmp_behind[idx] >> 24) != 0u) continue;
                    uint32_t p = tmp_shop_e0full[idx];
                    int r = (int)(p & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)((p >> 16) & 0xffu);
                    if (r >= 175 && g >= 195 && b >= 215) tmp_shop_sky[idx] = 1;
                }
            }
            for (int i = 0; i < DS_W * DS_H; i++) {
                uint32_t mp = tmp_shop_sky[i] ? 0u : tmp_shop_e0full[i];
                if (mp && psz_is_ds_magenta_key(argb_to_rgba(mp))) mp = 0u;
                shop_m[i] = mp;
                uint32_t fp = shop_f[i];
                if (fp && psz_is_ds_magenta_key(argb_to_rgba(fp))) shop_f[i] = 0u;
            }
        }
        /* Render live 960x544 3D Dairon City scene behind fallback glass panel when available! */
        if (g_gx.has_front && g_gxm.front_v_cnt > 0 && g_gxm.front_b_cnt > 0) {
            gxm_begin_frame(0.10f, 0.14f, 0.22f, 1.0f);
            gxm_draw_3d_scene((float)VITA_W * 0.54f, (float)VITA_W * 0.55f,
                              (float)VITA_H * 0.50f, -(float)VITA_H * 0.55f,
                              0, 0, 0, 0, 0);
            return;
        }
        memcpy(g_gxm.e0_beh_px[slot], g_tmp_front, DS_W * DS_H * sizeof(uint32_t));
        gxm_begin_frame(0.10f, 0.14f, 0.22f, 1.0f);
        {
            int bg_w = (VITA_H * 256) / 176;
            int bg_x0 = VITA_W - bg_w;
            gxm_blit_256(&g_gxm.e0_beh_tex[slot], 0, 0, 0, 48, 176, 0, 0, bg_x0 + 2, VITA_H);
            gxm_blit_256(&g_gxm.e0_beh_tex[slot], 0, 0, 0, 256, 176, bg_x0, 0, bg_w, VITA_H);
        }
        return;
    }

    /* NORMAL / VN / SPLASH */
    uint32_t bd_argb = rgb555_to_argb8888(rd16(mem, DS_PAL_BASE));
    if (scene_mode == PSZ_SCENE_SPLASH && (psz_is_ds_magenta_key(bd_argb) || disp_mode == 0)) bd_argb = 0xffffffffu;
    else if (psz_is_ds_magenta_key(bd_argb)) bd_argb = 0xff141c2au;
    float cr = (float)((bd_argb >> 16) & 0xffu) * (1.0f / 255.0f);
    float cg = (float)((bd_argb >> 8)  & 0xffu) * (1.0f / 255.0f);
    float cb = (float)(bd_argb & 0xffu)         * (1.0f / 255.0f);

    const int w2d = (VITA_W * DS_W) / 340; /* 722px centered 4:3 inside 960x544 */
    const int x2d = (VITA_W - w2d) / 2;    /* 119px wings */

    if (!has_3d) {
        render_ds_screen_ex(mem, 0, g_tmp_behind, 16u);
        if (scene_mode == PSZ_SCENE_SPLASH) {
            uint32_t wpx = 0xffffffffu;
            if (mb_mode == 2 && evy > 0u) {
                uint32_t c = 255u - ((255u * evy) >> 4);
                wpx = 0xff000000u | (c << 16) | (c << 8) | c;
                cr = cg = cb = (float)c * (1.0f / 255.0f);
            } else {
                cr = cg = cb = 1.0f;
            }
            for (int i = 0; i < DS_W * DS_H; i++) {
                if (psz_is_ds_magenta_key(argb_to_rgba(g_tmp_behind[i]))) g_tmp_behind[i] = wpx;
            }
        }
        memcpy(g_gxm.e0_beh_px[slot], g_tmp_behind, DS_W * DS_H * sizeof(uint32_t));
        gxm_begin_frame(cr, cg, cb, 1.0f);
        gxm_blit_256(&g_gxm.e0_beh_tex[slot], 0, 0, 0, DS_W, DS_H, x2d, 0, w2d, VITA_H);
        return;
    }

    /* Has 3D! Render Engine A 2D into L1/L2 CACHED buffers (g_tmp_behind/g_tmp_front), then single
     * sequential memcpy to uncached GPU texture! Skip completely on 60 FPS interpolated midpoints! */
    int any_behind = g_last_2d_any_behind;
    int any_front  = g_last_2d_any_front;
    int bar_top    = g_last_2d_bar_top;
    int bar_bot    = g_last_2d_bar_bot;
    uint32_t tex_slot = is_midpoint ? g_last_2d_slot : slot;

    if (!is_midpoint) {
        int has_2d = ((dispcnt & 0x0e00u) != 0u || (dispcnt & (1u << 12)) != 0u);
        any_behind = 0; any_front = 0; bar_top = 0; bar_bot = 0;
        if (has_2d) {
            int seen_3d = 0;
            for (int prio = 3; prio >= 0; prio--) {
                for (int bg = 3; bg >= 0; bg--) {
                    if (!(dispcnt & (1u << (8 + bg)))) continue;
                    uint16_t bgcnt = rd16(mem, DS_IO_BASE + 0x08u + (uint32_t)bg * 2u);
                    if ((bgcnt & 3u) != (uint32_t)prio) continue;
                    if (bg == 0 && (dispcnt & 8u)) { seen_3d = 1; continue; }
                    uint32_t *dst2d;
                    if (seen_3d) {
                        dst2d = g_tmp_front;
                        if (!any_front) { memset(dst2d, 0, DS_W * DS_H * sizeof(uint32_t)); any_front = 1; }
                    } else {
                        dst2d = g_tmp_behind;
                        if (!any_behind) { memset(dst2d, 0, DS_W * DS_H * sizeof(uint32_t)); any_behind = 1; }
                    }
                    render_ds_bg_fast(mem, 0, bg, dispcnt, dst2d);
                }
                if (dispcnt & (1u << 12)) {
                    uint32_t *dst2d;
                    if (seen_3d) {
                        dst2d = g_tmp_front;
                        if (!any_front) { memset(dst2d, 0, DS_W * DS_H * sizeof(uint32_t)); any_front = 1; }
                    } else {
                        dst2d = g_tmp_behind;
                        if (!any_behind) { memset(dst2d, 0, DS_W * DS_H * sizeof(uint32_t)); any_behind = 1; }
                    }
                    render_ds_oam_prio(mem, 0, dispcnt, prio, dst2d);
                }
            }
            if (any_behind) memcpy(g_gxm.e0_beh_px[slot], g_tmp_behind, DS_W * DS_H * sizeof(uint32_t));
            if (any_front) {
                memcpy(g_gxm.e0_frt_px[slot], g_tmp_front, DS_W * DS_H * sizeof(uint32_t));
                if (scene_mode != PSZ_SCENE_VN && scene_mode != PSZ_SCENE_SPLASH) {
                    const uint32_t *frt = g_tmp_front;
                    for (int sy = 0; sy < 48; sy++) {
                        uint32_t fL = frt[sy * DS_W + 2], fM = frt[sy * DS_W + 128], fR = frt[sy * DS_W + 253];
                        if (fL && fM && fR && (fL & 0xffffffu) == 0u && (fM & 0xffffffu) == 0u && (fR & 0xffffffu) == 0u) bar_top = sy + 1;
                        else break;
                    }
                    for (int sy = DS_H - 1; sy >= DS_H - 48; sy--) {
                        uint32_t fL = frt[sy * DS_W + 2], fM = frt[sy * DS_W + 128], fR = frt[sy * DS_W + 253];
                        if (fL && fM && fR && (fL & 0xffffffu) == 0u && (fM & 0xffffffu) == 0u && (fR & 0xffffffu) == 0u) bar_bot = DS_H - sy;
                        else break;
                    }
                }
            }
        }
        g_last_2d_any_behind = any_behind;
        g_last_2d_any_front  = any_front;
        g_last_2d_bar_top    = bar_top;
        g_last_2d_bar_bot    = bar_bot;
        g_last_2d_slot       = slot;
    }

    gxm_begin_frame(cr, cg, cb, 1.0f);
    if (any_behind) {
        gxm_blit_256(&g_gxm.e0_beh_tex[tex_slot], 1, 0, 0, DS_W, DS_H, x2d, 0, w2d, VITA_H);
    }
    /* Render 3D scene directly at FULL NATIVE 960x544 hardware resolution! */
    gxm_draw_3d_scene((float)VITA_W * 0.5f, (float)VITA_W * 0.5f,
                      (float)VITA_H * 0.5f, -(float)VITA_H * 0.5f,
                      0, 0, 0, 0, 0);
    if (any_front) {
        gxm_blit_256(&g_gxm.e0_frt_tex[tex_slot], 1, 0, 0, DS_W, DS_H, x2d, 0, w2d, VITA_H);
        if (bar_top > 0) {
            int bh = (bar_top * VITA_H) / DS_H;
            fb_fill_rect(NULL, 0, 0, x2d, bh, 0, 0, 0, 255);
            fb_fill_rect(NULL, x2d + w2d, 0, VITA_W - (x2d + w2d), bh, 0, 0, 0, 255);
        }
        if (bar_bot > 0) {
            int bh = (bar_bot * VITA_H) / DS_H;
            fb_fill_rect(NULL, 0, VITA_H - bh, x2d, bh, 0, 0, 0, 255);
            fb_fill_rect(NULL, x2d + w2d, VITA_H - bh, VITA_W - (x2d + w2d), bh, 0, 0, 0, 255);
        }
    }
    gxm_draw_fade_quad(mb_mode, evy);
}

/* ---- Native 960x544 PS Vita Single-Screen UI Overlays ---- */
static const char *kClassNames[14] = {
    "HUMAR","HUMARL","RAMAR","RAMARL","FOMAR","FOMARL",
    "HUNEWM","HUNEWEARL","FONEWM","FONEWEARL","HUCAST","HUCASEAL","RACAST","RACASEAL"
};
static const char *kClassArch[14] = {
    "MALE HUNTER","FEMALE HUNTER","MALE RANGER","FEMALE RANGER","MALE FORCE","FEMALE FORCE",
    "MALE HUNTER","FEMALE HUNTER","MALE FORCE","FEMALE FORCE",
    "MALE HUNTER","FEMALE HUNTER","MALE RANGER","FEMALE RANGER"
};
static const char *kRaceNames[3] = { "HUMAN", "CAST", "NEWMAN" };
static const char *kRaceDsDesc[3] = {
    "THE ORIGINAL RACE, AND THE MOST NUMEROUS. WELL-BALANCED AND SUITED FOR BEGINNERS.",
    "ARTIFICIAL LIFE FORMS. CAN USE TRAPS. SUITED FOR INTERMEDIATE PLAYERS.",
    "A LUNAR RACE SKILLED WITH TECHNIQUES, BUT WITH LOW DEFENSE AND HP. FOR ADVANCED PLAYERS."
};
static const char *kClassDsDesc[14] = {
    "WELL-BALANCED, AND MOST SKILLED WITH STRIKING WEAPONS. CAN USE TECHNIQUES AS WELL.",
    "LESS POWERFUL THAN THE HUMAR, BUT MORE ACCURATE. WELL-ROUNDED, AND CAN USE TECHNIQUES AS WELL.",
    "EXCELS AT ACCURATE RANGED ATTACKS. CAN ALSO USE SOME TECHNIQUES.",
    "SKILLED WITH RANGED WEAPONS, AND HAS HIGH ACCURACY. CAN ALSO USE SOME TECHNIQUES.",
    "CAN USE ALL TECHNIQUES, TO GREAT EFFECT. MORE ADVANCED FOMARS CAN ALSO USE MELEE ATTACKS.",
    "UNSUITED FOR MELEE COMBAT, BUT HAS UNRIVALED POWER WITH TECHNIQUES.",
    "CAN FIGHT AT ANY RANGE, WITH POWERFUL TECHNIQUES AND HIGH EVASION. BUT HP AND ATTACK POWER ARE LOW.",
    "HAS HIGHER EVASION THAN ANY OTHER CLASS, AND CAN BALANCE MELEE COMBAT AND TECHNIQUES.",
    "HAS LOW DEFENSE, BUT CAN USE ALL TECHNIQUES WITH EXTREME EFFECTIVENESS.",
    "UNSUITED TO MELEE COMBAT DUE TO LOW DEFENSE, BUT IS UNRIVALED IN POWER WITH TECHNIQUES.",
    "A MELEE SPECIALIST WITH THE HIGHEST HP AND ATTACK POWER. CANNOT USE TECHNIQUES.",
    "WELL-SUITED FOR MELEE COMBAT, WITH TOP-LEVEL ATTACK POWER AND DEFENSE. CANNOT USE TECHNIQUES.",
    "ACCURATE FROM AFAR, AND BALANCED FOR OFFENSE AND DEFENSE. CANNOT USE TECHNIQUES.",
    "A RANGED FIGHTER WITH HIGHER ACCURACY THAN ANY OTHER CLASS. CANNOT USE TECHNIQUES."
};
static const int   kRaceClasses[3][6] = {
    {0,1,2,3,4,5}, {10,11,12,13,-1,-1}, {6,7,8,9,-1,-1}
};

static uint8_t *vita_rom_read_file(void *ctx, const char *rel_path, size_t *out_len) {
    struct w2c_env *env = (struct w2c_env *)ctx;
    if (out_len) *out_len = 0;
    if (!env || env->rom_fd < 0 || !rel_path) return NULL;
    int fid = nds_fnt_find_file_id(env, rel_path);
    if (fid < 0) return NULL;
    uint32_t off = 0, len = 0;
    if (!rom_fid_bounds(env, (uint32_t)fid, &off, &len) || len == 0) return NULL;
    uint8_t *buf = (uint8_t *)malloc(len);
    if (!buf) return NULL;
    int got = vita_rom_read(env, off, buf, len);
    if (got <= 0) { free(buf); return NULL; }
    if (out_len) *out_len = (size_t)got;
    return buf;
}

static void vita_ensure_menu_icons(void) {
    if (g_gxm.menu_icons_ready != 0 || !g_gxm.inited) return;
    int w = 0, h = 0;
    uint32_t *px = psz_rom_decode_menu_icons(vita_rom_read_file, &g_env, &w, &h);
    if (px && w == 432 && h == 16) {
        psz_rom_argb_to_abgr(px, (size_t)(w * h));
        memcpy(g_gxm.menu_icons_px, px, (size_t)(w * h) * sizeof(uint32_t));
        g_gxm.menu_icons_ready = 1;
    } else {
        g_gxm.menu_icons_ready = -1;
    }
    free(px);
}

static void vita_ensure_act_icons(int bank) {
    if (bank < 0 || bank > 1 || g_gxm.act_icons_cells[bank] != 0 || !g_gxm.inited) return;
    int w = 0, h = 0;
    uint32_t *px = psz_rom_decode_act_icons(vita_rom_read_file, &g_env, bank, &w, &h);
    if (px && w >= 24 && h == 24) {
        int cells = w / 24;
        if (cells > 64) cells = 64;
        int copy_w = cells * 24;
        psz_rom_argb_to_abgr(px, (size_t)(w * h));
        for (int y = 0; y < 24; y++) {
            memcpy(g_gxm.act_icons_px[bank] + y * 1536, px + y * w, (size_t)copy_w * sizeof(uint32_t));
        }
        g_gxm.act_icons_cells[bank] = cells;
    } else {
        g_gxm.act_icons_cells[bank] = -1;
    }
    free(px);
}

static void vita_ensure_race_art(void) {
    if (g_gxm.race_art_ready != 0 || !g_gxm.inited) return;
    uint32_t *art[3] = { NULL, NULL, NULL };
    if (psz_rom_decode_race_art(vita_rom_read_file, &g_env, art)) {
        for (int r = 0; r < 3; r++) {
            if (!art[r]) continue;
            psz_rom_argb_to_abgr(art[r], 252u * 116u);
            for (int y = 0; y < 116; y++) {
                memcpy(g_gxm.race_art_px[r] + y * 256, art[r] + y * 252, 252u * sizeof(uint32_t));
            }
            free(art[r]);
        }
        g_gxm.race_art_ready = 1;
    } else {
        g_gxm.race_art_ready = -1;
    }
}

static void vita_draw_menu_icon(int slot, int dx, int dy, int dw, int dh) {
    vita_ensure_menu_icons();
    if (g_gxm.menu_icons_ready <= 0 || slot < 0 || slot >= 27) return;
    float u0 = (float)(slot * 16) / 432.0f;
    float u1 = (float)((slot + 1) * 16) / 432.0f;
    gxm_push_2d_quad(&g_gxm.menu_icons_tex, 1, (float)dx, (float)dy, (float)dw, (float)dh,
                     u0, 0.0f, u1, 1.0f, 0xffffffffu);
}

static void vita_draw_act_icon(int bank, int spr, int dx, int dy, int dw, int dh) {
    if (bank < 0 || bank > 1) return;
    vita_ensure_act_icons(bank);
    if (g_gxm.act_icons_cells[bank] <= 0 || spr < 0 || spr >= g_gxm.act_icons_cells[bank]) return;
    float u0 = (float)(spr * 24) / 1536.0f;
    float u1 = (float)((spr + 1) * 24) / 1536.0f;
    gxm_push_2d_quad(&g_gxm.act_icons_tex[bank], 1, (float)dx, (float)dy, (float)dw, (float)dh,
                     u0, 0.0f, u1, 1.0f, 0xffffffffu);
}

static int vita_draw_wrapped(uint32_t *fb, int x, int y, int max_w, int sc, int line_h, int max_lines,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *txt) {
    if (!txt || !txt[0] || max_w < 24) return y;
    int max_ch = max_w / (6 * sc);
    if (max_ch < 6) max_ch = 6;
    if (max_ch > 95) max_ch = 95;
    const char *p = txt;
    for (int ln = 0; ln < max_lines && *p; ln++) {
        while (*p == ' ') p++;
        if (!*p) break;
        int len = 0, lsp = -1;
        while (p[len] && p[len] != '\n' && len < max_ch) {
            if (p[len] == ' ') lsp = len;
            len++;
        }
        int take = len;
        if (p[len] && p[len] != '\n' && lsp > 0) take = lsp;
        char lbuf[96];
        if (take > 95) take = 95;
        memcpy(lbuf, p, (size_t)take);
        lbuf[take] = '\0';
        fb_draw_text(fb, x, y, sc, r, g, b, a, lbuf);
        y += line_h;
        p += take;
        if (*p == '\n' || *p == ' ') p++;
    }
    return y;
}

static void vita_draw_stepper(uint32_t *fb, int active_step, const char *step1_lbl) {
    const char *lbls[3] = { step1_lbl, "2. CLASS", "3. CUSTOMIZE" };
    int pw = 148, ph = 22, sep = 18;
    int tot_w = pw * 3 + sep * 2;
    int sx = (VITA_W - tot_w) / 2, sy = 12;
    fb_fill_rect(fb, sx - 8, sy - 4, tot_w + 16, ph + 8, 196, 222, 244, 232);
    fb_draw_rect(fb, sx - 8, sy - 4, tot_w + 16, ph + 8, 76, 118, 164, 240);
    int cx = sx;
    for (int i = 0; i < 3; i++) {
        int act = (i == active_step);
        int done = (i < active_step);
        if (act) {
            fb_fill_rect(fb, cx, sy, pw, ph, 242, 168, 28, 248);
            fb_draw_rect(fb, cx, sy, pw, ph, 196, 112, 12, 255);
        } else if (done) {
            fb_fill_rect(fb, cx, sy, pw, ph, 236, 246, 255, 240);
            fb_draw_rect(fb, cx, sy, pw, ph, 112, 152, 192, 230);
        } else {
            fb_fill_rect(fb, cx, sy, pw, ph, 196, 218, 238, 210);
            fb_draw_rect(fb, cx, sy, pw, ph, 124, 158, 192, 210);
        }
        int tw = fb_text_width(lbls[i], 1);
        fb_draw_text(fb, cx + (pw - tw) / 2, sy + 8, 1,
                     act ? 22 : (done ? 24 : 72),
                     act ? 24 : (done ? 52 : 102),
                     act ? 34 : (done ? 86 : 134), 255, lbls[i]);
        cx += pw;
        if (i < 2) {
            fb_draw_text(fb, cx + 6, sy + 8, 1, 48, 76, 112, 255, ">");
            cx += sep;
        }
    }
}

static void draw_psz_win(uint32_t *fb, int x, int y, int w, int h, const char *title);
static void draw_psz_pill(uint32_t *fb, int x, int y, int w, int h, int sel,
                          const char *left, const char *right, const char *sub);
static void draw_hint_bar(uint32_t *fb, const char *txt);
static void draw_pso_status_card(uint32_t *fb, const PszFrontendUiState *fe);
static const char *hud_sub_label(int hud);

static void render_vita_native_submenu(uint32_t *fb, const PszFrontendUiState *fe, const PszSubmenuUiState *sm) {
    int hud = fe->hud_id;
    const char *title = sm->title[0] ? sm->title : hud_sub_label(hud);
    draw_pso_status_card(fb, fe);

    /* Top-right angled header pill */
    fb_fill_rect(fb, VITA_W - 248, 12, 236, 32, 38, 70, 118, 242);
    fb_draw_rect(fb, VITA_W - 248, 12, 236, 32, 198, 226, 252, 240);
    {
        int tw = fb_text_width(title, 2);
        fb_draw_text(fb, VITA_W - 130 - tw / 2, 21, 2, 255, 255, 255, 255, title);
    }

    if (hud == 12) {
        /* Save Screen */
        int sx = 240, sy = 120, sw = 480, sh = 304;
        draw_psz_win(fb, sx, sy, sw, sh, "SAVE GAME");
        fb_fill_rect(fb, sx + 12, sy + 46, sw - 24, 88, 244, 250, 255, 242);
        fb_draw_rect(fb, sx + 12, sy + 46, sw - 24, 88, 138, 174, 208, 235);
        fb_draw_text(fb, sx + 22, sy + 58, 1, 20, 38, 68, 255, sm->save_meta_1[0] ? sm->save_meta_1 : "CHARACTER DATA");
        if (sm->save_meta_2[0]) fb_draw_text(fb, sx + 22, sy + 80, 1, 52, 84, 122, 255, sm->save_meta_2);
        if (sm->save_meta_3[0]) fb_draw_text(fb, sx + 22, sy + 102, 1, 66, 98, 136, 255, sm->save_meta_3);
        vita_draw_wrapped(fb, sx + 20, sy + 146, sw - 40, 1, 15, 2, 20, 38, 68, 255,
                          sm->popup_msg[0] ? sm->popup_msg : "WOULD YOU LIKE TO SAVE YOUR GAME?");
        if (sm->popup_mode == 3) {
            int nbtn = sm->popup_count > 0 && sm->popup_count <= 2 ? sm->popup_count : 2;
            for (int pi = 0; pi < nbtn; pi++) {
                const char *plbl = sm->popup_labels[pi][0] ? sm->popup_labels[pi] : (pi == 0 ? "YES" : "NO");
                draw_psz_pill(fb, sx + 12, sy + 186 + pi * 50, sw - 24, 42, sm->popup_cursor == pi, plbl, "", "");
            }
        }
        draw_hint_bar(fb, "X: CONFIRM   O: BACK");
        return;
    }

    if (hud == 3) {
        /* Action Palette (HUD[3]): 6-slot Set 1/2 bar + 4-col Action List grid + bottom-right detail card */
        int lx = 12, ly = 100, lw = 382, lh = 398;
        draw_psz_win(fb, lx, ly, lw, lh, sm->list_title[0] ? sm->list_title : "ACTION PALETTE");
        int py = ly + 44;
        fb_draw_text(fb, lx + 12, py, 1, 34, 68, 114, 255, "SET 1");
        fb_draw_text(fb, lx + 198, py, 1, 168, 92, 14, 255, "SET 2 (HOLD R)");
        py += 14;
        for (int si = 0; si < 6; si++) {
            int sx = lx + 12 + (si % 3) * 58 + (si >= 3 ? 186 : 0);
            int is_sel = (si == sm->pal_slot_cur);
            fb_fill_rect(fb, sx, py, 52, 42, is_sel ? 244 : 238, is_sel ? 174 : 248, is_sel ? 34 : 255, 245);
            fb_draw_rect(fb, sx, py, 52, 42, is_sel ? 196 : 122, is_sel ? 110 : 160, is_sel ? 10 : 198, 255);
            if (sm->pal_equipped[si].icon_bank <= 1) {
                vita_draw_act_icon((int)sm->pal_equipped[si].icon_bank, (int)sm->pal_equipped[si].icon_spr, sx + 14, py + 9, 24, 24);
            }
        }
        py += 54;
        {
            char lh_buf[40];
            int pcnt = sm->pal_list_count > 0 ? sm->pal_list_count : 1;
            snprintf(lh_buf, sizeof(lh_buf), "ACTION LIST (%d/%d)", sm->pal_list_cur + 1, pcnt);
            fb_draw_text(fb, lx + 12, py, 1, 34, 68, 114, 255, lh_buf);
        }
        py += 16;
        {
            int cw = 84, ch = 58, cgx = 6, cgy = 8;
            int start_idx = (sm->pal_list_scroll > 0 ? sm->pal_list_scroll : 0) * 4;
            int pcnt = sm->pal_list_count > PSZ_PAL_MAX_LIST ? PSZ_PAL_MAX_LIST : sm->pal_list_count;
            for (int gi = 0; gi < 16; gi++) {
                int idx = start_idx + gi;
                int col = gi & 3, row = gi >> 2;
                int gx = lx + 14 + col * (cw + cgx);
                int gy = py + row * (ch + cgy);
                if (gy + ch > ly + lh - 8) break;
                int is_sel = (sm->pal_in_list && idx == sm->pal_list_cur);
                fb_fill_rect(fb, gx, gy, cw, ch, is_sel ? 244 : 238, is_sel ? 174 : 248, is_sel ? 34 : 255, idx < pcnt ? 240 : 120);
                fb_draw_rect(fb, gx, gy, cw, ch, is_sel ? 196 : 138, is_sel ? 110 : 172, is_sel ? 10 : 206, 240);
                if (idx < pcnt && sm->pal_list[idx].icon_bank <= 1) {
                    vita_draw_act_icon((int)sm->pal_list[idx].icon_bank, (int)sm->pal_list[idx].icon_spr,
                                       gx + (cw - 32) / 2, gy + (ch - 32) / 2, 32, 32);
                }
            }
        }

        /* Bottom-Right Detail Card (replaces 1/4 stats panel) */
        int dx = 562, dy = 264, dw = 386, dh = 234;
        draw_psz_win(fb, dx, dy, dw, dh, "ACTION DETAIL");
        fb_fill_rect(fb, dx + 10, dy + 44, dw - 20, dh - 54, 246, 251, 255, 242);
        fb_draw_rect(fb, dx + 10, dy + 44, dw - 20, dh - 54, 142, 174, 206, 235);
        if (sm->pal_detail_icon.icon_bank <= 1) {
            vita_draw_act_icon((int)sm->pal_detail_icon.icon_bank, (int)sm->pal_detail_icon.icon_spr, dx + 20, dy + 54, 28, 28);
        }
        int tx = dx + (sm->pal_detail_icon.icon_bank <= 1 ? 56 : 20);
        fb_draw_text(fb, tx, dy + 56, 2, 18, 34, 62, 255, sm->detail_name[0] ? sm->detail_name : "---");
        if (sm->detail_subtitle[0]) fb_draw_text(fb, tx, dy + 74, 1, 66, 94, 126, 255, sm->detail_subtitle);
        vita_draw_wrapped(fb, dx + 20, dy + 98, dw - 40, 1, 15, 6, 34, 54, 82, 255, sm->detail_desc);
        draw_hint_bar(fb, sm->pal_in_list
            ? "D-PAD: ACTION   X: ASSIGN   O: CANCEL"
            : "LEFT/RIGHT: SLOT   X: CHANGE ACTION   O: BACK");
        return;
    }

    /* Standard Native Submenu (Items HUD[4], Equip HUD[5], Mags HUD[6], Techniques HUD[11]) */
    int lx = 12, ly = 100, lw = 342, lh = 398;
    draw_psz_win(fb, lx, ly, lw, lh, sm->list_title[0] ? sm->list_title : title);
    if (sm->bag_cap > 0) {
        char bb[24];
        snprintf(bb, sizeof(bb), "%d/%d", sm->bag_used, sm->bag_cap);
        int bw = fb_text_width(bb, 1);
        fb_draw_text(fb, lx + lw - 14 - bw, ly + 15, 1, 218, 238, 255, 255, bb);
    }
    int cy = ly + 44;
    if (sm->tab_count > 1) {
        int tc = sm->tab_count > 4 ? 4 : sm->tab_count;
        int tw = (lw - 20 - (tc - 1) * 4) / tc;
        for (int t = 0; t < tc; t++) {
            int tx = lx + 10 + t * (tw + 4);
            int act = (t == sm->active_tab);
            fb_fill_rect(fb, tx, cy, tw, 22, act ? 244 : 236, act ? 174 : 246, act ? 34 : 255, 244);
            fb_draw_rect(fb, tx, cy, tw, 22, act ? 196 : 138, act ? 110 : 172, act ? 10 : 206, 240);
            int tlw = fb_text_width(sm->tab_labels[t], 1);
            fb_draw_text(fb, tx + (tw - tlw) / 2, cy + 8, 1, 20, 32, 54, 255, sm->tab_labels[t]);
        }
        cy += 28;
    }

    int row_h = 34, gap = 4;
    int vis = (ly + lh - 12 - cy) / (row_h + gap);
    if (vis < 4) vis = 4;
    int rel_sel = sm->sel - sm->row_base;
    int ws = 0;
    if (sm->row_count > vis) {
        ws = rel_sel - vis / 2;
        if (ws < 0) ws = 0;
        if (ws + vis > sm->row_count) ws = sm->row_count - vis;
    }
    if (sm->row_count <= 0) {
        int ew = fb_text_width("(EMPTY)", 1);
        fb_draw_text(fb, lx + (lw - ew) / 2, cy + 32, 1, 66, 94, 128, 255, "(EMPTY)");
    } else {
        for (int r = 0; r < vis && (ws + r) < sm->row_count; r++) {
            const PszSubmenuRow *row = &sm->rows[ws + r];
            int is_sel = (sm->row_base + ws + r) == sm->sel;
            int ry = cy + r * (row_h + gap);
            fb_fill_rect(fb, lx + 10, ry, lw - 20, row_h,
                         is_sel ? 244 : 242, is_sel ? 172 : 248, is_sel ? 30 : 255,
                         is_sel ? 248 : (row->dim ? 168 : 234));
            fb_draw_rect(fb, lx + 10, ry, lw - 20, row_h,
                         is_sel ? 196 : 138, is_sel ? 110 : 172, is_sel ? 10 : 206, 240);
            int tx = lx + 16;
            if (row->status_badge == 1 || row->equipped) {
                vita_draw_menu_icon(13, tx, ry + 9, 16, 16);
                tx += 18;
            } else if (row->status_badge == 2) {
                vita_draw_menu_icon(14, tx, ry + 9, 16, 16);
                tx += 18;
            }
            if (hud == 11) {
                if (row->icon_bank <= 1) {
                    vita_draw_act_icon((int)row->icon_bank, (int)row->icon_spr, tx, ry + 6, 22, 22);
                    tx += 26;
                }
            } else {
                int mslot = (row->icon_bank == 0 && row->icon_spr < 9) ? (int)row->icon_spr
                          : ((row->icon_bank == 1 && row->icon_spr < 4) ? (9 + (int)row->icon_spr) : -1);
                if (mslot >= 0) {
                    vita_draw_menu_icon(mslot, tx, ry + 8, 18, 18);
                    tx += 22;
                }
            }
            uint8_t ta = (is_sel || !row->dim) ? 255 : 150;
            fb_draw_text(fb, tx, ry + 13, 1, 20, 34, 58, ta, row->name);
            if (row->right_tag[0]) {
                int tw = fb_text_width(row->right_tag, 1);
                fb_draw_text(fb, lx + lw - 18 - tw, ry + 13, 1,
                             is_sel ? 66 : 52, is_sel ? 36 : 84, is_sel ? 4 : 122, ta, row->right_tag);
            }
        }
    }

    /* Bottom-Right Detail Card (replaces the 1/4 stats panel in ALL submenus!) */
    int dx = 548, dy = 238, dw = 400, dh = 260;
    if (hud == 11) {
        char thdr[48];
        if (sm->tech_level > 0) snprintf(thdr, sizeof(thdr), "%s  LV %d", sm->detail_name[0] ? sm->detail_name : "TECH", sm->tech_level);
        else snprintf(thdr, sizeof(thdr), "%s", sm->detail_name[0] ? sm->detail_name : "TECHNIQUE");
        draw_psz_win(fb, dx, dy, dw, dh, thdr);

        fb_fill_rect(fb, dx + 10, dy + 44, dw - 20, 96, 246, 251, 255, 242);
        fb_draw_rect(fb, dx + 10, dy + 44, dw - 20, 96, 142, 174, 206, 235);
        if (sm->tech_icon_norm.icon_bank <= 1) vita_draw_act_icon((int)sm->tech_icon_norm.icon_bank, (int)sm->tech_icon_norm.icon_spr, dx + 18, dy + 50, 24, 24);
        fb_draw_text(fb, dx + 48, dy + 58, 1, 20, 36, 66, 255, sm->tech_name_norm[0] ? sm->tech_name_norm : "NORMAL");
        {
            char pb[20]; snprintf(pb, sizeof(pb), "PP %d", sm->tech_pp_norm);
            fb_draw_text(fb, dx + dw - 18 - fb_text_width(pb, 1), dy + 58, 1, 28, 102, 186, 255, pb);
        }
        vita_draw_wrapped(fb, dx + 18, dy + 80, dw - 36, 1, 14, 4, 42, 66, 98, 255, sm->tech_desc_norm);

        fb_fill_rect(fb, dx + 10, dy + 148, dw - 20, 100, 252, 248, 236, 242);
        fb_draw_rect(fb, dx + 10, dy + 148, dw - 20, 100, 204, 154, 72, 235);
        if (sm->tech_icon_chg.icon_bank <= 1) vita_draw_act_icon((int)sm->tech_icon_chg.icon_bank, (int)sm->tech_icon_chg.icon_spr, dx + 18, dy + 154, 24, 24);
        fb_draw_text(fb, dx + 48, dy + 162, 1, 122, 64, 8, 255, sm->tech_name_chg[0] ? sm->tech_name_chg : "CHARGED");
        {
            char pb[20]; snprintf(pb, sizeof(pb), "PP %d", sm->tech_pp_chg);
            fb_draw_text(fb, dx + dw - 18 - fb_text_width(pb, 1), dy + 162, 1, 176, 88, 10, 255, pb);
        }
        vita_draw_wrapped(fb, dx + 18, dy + 184, dw - 36, 1, 14, 4, 74, 58, 36, 255, sm->tech_desc_chg);
    } else if (sm->detail_valid && sm->detail_name[0]) {
        draw_psz_win(fb, dx, dy, dw, dh, sm->detail_name);
        if (sm->detail_rarity > 0) {
            int nstars = sm->detail_rarity > 7 ? 7 : sm->detail_rarity;
            int sx0 = dx + dw - 14 - nstars * 13;
            int sslot = (sm->detail_rarity >= 6) ? 17 : 15;
            for (int si = 0; si < nstars; si++) {
                vita_draw_menu_icon(sslot, sx0 + si * 13, dy + 12, 14, 14);
            }
        }
        fb_fill_rect(fb, dx + 10, dy + 44, dw - 20, dh - 54, 246, 251, 255, 242);
        fb_draw_rect(fb, dx + 10, dy + 44, dw - 20, dh - 54, 142, 174, 206, 235);
        int iy = dy + 54;
        if (sm->detail_subtitle[0]) {
            fb_draw_text(fb, dx + 18, iy, 1, 66, 94, 128, 255, sm->detail_subtitle);
            if (sm->detail_class_mask != 0) {
                int bx = dx + dw - 18 - 7 * 17;
                for (int ci = 0; ci < 7; ci++) {
                    int allow = (sm->detail_class_mask & (1u << ci)) != 0;
                    vita_draw_menu_icon(allow ? (19 + ci) : 18, bx + ci * 17, iy - 5, 16, 16);
                    if (ci == sm->detail_player_cls_grp) {
                        vita_draw_menu_icon(26, bx + ci * 17, iy - 5, 16, 16);
                    }
                }
            }
            iy += 18;
        }
        if (sm->detail_desc[0]) {
            iy = vita_draw_wrapped(fb, dx + 18, iy, dw - 36, 1, 14, 3, 34, 56, 86, 255, sm->detail_desc);
            iy += 4;
        }
        if (sm->stat_count > 0) {
            fb_fill_rect(fb, dx + 18, iy - 2, dw - 36, 1, 150, 178, 206, 200);
            iy += 6;
            for (int s = 0; s < sm->stat_count && s < PSZ_SUB_MAX_STATS; s++) {
                const PszSubmenuStat *st = &sm->stats[s];
                fb_draw_text(fb, dx + 18, iy, 1, 60, 88, 120, 255, st->label);
                int vw = fb_text_width(st->value, 1);
                if (st->delta > 0)      fb_draw_text(fb, dx + dw - 18 - vw, iy, 1, 20, 132, 62, 255, st->value);
                else if (st->delta < 0) fb_draw_text(fb, dx + dw - 18 - vw, iy, 1, 204, 38, 38, 255, st->value);
                else                    fb_draw_text(fb, dx + dw - 18 - vw, iy, 1, 20, 34, 58, 255, st->value);
                iy += 16;
            }
        }
    }

    /* Submenu Action List (popup_mode == 1) or Drop Quantity (popup_mode == 2) */
    if (sm->popup_mode == 1 || sm->popup_mode == 2) {
        int pw = 340;
        int pcnt = sm->popup_count > 4 ? 4 : sm->popup_count;
        int ph = (sm->popup_mode == 2) ? 168 : (80 + pcnt * 42 + (sm->popup_msg[0] ? 42 : 0));
        if (ph < 148) ph = 148;
        int px = (VITA_W - pw) / 2, py = (VITA_H - ph) / 2;
        draw_psz_win(fb, px, py, pw, ph, sm->popup_title[0] ? sm->popup_title : "ACTION");
        int my = py + 48;
        if (sm->popup_msg[0]) {
            my = vita_draw_wrapped(fb, px + 16, my, pw - 32, 1, 14, 3, 22, 42, 74, 255, sm->popup_msg);
            my += 6;
        }
        if (sm->popup_mode == 2) {
            char qb[32];
            snprintf(qb, sizeof(qb), "<  %d / %d  >", sm->popup_qty, sm->popup_max_qty);
            fb_fill_rect(fb, px + 24, my + 8, pw - 48, 42, 244, 176, 36, 246);
            fb_draw_rect(fb, px + 24, my + 8, pw - 48, 42, 196, 110, 10, 255);
            int qw = fb_text_width(qb, 2);
            fb_draw_text(fb, px + (pw - qw) / 2, my + 22, 2, 22, 24, 34, 255, qb);
        } else {
            for (int pi = 0; pi < pcnt; pi++) {
                draw_psz_pill(fb, px + 14, my + pi * 40, pw - 28, 34, pi == sm->popup_cursor,
                              sm->popup_labels[pi], sm->popup_enabled[pi] ? "" : "-", "");
            }
        }
    }

    draw_hint_bar(fb, sm->tab_count > 1
        ? "UP/DOWN: SELECT   X: ACTION   O: BACK   L/R: TABS"
        : "UP/DOWN: SELECT   X: SELECT   O: BACK   START: CLOSE");
}

static void draw_psz_win(uint32_t *fb, int x, int y, int w, int h, const char *title) {
    fb_fill_rect(fb, x + 4, y + 5, w, h, 6, 12, 24, 120);
    fb_fill_rect(fb, x, y, w, h, 168, 204, 232, 236);
    for (int sy = y + 2; sy < y + h - 2; sy += 4) {
        fb_fill_rect(fb, x + 2, sy, w - 4, 1, 118, 160, 198, 42);
    }
    fb_draw_rect(fb, x, y, w, h, 96, 134, 168, 255);
    fb_draw_rect(fb, x + 1, y + 1, w - 2, h - 2, 224, 240, 252, 210);
    int rib_h = 34;
    int cut_w = (w * 80) / 100;
    fb_fill_rect(fb, x + 2, y + 2, cut_w, rib_h, 42, 52, 72, 255);
    fb_fill_rect(fb, x + 2 + cut_w, y + 2, 12, rib_h, 30, 40, 56, 255);
    fb_fill_rect(fb, x + 2, y + 2 + rib_h, w - 4, 2, 42, 52, 72, 255);
    if (title && title[0]) {
        fb_draw_text(fb, x + 15, y + 13, 2, 0, 0, 0, 160, title);
        fb_draw_text(fb, x + 14, y + 12, 2, 255, 255, 255, 255, title);
    }
}

static void draw_psz_pill(uint32_t *fb, int x, int y, int w, int h, int sel,
                          const char *left, const char *right, const char *sub) {
    if (sel) {
        fb_fill_rect(fb, x, y, w, h, 244, 178, 44, 255);
        fb_fill_rect(fb, x + 2, y + 2, w - 4, h / 3, 248, 204, 72, 180);
        fb_draw_rect(fb, x, y, w, h, 208, 128, 16, 255);
        fb_fill_rect(fb, x + 8, y + h / 2 - 4, 8, 8, 26, 26, 42, 255);
    } else {
        fb_fill_rect(fb, x, y, w, h, 255, 255, 255, 226);
        fb_draw_rect(fb, x, y, w, h, 150, 180, 210, 210);
    }
    int tx = x + (sel ? 24 : 12);
    int my = (sub && sub[0]) ? (y + 7) : (y + (h - 14) / 2);
    fb_draw_text(fb, tx, my, 2, 26, 26, 42, 255, left);
    if (right && right[0]) {
        int rw = fb_text_width(right, 2);
        fb_draw_text(fb, x + w - rw - 10, my, 2, 42, 52, 72, 255, right);
    }
    if (sub && sub[0]) {
        fb_draw_text(fb, tx, my + 18, 1, 52, 68, 88, 255, sub);
    }
}

static void draw_hint_bar(uint32_t *fb, const char *txt) {
    char swapped[160];
    const char *use = txt;
    if (g_swap_xo && txt) {
        size_t len = strlen(txt);
        if (len >= sizeof(swapped)) len = sizeof(swapped) - 1;
        memcpy(swapped, txt, len);
        swapped[len] = '\0';
        for (size_t i = 0; i + 1 < len; i++) {
            int at_tok = (i == 0 || swapped[i - 1] == ' ' || swapped[i - 1] == '+' || swapped[i - 1] == '/');
            if (at_tok && swapped[i + 1] == ':') {
                if (swapped[i] == 'X') swapped[i] = 'O';
                else if (swapped[i] == 'O') swapped[i] = 'X';
            }
        }
        use = swapped;
    }
    int tw = fb_text_width(use, 1);
    int bw = tw + 30;
    int bx = (VITA_W - bw) / 2;
    int by = VITA_H - 30;
    fb_fill_rect(fb, bx, by, bw, 22, 168, 204, 232, 224);
    fb_fill_rect(fb, bx, by, bw, 2, 42, 52, 72, 255);
    fb_draw_rect(fb, bx, by, bw, 22, 112, 152, 188, 255);
    fb_draw_text(fb, bx + 15, by + 8, 1, 26, 26, 42, 255, use);
}

static void draw_pso_status_card(uint32_t *fb, const PszFrontendUiState *fe) {
    const char *pname = "HUNTER";
    if (fe->active_slot >= 0 && fe->active_slot < 3 && fe->slots[fe->active_slot].name[0]) {
        pname = fe->slots[fe->active_slot].name;
    }
    int x = 10, y = 10, w = 204, h = 84;
    fb_fill_rect(fb, x, y, w, h, 200, 215, 235, 238);
    fb_draw_rect(fb, x, y, w, h, 120, 160, 210, 255);
    fb_fill_rect(fb, x + 10, y + 11, 10, 10, 212, 48, 48, 255);
    fb_draw_text(fb, x + 26, y + 10, 2, 26, 37, 64, 255, pname);
    char lvbuf[16];
    snprintf(lvbuf, sizeof(lvbuf), "LV%d", fe->play_lv > 0 ? fe->play_lv : 1);
    fb_draw_text(fb, x + w - fb_text_width(lvbuf, 1) - 10, y + 14, 1, 43, 74, 120, 255, lvbuf);

    int hp = fe->play_hp < 0 ? 0 : (fe->play_hp > fe->play_max_hp ? fe->play_max_hp : fe->play_hp);
    int pp = fe->play_pp < 0 ? 0 : (fe->play_pp > fe->play_max_pp ? fe->play_max_pp : fe->play_pp);
    int hp_w = fe->play_max_hp > 0 ? (hp * 116) / fe->play_max_hp : 116;
    int pp_w = fe->play_max_pp > 0 ? (pp * 116) / fe->play_max_pp : 116;
    char vb[24];
    fb_draw_text(fb, x + 10, y + 38, 1, 74, 90, 120, 255, "HP");
    fb_fill_rect(fb, x + 28, y + 37, 116, 10, 160, 174, 194, 255);
    fb_fill_rect(fb, x + 28, y + 37, hp_w, 10, 40, 184, 72, 255);
    snprintf(vb, sizeof(vb), "%d/%d", hp, fe->play_max_hp);
    fb_draw_text(fb, x + w - fb_text_width(vb, 1) - 8, y + 38, 1, 26, 37, 64, 255, vb);

    fb_draw_text(fb, x + 10, y + 58, 1, 74, 90, 120, 255, "PP");
    fb_fill_rect(fb, x + 28, y + 57, 116, 10, 160, 174, 194, 255);
    fb_fill_rect(fb, x + 28, y + 57, pp_w, 10, 40, 120, 216, 255);
    snprintf(vb, sizeof(vb), "%d/%d", pp, fe->play_max_pp);
    fb_draw_text(fb, x + w - fb_text_width(vb, 1) - 8, y + 58, 1, 26, 37, 64, 255, vb);
}

static void draw_pso_info_panel(uint32_t *fb, const PszFrontendUiState *fe, int compact) {
    int x = compact ? 700 : 586;
    int y = compact ? 264 : 278;
    int w = compact ? 248 : 356;
    int h = compact ? 254 : 234;
    fb_fill_rect(fb, x, y, w, h, 200, 215, 235, 238);
    fb_draw_rect(fb, x, y, w, h, 120, 160, 210, 255);
    fb_fill_rect(fb, x + 2, y + 2, w - 4, 28, 50, 80, 130, 210);
    char hdr[32];
    snprintf(hdr, sizeof(hdr), "< L %d/4 R >", (g_pso_info_page & 3) + 1);
    fb_draw_text(fb, x + (w - fb_text_width(hdr, 2)) / 2, y + 9, 2, 232, 238, 248, 255, hdr);

    const char *pcls = "HUNTER";
    if (fe->active_slot >= 0 && fe->active_slot < 3) {
        int cid = fe->slots[fe->active_slot].class_id;
        if (cid >= 0 && cid < 14) pcls = kClassNames[cid];
    }
    const char *keys[5];
    char vals[5][32];
    int pg = g_pso_info_page & 3;
    if (pg == 0) {
        keys[0]="LV";      snprintf(vals[0],32,"%d", fe->play_lv);
        keys[1]="TYPE";    snprintf(vals[1],32,"%s", pcls);
        keys[2]="EXP";     snprintf(vals[2],32,"%d", fe->play_exp);
        keys[3]="NEXT LV"; snprintf(vals[3],32,"%d", fe->play_next_exp);
        keys[4]="MESETA";  snprintf(vals[4],32,"%d", fe->play_meseta);
    } else if (pg == 1) {
        keys[0]="ATP";     snprintf(vals[0],32,"%d", fe->play_atp);
        keys[1]="ATA";     snprintf(vals[1],32,"%d", fe->play_ata);
        keys[2]="HP";      snprintf(vals[2],32,"%d/%d", fe->play_hp, fe->play_max_hp);
        keys[3]="PP";      snprintf(vals[3],32,"%d/%d", fe->play_pp, fe->play_max_pp);
        keys[4]="PB";      snprintf(vals[4],32,"%d%%", fe->play_pb);
    } else if (pg == 2) {
        keys[0]="DFP";     snprintf(vals[0],32,"%d", fe->play_dfp);
        keys[1]="EVP";     snprintf(vals[1],32,"%d", fe->play_evp);
        keys[2]="MST";     snprintf(vals[2],32,"%d", fe->play_mst);
        keys[3]="CLASS";   snprintf(vals[3],32,"%s", pcls);
        keys[4]="STATUS";  snprintf(vals[4],32,"%s", fe->play_hp > 0 ? "NORMAL" : "KO");
    } else {
        keys[0]="RES";     snprintf(vals[0],32,"%uX HD", g_res_scale);
        keys[1]="FPS";     snprintf(vals[1],32,"%u FPS", g_fps_mode);
        keys[2]="MESETA";  snprintf(vals[2],32,"%d", fe->play_meseta);
        keys[3]="PB";      snprintf(vals[3],32,"%d%%", fe->play_pb);
        keys[4]="PALETTE"; snprintf(vals[4],32,"PAGE %d", fe->pal_page == 1 ? 2 : 1);
    }
    int sc = compact ? 1 : 2;
    int rh = compact ? 36 : 36;
    for (int i = 0; i < 5; i++) {
        int ry = y + 42 + i * rh;
        fb_draw_text(fb, x + 14, ry, sc, 74, 90, 120, 255, keys[i]);
        fb_draw_text(fb, x + w - fb_text_width(vals[i], sc) - 14, ry, sc, 26, 37, 64, 255, vals[i]);
        if (i < 4) fb_fill_rect(fb, x + 12, ry + rh - 10, w - 24, 1, 100, 140, 190, 60);
    }
}

static int get_start_submenu_blits(int hud_id, int out[3][8]) {
    if (hud_id == 4 || hud_id == 5 || hud_id == 6) {
        int b0[8] = { 0, 37, 166, 130,  234, 276, 286, 224 };
        int b1[8] = { 166, 37, 90, 154, 532, 260, 155, 265 };
        memcpy(out[0], b0, sizeof(b0)); memcpy(out[1], b1, sizeof(b1)); return 2;
    }
    if (hud_id == 3) {
        int b0[8] = { 0, 37, 121, 134,   12, 156, 200, 222 };
        int b1[8] = { 121, 37, 135, 86, 240, 290, 338, 215 };
        int b2[8] = { 121, 123, 135, 68, 596, 312, 344, 173 };
        memcpy(out[0], b0, sizeof(b0)); memcpy(out[1], b1, sizeof(b1)); memcpy(out[2], b2, sizeof(b2)); return 3;
    }
    if (hud_id == 11) {
        int b0[8] = { 0, 37, 85, 114,   236, 282, 162, 217 };
        int b1[8] = { 85, 37, 171, 154, 410, 262, 280, 252 };
        memcpy(out[0], b0, sizeof(b0)); memcpy(out[1], b1, sizeof(b1)); return 2;
    }
    int b0[8] = { 0, 37, 256, 154,  238, 262, 444, 267 };
    memcpy(out[0], b0, sizeof(b0)); return 1;
}

static const char *sm_item_name(int id) {
    switch (id) {
        case 0: return "EQUIP";
        case 1: return "ITEMS";
        case 2: return "PALETTE";
        case 3: return "MAGS";
        case 4: return "TECHS";
        case 5: return "QUEST";
        case 6: return "QUEST INFO";
        case 7: return "ABANDON";
        case 8: return "EVENT";
        case 9: return "PARTY";
        case 10: return "SYSTEM";
        case 11: return "SAVE";
        case 12: return "TITLE";
        case 13: return "OPTIONS";
        default: return "MENU";
    }
}

static const char *hud_sub_label(int hud) {
    switch (hud) {
        case 3: return "PALETTE";
        case 4: return "ITEMS";
        case 5: return "EQUIP";
        case 6: return "MAGS";
        case 7: return "REVIVE";
        case 8: return "QUEST INFO";
        case 9: return "QUEST";
        case 11: return "TECHNIQUES";
        case 12: return "SAVE";
        case 13: return "SYSTEM";
        case 17: return "PARTY";
        case 18: return "EVENT";
        default: return "MENU";
    }
}

static void render_vita_overlays(uint32_t *fb, const PszFrontendUiState *fe, uint32_t slot) {
    if (g_single_swapped) {
        fb_fill_rect(fb, 0, 0, VITA_W, VITA_H, 4, 8, 18, 175);
        int dw = (VITA_H * DS_W) / DS_H, dh = VITA_H;
        int dx = (VITA_W - dw) / 2;
        gxm_blit_256(&g_gxm.e1_tex[slot], 0, 0, 0, DS_W, DS_H, dx, 0, dw, dh);
        draw_hint_bar(fb, "SELECT: RETURN TO SINGLE-SCREEN");
        return;
    }

    if (fe->gs == 0) {
        /* Title Screen emblem + blinking PRESS START */
        const char *t1 = "PHANTASY STAR";
        const char *t2 = "ZERO";
        int w1 = fb_text_width(t1, 5);
        int w2 = fb_text_width(t2, 6);
        fb_draw_text(fb, (VITA_W - w1) / 2 + 3, 98, 5, 6, 12, 28, 200, t1);
        fb_draw_text(fb, (VITA_W - w1) / 2, 95, 5, 240, 247, 255, 255, t1);
        fb_fill_rect(fb, (VITA_W - 420) / 2, 144, 420, 3, 148, 210, 255, 220);
        fb_draw_text(fb, (VITA_W - w2) / 2 + 3, 160, 6, 6, 12, 28, 200, t2);
        fb_draw_text(fb, (VITA_W - w2) / 2, 157, 6, 152, 214, 255, 255, t2);
        if (((fe->frame_tick >> 5) & 1) == 0) {
            const char *ps = "PRESS START";
            int pw = fb_text_width(ps, 3) + 44;
            int px = (VITA_W - pw) / 2, py = 434;
            fb_fill_rect(fb, px, py, pw, 42, 18, 34, 62, 215);
            fb_draw_rect(fb, px, py, pw, 42, 132, 198, 246, 255);
            fb_draw_text(fb, px + 22, py + 11, 3, 255, 255, 255, 255, ps);
        }
        return;
    }

    if (fe->gs == 3) {
        if (fe->page_id == 0) {
            /* Scrollable 15-Slot Select File (7 visible rows + vertical scrollbar + 2 side-by-side footer buttons) */
            int spg = (fe->save_page >= 0 && fe->save_page < 5) ? fe->save_page : 0;
            int abs_slot = (fe->cursor >= 0 && fe->cursor < 3) ? (spg * 3 + fe->cursor) : (spg * 3);
            int vis_slots = 7;
            int win_start = abs_slot - 3;
            if (win_start < 0) win_start = 0;
            if (win_start > 15 - vis_slots) win_start = 15 - vis_slots;

            draw_psz_win(fb, 24, 24, 412, 472, "SELECT FILE");
            int lx = 34, ly = 70, lw = 380, row_h = 44, gap = 5;
            for (int vi = 0; vi < vis_slots; vi++) {
                int si = win_start + vi;
                int occ = 0, cid = 0, lv = 1, mst = 0;
                const char *sname = "";
                if (fe->all_slots_valid) {
                    occ = fe->all_slots[si].occupied;
                    cid = fe->all_slots[si].class_id;
                    lv  = fe->all_slots[si].level > 0 ? fe->all_slots[si].level : 1;
                    mst = fe->all_slots[si].meseta;
                    sname = fe->all_slots[si].name;
                } else {
                    int local = si - spg * 3;
                    if (local >= 0 && local < 3) {
                        occ = fe->slots[local].occupied;
                        cid = fe->slots[local].class_id;
                        lv  = fe->slots[local].level > 0 ? fe->slots[local].level : 1;
                        mst = fe->slots[local].meseta;
                        sname = fe->slots[local].name;
                    }
                }
                int is_sel = (fe->cursor >= 0 && fe->cursor < 3 && si == abs_slot);
                int ry = ly + vi * (row_h + gap);
                char l[48], r[24], s[48];
                if (occ) {
                    const char *cn = (cid >= 0 && cid < 14) ? kClassNames[cid] : "HUNTER";
                    snprintf(l, sizeof(l), "%d. %s", si + 1, (sname && sname[0]) ? sname : "HUNTER");
                    snprintf(r, sizeof(r), "LV %d", lv);
                    snprintf(s, sizeof(s), "%s  %d MST", cn, mst);
                    draw_psz_pill(fb, lx, ry, lw, row_h, is_sel, l, r, s);
                } else {
                    snprintf(l, sizeof(l), "%d. NEW CHARACTER", si + 1);
                    snprintf(s, sizeof(s), "EMPTY SLOT %d OF 15", si + 1);
                    draw_psz_pill(fb, lx, ry, lw, row_h, is_sel, l, "", s);
                }
            }
            /* Vertical scrollbar track + thumb */
            int sb_x = lx + lw + 6, sb_y = ly, sb_h = vis_slots * (row_h + gap) - gap;
            int th_h = (sb_h * vis_slots) / 15;
            int th_y = sb_y + ((sb_h - th_h) * win_start) / (15 - vis_slots);
            fb_fill_rect(fb, sb_x, sb_y, 6, sb_h, 148, 178, 210, 150);
            fb_fill_rect(fb, sb_x, th_y, 6, th_h, 46, 128, 208, 240);

            /* 2 side-by-side footer buttons */
            int fy = ly + sb_h + 14;
            int fw = (lw + 12 - 8) / 2;
            draw_psz_pill(fb, lx, fy, fw, 42, fe->cursor == 3, "OPTIONS", "", "");
            draw_psz_pill(fb, lx + fw + 8, fy, fw, 42, fe->cursor == 4, "TITLE SCREEN", "", "");
            draw_hint_bar(fb, "UP/DOWN: SCROLL SLOTS (1-15)   X: SELECT   O: TITLE   L/R: JUMP PAGE");
            return;
        }
        if (fe->page_id == 2) {
            draw_psz_win(fb, 24, 28, 412, 388, "SELECT MODE");
            const char *modes[5] = { "STORY MODE", "MULTI-PLAY", "PLAY ALONE / WFC", "DRESSING ROOM", "DELETE CHARACTER" };
            for (int i = 0; i < 5; i++) {
                draw_psz_pill(fb, 34, 74 + i * 54, 392, 46, fe->cursor == i, modes[i], "", "");
            }
            draw_hint_bar(fb, "X: CONFIRM   O: CHANGE FILE   L/R: ROTATE");
            return;
        }
        if (fe->page_id == 1) {
            draw_psz_win(fb, 280, 170, 400, 196, "DELETE CHARACTER?");
            draw_psz_pill(fb, 294, 224, 372, 46, fe->cursor == 0, "YES - DELETE", "", "");
            draw_psz_pill(fb, 294, 282, 372, 46, fe->cursor != 0, "NO - CANCEL", "", "");
            draw_hint_bar(fb, "X: CONFIRM   O: CANCEL");
            return;
        }
    }

    if (fe->gs == 9) {
        if (fe->page_id == 0) {
            if (fe->sub_cursor == 0) {
                /* Panoramic Race Select: Stepper + 3 Horizontal Race Tabs + Huge ROM Race Art + Verbatim DS Desc */
                int r_sel = fe->cursor;
                if (r_sel < 0) r_sel = 0; else if (r_sel > 2) r_sel = 2;
                vita_draw_stepper(fb, 0, "1. RACE");
                int wx = 34, wy = 48, ww = 892, wh = 450;
                draw_psz_win(fb, wx, wy, ww, wh, "SELECT RACE");
                int tab_w = (ww - 44) / 3;
                for (int r = 0; r < 3; r++) {
                    char cl[16];
                    snprintf(cl, sizeof(cl), "%d CLASSES", r == 0 ? 6 : 4);
                    draw_psz_pill(fb, wx + 14 + r * (tab_w + 8), wy + 46, tab_w, 40, fe->cursor == r, kRaceNames[r], cl, "");
                }
                int ax = wx + 14, ay = wy + 96, aw = ww - 28, ah = 266;
                fb_fill_rect(fb, ax, ay, aw, ah, 236, 245, 255, 242);
                fb_draw_rect(fb, ax, ay, aw, ah, 122, 162, 202, 240);
                vita_ensure_race_art();
                if (g_gxm.race_art_ready > 0) {
                    int fit_w = aw - 16, fit_h = (fit_w * 116) / 252;
                    if (fit_h > ah - 12) { fit_h = ah - 12; fit_w = (fit_h * 252) / 116; }
                    int ix = ax + (aw - fit_w) / 2, iy = ay + (ah - fit_h) / 2;
                    gxm_push_2d_quad(&g_gxm.race_art_tex[r_sel], 1, (float)ix, (float)iy, (float)fit_w, (float)fit_h,
                                     0.0f, 0.0f, 252.0f / 256.0f, 1.0f, 0xffffffffu);
                }
                fb_fill_rect(fb, ax, ay + ah + 8, aw, 68, 246, 251, 255, 244);
                fb_draw_rect(fb, ax, ay + ah + 8, aw, 68, 138, 174, 208, 235);
                fb_draw_text(fb, ax + 14, ay + ah + 16, 2, 18, 42, 78, 255, kRaceNames[r_sel]);
                vita_draw_wrapped(fb, ax + 14, ay + ah + 38, aw - 28, 1, 14, 2, 34, 62, 98, 255, kRaceDsDesc[r_sel]);
                draw_hint_bar(fb, "LEFT/RIGHT: SWITCH RACE   X: NEXT CLASS   O: FILE SELECT");
            } else {
                /* Static Non-Expanding Class Select: Stepper + Static Left Class List + Right Hardware 3D Art Showcase */
                int ri = fe->sub_cursor - 1;
                if (ri < 0) ri = 0; else if (ri > 2) ri = 2;
                int cnt = (ri == 0) ? 6 : 4;
                int sel_i = fe->cursor;
                if (sel_i < 0) sel_i = 0; else if (sel_i >= cnt) sel_i = cnt - 1;
                int sel_cid = kRaceClasses[ri][sel_i];
                char s1[32];
                snprintf(s1, sizeof(s1), "1. RACE: %s", kRaceNames[ri]);
                vita_draw_stepper(fb, 1, s1);

                draw_psz_win(fb, 26, 48, 272, 450, "CHOOSE CLASS");
                for (int i = 0; i < cnt; i++) {
                    int cid = kRaceClasses[ri][i];
                    draw_psz_pill(fb, 36, 94 + i * 58, 252, 50, fe->cursor == i, kClassNames[cid], "", kClassArch[cid]);
                }

                /* Right Showcase Header + Frame around live 3D art (326, 92, 596, 256) + Verbatim DS Description */
                int rx = 312, ry = 48, rw = 624, rh = 450;
                char chdr[64];
                snprintf(chdr, sizeof(chdr), "%s - %s", kClassNames[sel_cid], kClassArch[sel_cid]);
                fb_fill_rect(fb, rx, ry, rw, 38, 42, 52, 72, 255);
                fb_draw_rect(fb, rx, ry, rw, rh, 96, 134, 168, 255);
                fb_draw_text(fb, rx + 14, ry + 12, 2, 255, 255, 255, 255, chdr);
                fb_draw_rect(fb, 326, 92, 596, 256, 122, 162, 202, 245);
                fb_fill_rect(fb, 326, 356, 596, 132, 246, 251, 255, 244);
                fb_draw_rect(fb, 326, 356, 596, 132, 138, 174, 208, 240);
                fb_draw_text(fb, 342, 370, 2, 18, 42, 78, 255, kClassNames[sel_cid]);
                vita_draw_wrapped(fb, 342, 398, 564, 1, 16, 4, 34, 62, 98, 255, kClassDsDesc[sel_cid]);
                draw_hint_bar(fb, "UP/DOWN: SELECT CLASS   X: CUSTOMIZE   O: RACE SELECT");
            }
            return;
        }
        if (fe->page_id == 1) {
            int is_cast = (fe->cc_class_id >= 10 && fe->cc_class_id <= 13);
            const char *lbls_org[7]  = { "HAIR STYLE", "HAIR COLOR", "COSTUME COLOR", "SKIN TONE", "VOICE TYPE", "MAG COLOR", "NEXT: NAME >" };
            const char *lbls_cast[7] = { "HEAD PARTS", "BODY COLOR A", "BODY COLOR B", "BODY COLOR C", "VOICE TYPE", "MAG COLOR", "NEXT: NAME >" };
            const char **lbls = is_cast ? lbls_cast : lbls_org;
            int vals[6] = { fe->cc_head, fe->cc_hair_col, fe->cc_costume, fe->cc_skin, fe->cc_voice, fe->cc_mag_col };
            int maxv[6] = { 4, 3, 5, 3, 8, 5 };
            int nrows = fe->dressing_room ? 6 : 7;
            draw_psz_win(fb, 24, 24, 400, 74 + nrows * 48, fe->dressing_room ? "DRESSING ROOM" : "CUSTOMIZE");
            for (int i = 0; i < nrows; i++) {
                int is_act = (i == 6 || (fe->dressing_room && i == 5));
                char tag[16] = "";
                if (!is_act) {
                    if (i == 4 && vals[i] >= 8) snprintf(tag, sizeof(tag), "< NONE >");
                    else {
                        int v = vals[i] < 0 ? 0 : (vals[i] >= maxv[i] ? maxv[i] - 1 : vals[i]);
                        snprintf(tag, sizeof(tag), "< %d/%d >", v + 1, maxv[i]);
                    }
                }
                draw_psz_pill(fb, 34, 70 + i * 46, 380, 40, fe->cursor == i,
                              (fe->dressing_room && i == 5) ? "SAVE CHANGES >" : lbls[i], tag, "");
            }
            draw_hint_bar(fb, "LEFT/RIGHT: CHANGE   X: NEXT   SQ: VOICE   L/R: ROTATE   O: BACK");
            return;
        }
        if (fe->page_id == 2) {
            /* Touchable Name Entry keyboard (transparent DS sub-screen, capped white fade) */
            int dw = 480, dh = 360;
            int dx = (VITA_W - dw) / 2, dy = (VITA_H - dh) / 2 - 12;
            gxm_blit_256(&g_gxm.e1_tex[slot], 1, 0, 0, DS_W, DS_H, dx, dy, dw, dh);
            draw_hint_bar(fb, "TOUCH OR D-PAD+X: TYPE   O: BACKSPACE   START+X: FINISH");
            return;
        }
        if (fe->page_id == 3) {
            draw_psz_win(fb, 24, 28, 412, 260, "CONFIRM CHARACTER");
            draw_psz_pill(fb, 34, 80, 392, 48, fe->cursor == 0, "YES - BEGIN ADVENTURE", "", fe->cc_name[0] ? fe->cc_name : "HUNTER");
            draw_psz_pill(fb, 34, 142, 392, 48, fe->cursor != 0, "NO - EDIT NAME", "", "");
            draw_hint_bar(fb, "X: CONFIRM   O: BACK");
            return;
        }
    }

    if (fe->gs == 4 || fe->gs == 5 || fe->gs == 6) {
        /* True Single-Screen Multi-Play Lobby: left icy-blue glass panel + right live 3D party avatars! */
        const char *title = (fe->gs == 4) ? "MULTI-PLAY LOBBY" : "ONLINE / WIRELESS";
        int lstate = fe->page_id;
        int peers  = fe->sub_cursor > 0 ? fe->sub_cursor : 1;
        int lmode  = fe->play_lv;
        int rstat  = fe->play_pb;
        draw_psz_win(fb, 24, 24, 480, 408, title);
        int cy = 74;
        if (fe->gs != 4) {
            draw_psz_pill(fb, 36, cy, 456, 56, 1, "MULTI-PLAY RELAY", "", "USE MULTI-PLAY TO HOST OR JOIN PARTIES");
        } else if (lstate == 0) {
            draw_psz_pill(fb, 36, cy,      456, 56, fe->cursor == 0, "FORM PARTY", "HOST",   "OPEN A NEW MULTI-PLAY ROOM (UP TO 4)");
            draw_psz_pill(fb, 36, cy + 64, 456, 56, fe->cursor != 0, "JOIN PARTY", "SEARCH", "BROWSE OPEN ROOMS ON THE RELAY");
        } else if (lstate == 1) {
            char sb[64];
            snprintf(sb, sizeof(sb), "ROOM OPEN - %d / 4 PLAYERS", peers);
            draw_psz_pill(fb, 36, cy, 456, 56, peers < 2, sb, "HOST",
                          peers >= 2 ? "PRESS CONFIRM TO LOCK ENTRY" : "WAITING FOR HUNTERS TO JOIN...");
            if (peers >= 2) {
                draw_psz_pill(fb, 36, cy + 64, 456, 52, 1, "LOCK PARTY & PREPARE", "READY", "");
            }
        } else if (lstate == 2) {
            int rcnt = fe->item_count;
            if (rcnt <= 0) {
                draw_psz_pill(fb, 36, cy, 456, 56, 1, "SCANNING FOR OPEN PARTIES...", "SCAN", "OPEN ROOMS APPEAR AUTOMATICALLY");
            } else {
                for (int i = 0; i < rcnt && i < 4; i++) {
                    const char *rn = (i < 3) ? fe->party[i].name : fe->target_name;
                    char lb[48];
                    snprintf(lb, sizeof(lb), "%d. %s", i + 1, (rn && rn[0]) ? rn : "OPEN PARTY");
                    draw_psz_pill(fb, 36, cy + i * 54, 456, 48, fe->cursor == i, lb, "JOIN", "");
                }
            }
        } else if (lstate == 3) {
            char sb[64];
            snprintf(sb, sizeof(sb), "JOINED PARTY - %d / 4 PLAYERS", peers);
            draw_psz_pill(fb, 36, cy, 456, 56, 1, sb, "GUEST", "WAITING FOR LEADER TO LOCK ENTRY...");
        } else if (lstate == 4) {
            char sb[64];
            snprintf(sb, sizeof(sb), "PARTY LOCKED - %d / 4 HUNTERS", peers);
            draw_psz_pill(fb, 36, cy, 456, 56, lmode != 0 || rstat == 2, sb, rstat == 2 ? "GO!" : "LOCKED",
                          rstat == 2 ? "DEPARTING TO DAIRON CITY..." : (lmode == 0 ? "PRESS CONFIRM TO DEPART!" : "WAITING FOR LEADER..."));
            if (lmode == 0 && rstat != 2 && peers >= 2) {
                draw_psz_pill(fb, 36, cy + 64, 456, 52, 1, "DEPART TO DAIRON CITY", "GO!", "");
            }
        } else {
            draw_psz_pill(fb, 36, cy, 456, 56, 1, "CONNECTION LOST", "RETURN", "PRESS CONFIRM TO RETURN TO LOBBY");
        }
        draw_hint_bar(fb, g_swap_xo
            ? "D-PAD: MOVE   O: SELECT   X: BACK   SELECT: PICTOCHAT / DS VIEW"
            : "D-PAD: MOVE   X: SELECT   O: BACK   SELECT: PICTOCHAT / DS VIEW");
        return;
    }

    if (fe->gs == 10 || g_vita_in_game_opt) {
        if (g_dev_mode && g_vita_opt_tab == 1) {
            char hdr[64];
            if (fe->gs == 1 && fe->play_lv > 0)
                snprintf(hdr, sizeof(hdr), "DEV TOOLS (LV %d)  [L/R: SETTINGS]", fe->play_lv);
            else
                snprintf(hdr, sizeof(hdr), "DEV TOOLS  [L/R: SETTINGS]");
            draw_psz_win(fb, 24, 16, 520, 444, hdr);
            char exp_val[32];
            snprintf(exp_val, sizeof(exp_val), "< %dX >", g_dev_exp_mult);
            const char *god_val = g_dev_god_mode ? "< ON >" : "< OFF >";
            const char *pp_val  = g_dev_inf_pp   ? "< ON >" : "< OFF >";
            draw_psz_pill(fb, 34, 62,  500, 46, g_vita_opt_cur == 0, "EXP MULTIPLIER",       exp_val,   "SCALES ALL ENEMY & BOSS EXP (1X/5X/20X/100X)");
            draw_psz_pill(fb, 34, 114, 500, 46, g_vita_opt_cur == 1, "LEVEL UP (+1 LV)",     "RUN NOW", "REAL STAT RECALC + HP/PP REFILL (IN-GAME)");
            draw_psz_pill(fb, 34, 166, 500, 42, g_vita_opt_cur == 2, "LEVEL UP FAST (+5 LV)","RUN NOW", "");
            draw_psz_pill(fb, 34, 214, 500, 42, g_vita_opt_cur == 3, "GOD MODE (INF HP)",    god_val,   "");
            draw_psz_pill(fb, 34, 262, 500, 42, g_vita_opt_cur == 4, "INFINITE PP",          pp_val,    "");
            draw_psz_pill(fb, 34, 310, 500, 42, g_vita_opt_cur == 5, "+100,000 MESETA",      "ADD NOW", "");
            draw_psz_pill(fb, 34, 358, 500, 42, g_vita_opt_cur == 6, "REFILL HP & PP",       "HEAL NOW","");
            draw_hint_bar(fb, g_swap_xo
                ? "L/R: SETTINGS   UP/DOWN: MOVE   O: RUN/TOGGLE   X: CLOSE"
                : "L/R: SETTINGS   UP/DOWN: MOVE   X: RUN/TOGGLE   O: CLOSE");
            return;
        }
        const char *opt_hdr = g_dev_mode
            ? (g_vita_in_game_opt ? "OPTIONS  [L/R: DEV TOOLS]" : "OPTIONS  [L/R: DEV TOOLS]")
            : (g_vita_in_game_opt ? "OPTIONS - PS VITA" : "OPTIONS");
        draw_psz_win(fb, 24, 16, 520, 444, opt_hdr);
        const char *xo_val   = g_swap_xo         ? "< JAPANESE (O) >"   : "< WESTERN (X) >";
        const char *lmw_val  = g_live_menu_walk  ? "< ON (PSO/PSU) >"   : "< OFF (CLASSIC) >";
        const char *cam_val  = g_cam_auto_follow ? "< ON (CLASSIC) >"   : "< OFF (FREE) >";
        char sens_val[32];
        snprintf(sens_val, sizeof(sens_val), "< %d%% >", g_cam_rstick_sens);
        const char *skip_val = g_skip_intro      ? "< ON >"             : "< OFF >";
        const char *fps_val  = g_show_fps        ? "< SHOW >"           : "< HIDE >";
        const char *rt_val   = g_rear_touch_dodge ? "< ON (BACK TOUCH) >" : "< OFF (L2 ONLY) >";
        const char *back_lbl = g_swap_xo         ? "X: BACK"            : "O: BACK";
        draw_psz_pill(fb, 34, 60,  500, 46, g_vita_opt_cur == 0, "CONFIRM & INTERACT",    xo_val,   "X=OK/TALK/PICKUP (WESTERN) OR O (JP)");
        draw_psz_pill(fb, 34, 110, 500, 46, g_vita_opt_cur == 1, "LIVE MENU WALK",        lmw_val,  "WALK WITH STICK WHILE D-PAD NAVS MENU");
        draw_psz_pill(fb, 34, 160, 500, 44, g_vita_opt_cur == 2, "CAMERA AUTO-FOLLOW",    cam_val,  "");
        draw_psz_pill(fb, 34, 208, 500, 44, g_vita_opt_cur == 3, "RIGHT-STICK CAMERA",    sens_val, "");
        draw_psz_pill(fb, 34, 256, 500, 44, g_vita_opt_cur == 4, "SKIP INTRO LOGOS",      skip_val, "");
        draw_psz_pill(fb, 34, 304, 500, 44, g_vita_opt_cur == 5, "FPS COUNTER",           fps_val,  "");
        draw_psz_pill(fb, 34, 352, 500, 44, g_vita_opt_cur == 6, "REAR TOUCH DODGE",      rt_val,   "");
        draw_psz_pill(fb, 34, 400, 500, 44, g_vita_opt_cur == 7,
                      g_vita_in_game_opt ? "CLOSE OPTIONS" : "RETURN TO SELECT FILE", back_lbl, "");
        draw_hint_bar(fb, g_swap_xo
            ? (g_dev_mode ? "L/R: DEV TOOLS   UP/DOWN: MOVE   LEFT/RIGHT/O: CHANGE   X: BACK"
                          : "UP/DOWN: MOVE   LEFT/RIGHT/O: CHANGE   X: BACK")
            : (g_dev_mode ? "L/R: DEV TOOLS   UP/DOWN: MOVE   LEFT/RIGHT/X: CHANGE   O: BACK"
                          : "UP/DOWN: MOVE   LEFT/RIGHT/X: CHANGE   O: BACK"));
        return;
    }

    if (fe->gs == 8 || (fe->gs == 1 && g_shop_ui.active && g_shop_ui.view_mode > 0)) {
        /* Native psz-godot ShopColumns Glass UI at 960x544 (matching tools/shop-3d/item):
         *   Far-left LIST panel (x=18..318) + middle DETAIL panel (x=330..586) + unobstructed Shopkeeper right! */
        /* Native transition frame (Root <-> List or exiting shop): keep 3D backdrop clean, ZERO DS flash! */
        if (g_shop_ui.active && g_shop_ui.view_mode == 3) return;
        if (g_shop_ui.active && g_shop_ui.view_mode > 0) {
            const PszShopUiState *sh = &g_shop_ui;
            int lx = 18, ly = 24, lw = 302;
            int lh = (sh->view_mode == 1) ? 286 : 496;
            int hdr_h = 32, hint_h = 28, pad = 8;
            int is_pd = (sh->currency_type == 1);
            char bag_b[24] = "", wal_v[32];
            if (sh->bag_cap > 0) snprintf(bag_b, sizeof(bag_b), "BAG %d/%d", sh->bag_used, sh->bag_cap);
            if (is_pd) snprintf(wal_v, sizeof(wal_v), "%d PD", sh->photon_drops);
            else       snprintf(wal_v, sizeof(wal_v), "%d M", sh->meseta);

            /* Left translucent icy-blue scanline glass panel */
            fb_fill_rect(fb, lx, ly, lw, lh, 168, 204, 232, 214);
            for (int sy = ly + 2; sy < ly + lh; sy += 4) fb_fill_rect(fb, lx, sy, lw, 2, 120, 160, 200, 26);
            fb_draw_rect(fb, lx, ly, lw, lh, 122, 160, 192, 235);
            /* Slanted dark header */
            fb_fill_rect(fb, lx, ly, lw, hdr_h, 42, 52, 72, 255);
            fb_fill_rect(fb, lx + (lw * 74) / 100, ly, lw - (lw * 74) / 100, hdr_h, 30, 40, 56, 255);
            fb_fill_rect(fb, lx, ly + hdr_h - 2, lw, 2, 20, 28, 42, 255);
            fb_draw_text(fb, lx + 10, ly + 9, 2, 255, 255, 255, 255, sh->title[0] ? sh->title : "SHOP");
            if (bag_b[0]) {
                int bw = fb_text_width(bag_b, 1) + 12;
                int bx = lx + lw - bw - 8;
                fb_fill_rect(fb, bx, ly + 7, bw, 18, 22, 38, 62, 228);
                fb_draw_rect(fb, bx, ly + 7, bw, 18, 118, 156, 190, 215);
                fb_draw_text(fb, bx + 6, ly + 12, 1, 218, 236, 252, 255, bag_b);
            }

            int cy = ly + hdr_h + 8;
            int footer_y = ly + lh - hint_h - 24;
            if (sh->view_mode == 1) {
                for (int i = 0; i < sh->root_count && i < PSZ_SHOP_MAX_ROOT; i++) {
                    int sel = (i == sh->root_cursor);
                    int py = cy + i * 34;
                    if (sel) {
                        fb_fill_rect(fb, lx + pad, py, lw - pad * 2, 28, 244, 178, 44, 248);
                        fb_draw_rect(fb, lx + pad, py, lw - pad * 2, 28, 208, 128, 16, 255);
                    } else {
                        fb_fill_rect(fb, lx + pad, py, lw - pad * 2, 28, 255, 255, 255, 222);
                        fb_draw_rect(fb, lx + pad, py, lw - pad * 2, 28, 138, 168, 200, 225);
                    }
                    fb_draw_text(fb, lx + pad + 10, py + 10, 1, 26, 26, 42, 255, sh->root_labels[i]);
                    if (sel) fb_draw_text(fb, lx + lw - pad - 14, py + 10, 1, 61, 36, 0, 255, ">");
                }
            } else {
                if (sh->tab_count > 1) {
                    int tw = (lw - pad * 2 - (sh->tab_count - 1) * 4) / sh->tab_count;
                    for (int t = 0; t < sh->tab_count && t < PSZ_SHOP_MAX_TABS; t++) {
                        int tx = lx + pad + t * (tw + 4);
                        int act = (t == sh->active_tab);
                        fb_fill_rect(fb, tx, cy, tw, 20, act ? 244 : 255, act ? 180 : 255, act ? 44 : 255, act ? 246 : 196);
                        fb_draw_rect(fb, tx, cy, tw, 20, act ? 208 : 138, act ? 128 : 168, act ? 16 : 200, 235);
                        int tlw = fb_text_width(sh->tab_labels[t], 1);
                        fb_draw_text(fb, tx + (tw - tlw) / 2, cy + 6, 1, 26, 26, 42, 255, sh->tab_labels[t]);
                    }
                    cy += 26;
                }
                int row_h = 24, gap = 4;
                int vis = (footer_y - cy - 6) / (row_h + gap);
                if (vis < 3) vis = 3;
                int rel_sel = sh->sel - sh->row_base;
                int win_start = 0;
                if (sh->row_count > vis) {
                    win_start = rel_sel - vis / 2;
                    if (win_start < 0) win_start = 0;
                    if (win_start + vis > sh->row_count) win_start = sh->row_count - vis;
                }
                for (int r = 0; r < vis && (win_start + r) < sh->row_count; r++) {
                    const PszShopItemRow *it = &sh->items[win_start + r];
                    int abs_i = sh->row_base + win_start + r;
                    int sel = (abs_i == sh->sel);
                    int py = cy + r * (row_h + gap);
                    if (sel) {
                        fb_fill_rect(fb, lx + pad, py, lw - pad * 2, row_h, 244, 178, 44, 248);
                        fb_draw_rect(fb, lx + pad, py, lw - pad * 2, row_h, 208, 128, 16, 255);
                    } else {
                        fb_fill_rect(fb, lx + pad, py, lw - pad * 2, row_h, 255, 255, 255, it->affordable ? 222 : 148);
                        fb_draw_rect(fb, lx + pad, py, lw - pad * 2, row_h, 138, 168, 200, 225);
                    }
                    char left[40], right[20] = "";
                    if (it->equipped) snprintf(left, sizeof(left), "[E] %s", it->name);
                    else              snprintf(left, sizeof(left), "%s", it->name);
                    if (it->price > 0)      snprintf(right, sizeof(right), is_pd ? "%d PD" : "%d M", it->price);
                    else if (it->qty > 0)   snprintf(right, sizeof(right), "x%d", it->qty);
                    int rw = right[0] ? fb_text_width(right, 1) : 0;
                    int max_ch = (lw - pad * 2 - rw - 20) / 6;
                    if (max_ch < 4) max_ch = 4;
                    if ((int)strlen(left) > max_ch) left[max_ch] = '\0';
                    uint8_t ta = it->affordable ? 255 : 145;
                    fb_draw_text(fb, lx + pad + 8, py + 8, 1, 26, 26, 42, ta, left);
                    if (right[0]) {
                        if (sel)        fb_draw_text(fb, lx + lw - pad - rw - 8, py + 8, 1, 61, 36, 0, ta, right);
                        else if (is_pd) fb_draw_text(fb, lx + lw - pad - rw - 8, py + 8, 1, 119, 51, 187, ta, right);
                        else            fb_draw_text(fb, lx + lw - pad - rw - 8, py + 8, 1, 136, 102, 0, ta, right);
                    }
                }
            }

            /* Wallet + Hint footer */
            fb_fill_rect(fb, lx + pad, footer_y - 2, lw - pad * 2, 1, 108, 146, 180, 220);
            fb_draw_text(fb, lx + pad + 2, footer_y + 5, 1, 42, 52, 72, 255, is_pd ? "Photon Drops:" : "Your Meseta:");
            int wvw = fb_text_width(wal_v, 1);
            fb_draw_text(fb, lx + lw - pad - wvw - 2, footer_y + 5, 1, is_pd ? 119 : 122, is_pd ? 51 : 88, is_pd ? 187 : 0, 255, wal_v);
            int hy = ly + lh - hint_h;
            fb_fill_rect(fb, lx + 1, hy, lw - 2, hint_h - 1, 255, 255, 255, 198);
            const char *vh = (sh->view_mode == 2 && sh->tab_count > 1)
                ? (g_swap_xo ? "O:OK  X:BACK  L/R:TAB" : "X:OK  O:BACK  L/R:TAB")
                : (g_swap_xo ? "O: SELECT   X: BACK" : "X: SELECT   O: BACK");
            fb_draw_text(fb, lx + (lw - fb_text_width(vh, 1)) / 2, hy + 10, 1, 26, 36, 56, 255, vh);

            /* Middle DETAIL panel (view_mode == 2) */
            if (sh->view_mode == 2 && sh->item_count > 0 && sh->sel_name[0]) {
                int dx = lx + lw + 12, dw = 256, dh = 372;
                fb_fill_rect(fb, dx, ly, dw, dh, 168, 204, 232, 214);
                for (int sy = ly + 2; sy < ly + dh; sy += 4) fb_fill_rect(fb, dx, sy, dw, 2, 120, 160, 200, 26);
                fb_draw_rect(fb, dx, ly, dw, dh, 122, 160, 192, 235);
                fb_fill_rect(fb, dx, ly, dw, hdr_h, 42, 52, 72, 255);
                fb_fill_rect(fb, dx + (dw * 74) / 100, ly, dw - (dw * 74) / 100, hdr_h, 30, 40, 56, 255);
                fb_draw_text(fb, dx + 10, ly + 9, 2, 255, 255, 255, 255, "DETAIL");

                int cx = dx + 8, cy0 = ly + hdr_h + 8, cw = dw - 16, ch = dh - hdr_h - 48;
                fb_fill_rect(fb, cx, cy0, cw, ch, 255, 255, 255, 236);
                fb_draw_rect(fb, cx, cy0, cw, ch, 150, 178, 204, 235);
                int iy = cy0 + 8;
                fb_draw_text(fb, cx + 8, iy, 1, 26, 26, 42, 255, sh->sel_name); iy += 12;
                fb_draw_text(fb, cx + 8, iy, 1, 70, 90, 112, 255, sh->sel_subtitle); iy += 12;
                fb_fill_rect(fb, cx + 8, iy, cw - 16, 1, 140, 168, 196, 200); iy += 6;
                for (int s = 0; s < sh->stat_count && s < PSZ_SHOP_MAX_STATS; s++) {
                    const PszShopStatRow *sr = &sh->stats[s];
                    fb_draw_text(fb, cx + 8, iy, 1, 68, 88, 108, 255, sr->label);
                    int vw = fb_text_width(sr->value, 1);
                    if (sr->delta > 0)      fb_draw_text(fb, cx + cw - 8 - vw, iy, 1, 22, 122, 56, 255, sr->value);
                    else if (sr->delta < 0) fb_draw_text(fb, cx + cw - 8 - vw, iy, 1, 196, 36, 36, 255, sr->value);
                    else                    fb_draw_text(fb, cx + cw - 8 - vw, iy, 1, 26, 26, 42, 255, sr->value);
                    iy += 12;
                }
                fb_fill_rect(fb, cx + 8, iy + 2, cw - 16, 1, 140, 168, 196, 200); iy += 8;
                /* Word-wrap description inside DetailCard */
                {
                    const char *p = sh->sel_desc[0] ? sh->sel_desc : "No description.";
                    int max_ch = (cw - 16) / 6;
                    for (int ln = 0; ln < 5 && *p; ln++) {
                        while (*p == ' ') p++;
                        int len = 0, lsp = -1;
                        while (p[len] && p[len] != '\n' && len < max_ch) { if (p[len] == ' ') lsp = len; len++; }
                        if (p[len] && p[len] != '\n' && lsp > 0) len = lsp;
                        char lbuf[64];
                        int cp = (len < 63) ? len : 63;
                        memcpy(lbuf, p, (size_t)cp); lbuf[cp] = '\0';
                        fb_draw_text(fb, cx + 8, iy + ln * 11, 1, 38, 52, 68, 255, lbuf);
                        p += len; if (*p == '\n') p++;
                    }
                }
                char btxt[40];
                if (sh->sel_price > 0) snprintf(btxt, sizeof(btxt), "%s - %d %s",
                                                sh->action_label[0] ? sh->action_label : "Buy",
                                                sh->sel_price, is_pd ? "PD" : "M");
                else snprintf(btxt, sizeof(btxt), "%s", sh->action_label[0] ? sh->action_label : "Select");
                int by = ly + dh - 32;
                fb_fill_rect(fb, dx + 8, by, dw - 16, 24, sh->sel_can_act ? 244 : 185, sh->sel_can_act ? 178 : 195, sh->sel_can_act ? 44 : 205, 244);
                fb_draw_rect(fb, dx + 8, by, dw - 16, 24, 208, 128, 16, 255);
                fb_draw_text(fb, dx + (dw - fb_text_width(btxt, 1)) / 2, by + 8, 1, 26, 26, 42, 255, btxt);
            }

            /* Clerk SpeechBubble in Root Menu */
            if (sh->view_mode == 1 && !sh->dialog_active && sh->dialog_text[0]) {
                int bx = 590, bw = 348, bh = 78, by = VITA_H - bh - 22;
                fb_fill_rect(fb, bx, by, bw, bh, 248, 252, 255, 240);
                fb_draw_rect(fb, bx, by, bw, bh, 42, 52, 72, 255);
                fb_draw_text(fb, bx + 10, by + 8, 1, 42, 52, 72, 255, sh->title);
                const char *p = sh->dialog_text;
                int max_ch = (bw - 20) / 6;
                for (int ln = 0; ln < 4 && *p; ln++) {
                    while (*p == ' ') p++;
                    int len = 0, lsp = -1;
                    while (p[len] && p[len] != '\n' && len < max_ch) { if (p[len] == ' ') lsp = len; len++; }
                    if (p[len] && p[len] != '\n' && lsp > 0) len = lsp;
                    char lbuf[80]; int cp = (len < 79) ? len : 79;
                    memcpy(lbuf, p, (size_t)cp); lbuf[cp] = '\0';
                    fb_draw_text(fb, bx + 10, by + 22 + ln * 11, 1, 26, 26, 42, 255, lbuf);
                    p += len; if (*p == '\n') p++;
                }
            }

            /* Confirm / Info Modal */
            if (sh->dialog_active > 0) {
                int mw = 320, mh = 150, mx = lx + (570 - mw) / 2, my = ly + (lh - mh) / 2;
                fb_fill_rect(fb, lx, ly, 570, 496, 14, 24, 42, 100);
                fb_fill_rect(fb, mx, my, mw, mh, 178, 212, 238, 246);
                fb_draw_rect(fb, mx, my, mw, mh, 42, 52, 72, 255);
                fb_fill_rect(fb, mx, my, mw, 26, 42, 52, 72, 255);
                fb_draw_text(fb, mx + 10, my + 9, 1, 255, 255, 255, 255, sh->title[0] ? sh->title : "CONFIRM");
                fb_fill_rect(fb, mx + 10, my + 34, mw - 20, mh - 78, 255, 255, 255, 236);
                const char *p = sh->dialog_text[0] ? sh->dialog_text : "Confirm?";
                int max_ch = (mw - 36) / 6;
                for (int ln = 0; ln < 4 && *p; ln++) {
                    while (*p == ' ') p++;
                    int len = 0, lsp = -1;
                    while (p[len] && p[len] != '\n' && len < max_ch) { if (p[len] == ' ') lsp = len; len++; }
                    if (p[len] && p[len] != '\n' && lsp > 0) len = lsp;
                    char lbuf[80]; int cp = (len < 79) ? len : 79;
                    memcpy(lbuf, p, (size_t)cp); lbuf[cp] = '\0';
                    fb_draw_text(fb, mx + 18, my + 44 + ln * 11, 1, 26, 26, 42, 255, lbuf);
                    p += len; if (*p == '\n') p++;
                }
                int by = my + mh - 34;
                if (sh->dialog_active == 2) {
                    int bw = (mw - 30) / 2;
                    for (int k = 0; k < 2; k++) {
                        int bx = mx + 10 + k * (bw + 10);
                        int sel = (sh->dialog_cursor == k);
                        fb_fill_rect(fb, bx, by, bw, 24, sel ? 244 : 255, sel ? 178 : 255, sel ? 44 : 255, 244);
                        fb_draw_rect(fb, bx, by, bw, 24, sel ? 208 : 138, sel ? 128 : 168, sel ? 16 : 200, 255);
                        const char *lbl = (k == 0) ? "Yes" : "No";
                        fb_draw_text(fb, bx + (bw - fb_text_width(lbl, 1)) / 2, by + 8, 1, 26, 26, 42, 255, lbl);
                    }
                } else {
                    fb_fill_rect(fb, mx + 10, by, mw - 20, 24, 244, 178, 44, 246);
                    fb_draw_rect(fb, mx + 10, by, mw - 20, 24, 208, 128, 16, 255);
                    fb_draw_text(fb, mx + (mw - fb_text_width("OK", 1)) / 2, by + 8, 1, 26, 26, 42, 255, "OK");
                }
            }
            return;
        }

        /* Fallback (view_mode == 0: Guild Counter, Password Machine, Title Collector):
         * Translucent left glass panel + crisp DS menu with unobstructed Shopkeeper on right! */
        const char *ftitle = psz_facility_title(fe->page_id);
        fb_fill_rect(fb, 16, 14, 560, 36, 42, 52, 72, 255);
        fb_fill_rect(fb, 464, 14, 112, 36, 30, 40, 56, 255);
        fb_fill_rect(fb, 16, 14, 560, 2, 94, 128, 166, 210);
        fb_fill_rect(fb, 16, 48, 560, 2, 20, 28, 42, 255);
        fb_draw_text(fb, 28, 25, 2, 255, 255, 255, 255, ftitle);

        int prx = 568;
        if (fe->play_meseta >= 0) {
            char mbuf[32];
            snprintf(mbuf, sizeof(mbuf), "%d M", fe->play_meseta);
            int mw = fb_text_width(mbuf, 1) + 14;
            prx -= mw;
            fb_fill_rect(fb, prx, 21, mw, 22, 240, 246, 252, 242);
            fb_draw_rect(fb, prx, 21, mw, 22, 138, 168, 200, 225);
            fb_draw_text(fb, prx + 7, 29, 1, 26, 26, 42, 255, mbuf);
            prx -= 6;
        }
        if (fe->sub_cursor > 0) {
            char bbuf[24];
            snprintf(bbuf, sizeof(bbuf), "BAG %d/%d", fe->item_count, fe->sub_cursor);
            int bw = fb_text_width(bbuf, 1) + 12;
            prx -= bw;
            fb_fill_rect(fb, prx, 21, bw, 22, 26, 46, 74, 230);
            fb_draw_rect(fb, prx, 21, bw, 22, 122, 160, 192, 210);
            fb_draw_text(fb, prx + 6, 29, 1, 214, 234, 252, 250, bbuf);
        }

        fb_fill_rect(fb, 16, 50, 560, 440, 168, 204, 232, 214);
        fb_fill_rect(fb, 16, 50, 560, 2, 42, 52, 72, 255);
        fb_fill_rect(fb, 16, 488, 560, 2, 122, 160, 192, 255);
        fb_draw_rect(fb, 16, 50, 560, 440, 138, 168, 200, 220);
        {
            int mx, my, mw, mh;
            psz_shop_menu_rect_in(0, 0, VITA_W, VITA_H, &mx, &my, &mw, &mh);
            gxm_blit_256(&g_gxm.shop_m_tex[slot], 1, 0, 0, DS_W, DS_H, mx, my, mw, mh);
        }

        fb_fill_rect(fb, 16, 496, 560, 34, 240, 247, 253, 224);
        fb_draw_rect(fb, 16, 496, 560, 34, 138, 168, 200, 235);
        const char *vhint = g_swap_xo
            ? "O: SELECT   X: BACK   L/R: TABS   TOUCH MENU"
            : "X: SELECT   O: BACK   L/R: TABS   TOUCH MENU";
        int htw = fb_text_width(vhint, 1);
        fb_draw_text(fb, 16 + (560 - htw) / 2, 510, 1, 26, 36, 56, 255, vhint);

        if (fe->page_id == 0) {
            const uint32_t *sf = g_gxm.shop_f_px[slot];
            int minx = DS_W, maxx = -1, miny = 167, maxy = -1, cnt = 0;
            for (int y = 4; y <= 166; y++) {
                const uint32_t *srow = sf + y * DS_W;
                for (int x = 4; x <= 251; x++) {
                    if ((srow[x] >> 24) == 0u) continue;
                    if (x < minx) minx = x; if (x > maxx) maxx = x;
                    if (y < miny) miny = y; if (y > maxy) maxy = y;
                    cnt++;
                }
            }
            if (cnt >= 120 && (maxx - minx) >= 24 && (maxy - miny) >= 20) {
                fb_fill_rect(fb, 590, 18, 354, 238, 242, 247, 252, 230);
                fb_draw_rect(fb, 590, 18, 354, 238, 138, 168, 200, 225);
                fb_fill_rect(fb, 590, 18, 354, 3, 42, 52, 72, 255);
                int sx0 = (minx > 2) ? (minx - 2) : 0, sy0 = (miny > 2) ? (miny - 2) : 0;
                int sx1 = (maxx + 2 < DS_W) ? (maxx + 2) : (DS_W - 1), sy1 = (maxy + 2 <= 166) ? (maxy + 2) : 166;
                int sw = sx1 - sx0 + 1, sh = sy1 - sy0 + 1;
                int iw = 338, ih = 220, aw = iw, ah = (aw * sh) / sw;
                if (ah > ih) { ah = ih; aw = (ah * sw) / sh; }
                gxm_blit_256(&g_gxm.shop_f_tex[slot], 1, sx0, sy0, sw, sh,
                             598 + (iw - aw) / 2, 28 + (ih - ah) / 2, aw, ah);
            }
        }
        return;
    }

    if (fe->gs == 12) {
        fb_fill_rect(fb, VITA_W - 186, 12, 172, 28, 18, 30, 52, 200);
        fb_draw_rect(fb, VITA_W - 186, 12, 172, 28, 124, 178, 224, 230);
        fb_draw_text(fb, VITA_W - 174, 22, 1, 236, 246, 255, 255, "TRI: SKIP   SQ: LOG");
        return;
    }

    if (fe->gs == 1) {
        if (fe->hud_id == 14 || fe->hud_id == 2) {
            int dw = 460, dh = 345;
            int dx = (VITA_W - dw) / 2, dy = VITA_H - dh - 18;
            fb_fill_rect(fb, dx - 2, dy - 2, dw + 4, dh + 4, 104, 200, 255, 200);
            gxm_blit_256(&g_gxm.e1_tex[slot], 0, 0, 0, DS_W, DS_H, dx, dy, dw, dh);
            return;
        }
        if (fe->hud_id == 15 || fe->hud_id == 16) {
            /* Native Single-Screen Message Pack / Quest Notice Dialog (HUD[15/16], #83) */
            const char *hdr = (fe->hud_id == 16) ? "QUEST NOTICE" : "MESSAGE PACK";
            const char *src = fe->msg_text[0] ? fe->msg_text : "READING DATA...";
            draw_psz_win(fb, 170, VITA_H - 252, 620, 204, hdr);
            fb_fill_rect(fb, 186, VITA_H - 202, 588, 120, 240, 246, 254, 244);
            fb_draw_rect(fb, 186, VITA_H - 202, 588, 120, 120, 158, 200, 235);
            const char *p = src;
            int ly = VITA_H - 190;
            while (*p && ly <= VITA_H - 100) {
                char line[64];
                int len = 0, last_sp = -1;
                while (p[len] && p[len] != '\n' && len < 46) {
                    if (p[len] == ' ') last_sp = len;
                    len++;
                }
                int take = len;
                if (p[len] && p[len] != '\n' && last_sp > 0) take = last_sp;
                memcpy(line, p, (size_t)take);
                line[take] = '\0';
                fb_draw_text(fb, 198, ly, 2, 20, 34, 58, 255, line);
                ly += 18;
                p += take;
                if (*p == '\n' || *p == ' ') p++;
            }
            draw_hint_bar(fb, "X / O: CLOSE");
            return;
        }
        if (fe->hud_id == 1) {
            /* PSO L-Shaped Start Menu (psz-godot StartMenu.tsx) */
            fb_fill_rect(fb, 0, 0, 224, 256, 40, 60, 100, 210);
            fb_fill_rect(fb, 0, 256, VITA_W, VITA_H - 256, 40, 60, 100, 210);
            fb_fill_rect(fb, 224, 0, 2, 256, 100, 150, 210, 185);
            fb_fill_rect(fb, 224, 256, VITA_W - 224, 2, 100, 150, 210, 185);
            draw_pso_status_card(fb, fe);

            int is_main = (fe->sm_state == 2);
            int cur = is_main ? fe->sm_cursor : fe->sm_sub_cursor;
            int cnt = fe->sm_count;
            if (cnt < 0) cnt = 0; else if (cnt > 9) cnt = 9;
            int ly = 104;
            if (fe->sm_state == 5 || fe->sm_state == 9 || fe->sm_state == 10) {
                fb_fill_rect(fb, 10, ly, 204, 28, 50, 75, 120, 236);
                fb_draw_rect(fb, 10, ly, 204, 28, 100, 150, 210, 255);
                fb_draw_text(fb, 20, ly + 7, 2, 232, 238, 248, 255, fe->sm_state == 5 ? "QUEST" : "SYSTEM");
                ly += 34;
            }
            if (cnt > 0) {
                int list_h = cnt * 32 + 8;
                fb_fill_rect(fb, 10, ly, 204, list_h, 200, 215, 235, 238);
                fb_draw_rect(fb, 10, ly, 204, list_h, 120, 160, 210, 255);
                for (int i = 0; i < cnt; i++) {
                    int ry = ly + 4 + i * 32;
                    int sel = (i == cur);
                    int en = (fe->sm_enabled[i] != 0);
                    if (sel) fb_fill_rect(fb, 12, ry, 200, 30, 224, 136, 32, 255);
                    uint8_t tr = sel ? 255 : (en ? 26 : 112);
                    uint8_t tg = sel ? 255 : (en ? 37 : 124);
                    uint8_t tb = sel ? 255 : (en ? 64 : 144);
                    fb_draw_text(fb, 22, ry + 8, 2, tr, tg, tb, 255, sm_item_name(fe->sm_ids[i]));
                }
            }
            draw_pso_info_panel(fb, fe, 0);
            fb_draw_text(fb, 236, VITA_H - 18, 1, 200, 222, 248, 220,
                         g_swap_xo
                             ? "O: SELECT   X/START: CLOSE   L/R: INFO   TRI: SETTINGS"
                             : "X: SELECT   O/START: CLOSE   L/R: INFO   TRI: SETTINGS");
            return;
        }
        if (fe->hud_id == 7) {
            /* Death / Incapacitated Revive Dialog (HUD[7]) */
            draw_pso_status_card(fb, fe);
            int mw = 440, mh = 192;
            int mx = (VITA_W - mw) / 2, my = (VITA_H - mh) / 2 - 10;
            draw_psz_win(fb, mx, my, mw, mh, "INCAPACITATED");
            fb_fill_rect(fb, mx + 14, my + 48, mw - 28, 76, 246, 251, 255, 242);
            fb_draw_rect(fb, mx + 14, my + 48, mw - 28, 76, 184, 92, 96, 240);
            {
                const char *l1 = "YOUR HP HAS REACHED 0.";
                const char *l2 = "RETURN TO THE CITY MEDICAL CENTER TO RECOVER.";
                fb_draw_text(fb, mx + (mw - fb_text_width(l1, 2)) / 2, my + 60, 2, 168, 28, 36, 255, l1);
                fb_draw_text(fb, mx + (mw - fb_text_width(l2, 1)) / 2, my + 94, 1, 34, 56, 86, 255, l2);
            }
            draw_psz_pill(fb, mx + 92, my + 136, mw - 184, 38, 1, "RETURN TO CITY", "", "");
            draw_hint_bar(fb, "X: RETURN TO CITY");
            return;
        }
        if (g_sub_ui.active && (fe->hud_id == 3 || fe->hud_id == 4 || fe->hud_id == 5 ||
                                fe->hud_id == 6 || fe->hud_id == 11 || fe->hud_id == 12)) {
            render_vita_native_submenu(fb, fe, &g_sub_ui);
            return;
        }
        if (fe->hud_id >= 2 && fe->hud_id != 19) {
            /* Remaining Start Menu Submenus (Quest Info / Quest / Party / Event): Clean L-Frame + extracted DS cards */
            fb_fill_rect(fb, 0, 0, 224, 256, 40, 60, 100, 210);
            fb_fill_rect(fb, 0, 256, VITA_W, VITA_H - 256, 40, 60, 100, 210);
            fb_fill_rect(fb, 224, 0, 2, 256, 100, 150, 210, 185);
            fb_fill_rect(fb, 224, 256, VITA_W - 224, 2, 100, 150, 210, 185);
            draw_pso_status_card(fb, fe);
            fb_fill_rect(fb, 10, 104, 204, 30, 50, 75, 120, 236);
            fb_draw_rect(fb, 10, 104, 204, 30, 100, 150, 210, 255);
            fb_draw_text(fb, 20, 112, 2, 232, 238, 248, 255, hud_sub_label(fe->hud_id));

            int blits[3][8];
            int nb = get_start_submenu_blits(fe->hud_id, blits);
            for (int i = 0; i < nb; i++) {
                gxm_blit_256(&g_gxm.e1_tex[slot], 1,
                             blits[i][0], blits[i][1], blits[i][2], blits[i][3],
                             blits[i][4], blits[i][5], blits[i][6], blits[i][7]);
            }
            fb_draw_text(fb, 236, VITA_H - 18, 1, 200, 222, 248, 220,
                         g_swap_xo
                             ? "D-PAD: NAVIGATE   O: SELECT   X: BACK   START: CLOSE"
                             : "D-PAD: NAVIGATE   X: SELECT   O: BACK   START: CLOSE");
            return;
        }
        /* Live Field Gameplay (HUD[0]): Official DS Engine B HUD[0] widgets on the corners! */
        gxm_blit_256(&g_gxm.e1_tex[slot], 1, 0, 2, 128, 58, 12, 10, 256, 116);
        if (!g_fmap.visible) {
            gxm_blit_256(&g_gxm.e1_tex[slot], 1, 128, 96, 98, 96, VITA_W - 144 - 12, 10, 144, 141);
        }
        gxm_blit_256(&g_gxm.e1_tex[slot], 1, 128, 2, 128, 58, VITA_W - 256 - 12, VITA_H - 116 - 12, 256, 116);
        /* Positional Action Palette button badges (PS Vita: SQ / X / O) */
        {
            int p2 = (fe->pal_page == 1);
            static const char *const k_vpal[3] = { "SQ", "X", "O" };
            static const int k_vx[3] = { 724, 788, 852 };
            static const int k_vy[3] = { 486, 514, 486 };
            for (int bi = 0; bi < 3; bi++) {
                int bx = k_vx[bi] - 10, by = k_vy[bi] - 9;
                fb_fill_rect(fb, bx, by, 20, 18, p2 ? 68 : 18, p2 ? 38 : 32, p2 ? 12 : 58, 232);
                fb_draw_rect(fb, bx, by, 20, 18, p2 ? 248 : 124, p2 ? 184 : 208, p2 ? 48 : 255, 245);
                int tw = fb_text_width(k_vpal[bi], 1);
                fb_draw_text(fb, k_vx[bi] - tw / 2, k_vy[bi] - 3, 1, 255, 255, 255, 255, k_vpal[bi]);
            }
        }
        /* Native Party Member HP Bars (Kai, Sarisa, Ogi, Reve, Co-op allies) below Player Status HUD */
        if (fe->party_count > 0) {
            static const uint8_t k_vacc[3][3] = {
                { 255, 120, 184 }, { 255, 214, 88 }, { 96, 242, 148 }
            };
            int pcnt = fe->party_count > 3 ? 3 : fe->party_count;
            int px0 = 12, py0 = 134, cw = 210, rh = 28, rgap = 4;
            for (int pi = 0; pi < pcnt; pi++) {
                const PszPartyMember *pm = &fe->party[pi];
                int ry = py0 + pi * (rh + rgap);
                int hp = pm->hp < 0 ? 0 : pm->hp;
                int mhp = pm->max_hp > 0 ? pm->max_hp : 1;
                if (hp > mhp) hp = mhp;
                int pct = (hp * 100) / mhp;
                int is_ko = (hp == 0 && pm->max_hp > 0);
                int is_away = (pm->flags != 0 && !is_ko);
                const char *nm = pm->name[0] ? pm->name : "ALLY";

                fb_fill_rect(fb, px0, ry, cw, rh, 12, 26, 52, is_away ? 172 : 215);
                fb_draw_rect(fb, px0, ry, cw, rh, is_ko ? 220 : 104, is_ko ? 72 : 178, is_ko ? 82 : 232, 205);
                fb_fill_rect(fb, px0 + 1, ry + 1, 4, rh - 2, k_vacc[pi][0], k_vacc[pi][1], k_vacc[pi][2], is_away ? 140 : 240);
                fb_draw_text(fb, px0 + 9, ry + 4, 1,
                             is_ko ? 255 : (is_away ? 176 : 238),
                             is_ko ? 148 : (is_away ? 202 : 248),
                             is_ko ? 148 : (is_away ? 228 : 255), 255, nm);
                char pval[24];
                if (is_ko) snprintf(pval, sizeof(pval), "KO");
                else if (is_away) snprintf(pval, sizeof(pval), "AWAY");
                else snprintf(pval, sizeof(pval), "%d/%d", hp, pm->max_hp);
                int pvw = fb_text_width(pval, 1);
                fb_draw_text(fb, px0 + cw - pvw - 7, ry + 4, 1,
                             is_ko ? 255 : (pct <= 25 ? 255 : 204),
                             is_ko ? 110 : (pct <= 25 ? 128 : 232),
                             is_ko ? 110 : (pct <= 25 ? 118 : 255), 245, pval);
                int bx = px0 + 9, bw = cw - 16, bh = 6, by = ry + rh - 10;
                fb_fill_rect(fb, bx, by, bw, bh, 8, 16, 30, 235);
                int fw = (bw * pct) / 100;
                if (fw > 0) {
                    uint8_t hr = (pct <= 25) ? 245 : (pct <= 50 ? 248 : 68);
                    uint8_t hg = (pct <= 25) ? 74  : (pct <= 50 ? 196 : 232);
                    uint8_t hb = (pct <= 25) ? 82  : (pct <= 50 ? 64  : 132);
                    fb_fill_rect(fb, bx, by, fw, bh, hr, hg, hb, is_away ? 150 : 245);
                }
                fb_draw_rect(fb, bx, by, bw, bh, 84, 146, 198, 185);
            }
        }
        /* Native Target / Enemy / Dropped Item / Object / NPC Info HUD (never sliced from VRAM!) */
        if (fe->target_mode > 0 && fe->target_name[0]) {
            int mode = fe->target_mode;
            int has_desc = (fe->target_desc[0] != '\0');
            int cw = 308, hdr_h = 18, ch = hdr_h + (has_desc ? 50 : 28);
            int tx0 = 12, ty0 = VITA_H - ch - 12;
            uint8_t ar = 96, ag = 204, ab = 255;
            const char *tag = "TARGET";
            const char *pill = NULL;
            uint8_t pr = 110, pg = 200, pb = 255;
            char epill[20]; epill[0] = '\0';
            if (mode == 1) {
                ar = 248; ag = 92; ab = 92; tag = "ENEMY";
                if (fe->target_attr == 0)      { pill = "NATIVE";  pr = 96;  pg = 232; pb = 132; }
                else if (fe->target_attr == 1) { pill = "BEAST";   pr = 255; pg = 188; pb = 72; }
                else if (fe->target_attr == 2) { pill = "MACHINE"; pr = 96;  pg = 216; pb = 255; }
                else if (fe->target_attr == 3) { pill = "DARK";    pr = 196; pg = 120; pb = 255; }
            } else if (mode == 3) {
                if (fe->target_attr == 4) { ar = 255; ag = 212; ab = 72; tag = "MESETA"; }
                else {
                    if (fe->target_attr == 0)      { tag = "WEAPON"; ar = 255; ag = 144; ab = 76; }
                    else if (fe->target_attr == 1) { tag = "ARMOR";  ar = 104; ag = 184; ab = 255; }
                    else if (fe->target_attr == 2) { tag = "UNIT";   ar = 188; ag = 136; ab = 255; }
                    else                           { tag = "ITEM";   ar = 84;  ag = 232; ab = 168; }
                    if (fe->target_extra > 1) {
                        snprintf(epill, sizeof(epill), "x%d", fe->target_extra);
                        pill = epill; pr = ar; pg = ag; pb = ab;
                    }
                }
            } else if (mode == 2) { ar = 92; ag = 214; ab = 255; tag = "OBJECT"; }
            else if (mode == 4)   { ar = 112; ag = 242; ab = 182; tag = "INTERACT"; }

            fb_fill_rect(fb, tx0, ty0, cw, ch, 10, 22, 46, 224);
            fb_fill_rect(fb, tx0 + 1, ty0 + 1, cw - 2, hdr_h, 18, 40, 78, 232);
            fb_draw_rect(fb, tx0, ty0, cw, ch, ar, ag, ab, 225);
            fb_fill_rect(fb, tx0 + 1, ty0 + 1, 4, ch - 2, ar, ag, ab, 250);
            fb_draw_text(fb, tx0 + 10, ty0 + 5, 1, ar, ag, ab, 255, tag);
            if (pill && pill[0]) {
                int ppw = fb_text_width(pill, 1) + 10;
                int ppx = tx0 + cw - ppw - 6;
                fb_fill_rect(fb, ppx, ty0 + 3, ppw, 12, 14, 28, 54, 230);
                fb_draw_rect(fb, ppx, ty0 + 3, ppw, 12, pr, pg, pb, 220);
                fb_draw_text(fb, ppx + 5, ty0 + 5, 1, pr, pg, pb, 255, pill);
            }
            fb_draw_text(fb, tx0 + 10, ty0 + hdr_h + 6, 1, 246, 250, 255, 255, fe->target_name);
            if (has_desc) {
                int max_c = 46;
                const char *src = fe->target_desc;
                int len = (int)strlen(src);
                char l1[64], l2[64];
                l1[0] = '\0'; l2[0] = '\0';
                if (len <= max_c) {
                    snprintf(l1, sizeof(l1), "%s", src);
                } else {
                    int brk = max_c;
                    while (brk > 8 && src[brk] != ' ') brk--;
                    if (brk <= 8) brk = max_c;
                    if (brk > 62) brk = 62;
                    memcpy(l1, src, (size_t)brk); l1[brk] = '\0';
                    const char *rest = src + brk;
                    while (*rest == ' ') rest++;
                    if ((int)strlen(rest) > max_c) {
                        int cut = max_c - 3;
                        memcpy(l2, rest, (size_t)cut);
                        l2[cut] = '.'; l2[cut + 1] = '.'; l2[cut + 2] = '.'; l2[cut + 3] = '\0';
                    } else {
                        snprintf(l2, sizeof(l2), "%s", rest);
                    }
                }
                fb_draw_text(fb, tx0 + 10, ty0 + hdr_h + 20, 1, 186, 224, 252, 245, l1);
                if (l2[0]) fb_draw_text(fb, tx0 + 10, ty0 + hdr_h + 32, 1, 186, 224, 252, 240, l2);
            }
        }
        const char *pname = (fe->active_slot >= 0 && fe->active_slot < 3 && fe->slots[fe->active_slot].name[0])
                          ? fe->slots[fe->active_slot].name : "HUNTER";
        char shelf[48];
        snprintf(shelf, sizeof(shelf), "%s", pname);
        int sw = fb_text_width(shelf, 1) + 14;
        fb_fill_rect(fb, 174, 9, sw, 16, 24, 42, 72, 226);
        fb_draw_rect(fb, 174, 9, sw, 16, 132, 188, 232, 200);
        fb_draw_text(fb, 181, 14, 1, 240, 248, 255, 255, shelf);

        /* Adapted SELECT Map Overlay: opens centered on screen (Zone Radar in city/boss, Grid+Radar in dungeons) */
        if (g_fmap.visible) {
            int hdr_h = 22, ftr_h = 18;
            if (!g_fmap.is_grid) {
                int rw = 216, rh = (rw * 96) / 98, inner = 10;
                int pw = rw + inner * 2, ph = hdr_h + rh + ftr_h + inner * 2;
                int px = (VITA_W - pw) / 2, py = (VITA_H - ph) / 2;
                fb_fill_rect(fb, px, py, pw, ph, 8, 22, 48, 192);
                fb_fill_rect(fb, px + 1, py + 1, pw - 2, hdr_h, 16, 44, 88, 218);
                fb_draw_rect(fb, px, py, pw, ph, 108, 208, 255, 225);
                fb_draw_text(fb, px + 8, py + 7, 1, 228, 246, 255, 250, "ZONE RADAR");
                fb_draw_text(fb, px + pw - 14, py + 7, 1, 255, 224, 112, 245, "N");
                gxm_blit_256(&g_gxm.e1_tex[slot], 1, 128, 96, 98, 96, px + inner, py + hdr_h + inner, rw, rh);
                const char *mhint = "SELECT: COMPACT";
                fb_draw_text(fb, px + pw - fb_text_width(mhint, 1) - 8, py + ph - ftr_h + 5, 1,
                             178, 224, 255, 235, mhint);
            } else {
                int cols = g_fmap.max_col - g_fmap.min_col + 1;
                int rows = g_fmap.max_row - g_fmap.min_row + 1;
                if (cols < 1) cols = 1;
                if (rows < 1) rows = 1;
                int pad_x = 12, rad_w = 154, rad_h = (rad_w * 96) / 98;
                int cell = 36, gap = 10;
                while (cell > 14) {
                    int gw = cols * cell + (cols - 1) * gap;
                    int gh = rows * cell + (rows - 1) * gap;
                    if (gw <= 380 && gh <= 290) break;
                    cell -= 2;
                    gap = (cell * 28) / 100; if (gap < 4) gap = 4;
                }
                int grid_w = cols * cell + (cols - 1) * gap;
                int grid_h = rows * cell + (rows - 1) * gap;
                int pane_gw = grid_w > 150 ? grid_w : 150;
                int ch = grid_h > rad_h ? grid_h : rad_h;
                int pw = pad_x + pane_gw + pad_x + rad_w + pad_x;
                int ph = hdr_h + pad_x + ch + pad_x + ftr_h;
                int px = (VITA_W - pw) / 2, py = (VITA_H - ph) / 2;
                int gx0 = px + pad_x + (pane_gw - grid_w) / 2;
                int gy0 = py + hdr_h + pad_x + (ch - grid_h) / 2;

                fb_fill_rect(fb, px, py, pw, ph, 8, 20, 44, 172);
                fb_fill_rect(fb, px + 1, py + 1, pw - 2, hdr_h, 16, 42, 84, 202);
                fb_draw_rect(fb, px, py, pw, ph, 108, 208, 255, 215);
                char mhdr[40];
                snprintf(mhdr, sizeof(mhdr), "AREA MAP (%d)", g_fmap.room_count);
                fb_draw_text(fb, px + 8, py + 7, 1, 228, 246, 255, 250, mhdr);
                int fy = py + ph - ftr_h + 5;
                fb_fill_rect(fb, px + 8, fy + 1, 5, 5, 72, 245, 168, 235);
                fb_draw_text(fb, px + 15, fy, 1, 178, 224, 255, 220, "OPEN");
                fb_fill_rect(fb, px + 46, fy + 1, 5, 5, 255, 76, 92, 240);
                fb_draw_text(fb, px + 53, fy, 1, 178, 224, 255, 220, "LOCK");
                fb_fill_rect(fb, px + 84, fy + 1, 5, 5, 255, 210, 76, 240);
                fb_draw_text(fb, px + 91, fy, 1, 178, 224, 255, 220, "KEY");
                const char *mhint = "SELECT: COMPACT";
                fb_draw_text(fb, px + pw - fb_text_width(mhint, 1) - 8, fy, 1, 178, 224, 255, 235, mhint);

                static const uint8_t kPCol[4][3] = {
                    { 255, 255, 255 }, { 255, 120, 184 }, { 255, 228, 94 }, { 92, 255, 141 }
                };
                int dw = (cell * 30) / 100; if (dw < 4) dw = 4;
                int bhalf = (gap + 2) / 2 + 1;
                for (int ri = 0; ri < g_fmap.room_count && ri < PSZ_MAP_MAX_ROOMS; ri++) {
                    const PszMapRoom *rm = &g_fmap.rooms[ri];
                    int rx = gx0 + (rm->col - g_fmap.min_col) * (cell + gap);
                    int ry = gy0 + (rm->row - g_fmap.min_row) * (cell + gap);
                    int is_cur = (rm->flags & PSZ_MAP_FLAG_CURRENT) != 0;
                    for (int d = 0; d < 4; d++) {
                        uint8_t ds = (rm->doors >> (d * 2)) & 3u;
                        if (ds == PSZ_MAP_DOOR_NONE) continue;
                        uint8_t cr = 72, cg = 245, cb = 168;
                        if (ds == PSZ_MAP_DOOR_LOCKED) { cr = 255; cg = 76;  cb = 92; }
                        else if (ds == PSZ_MAP_DOOR_KEY) { cr = 255; cg = 210; cb = 76; }
                        if (d == 0)      fb_fill_rect(fb, rx + (cell - dw) / 2, ry - bhalf, dw, bhalf + 1, cr, cg, cb, 235);
                        else if (d == 1) fb_fill_rect(fb, rx + cell - 1, ry + (cell - dw) / 2, bhalf + 1, dw, cr, cg, cb, 235);
                        else if (d == 2) fb_fill_rect(fb, rx + (cell - dw) / 2, ry + cell - 1, dw, bhalf + 1, cr, cg, cb, 235);
                        else             fb_fill_rect(fb, rx - bhalf, ry + (cell - dw) / 2, bhalf + 1, dw, cr, cg, cb, 235);
                    }
                    if (is_cur) {
                        fb_fill_rect(fb, rx, ry, cell, cell, 56, 178, 255, 205);
                        fb_draw_rect(fb, rx, ry, cell, cell, 240, 252, 255, 250);
                        if (cell >= 16) fb_draw_rect(fb, rx + 1, ry + 1, cell - 2, cell - 2, 160, 236, 255, 230);
                    } else {
                        fb_fill_rect(fb, rx, ry, cell, cell, 26, 94, 168, 152);
                        fb_draw_rect(fb, rx, ry, cell, cell, 114, 208, 255, 215);
                    }
                    int mk = (cell * 26) / 100; if (mk < 4) mk = 4;
                    if (rm->flags & PSZ_MAP_FLAG_WARP_NEXT) fb_fill_rect(fb, rx + cell - mk - 3, ry + 3, mk, mk, 255, 186, 66, 245);
                    if (rm->flags & PSZ_MAP_FLAG_WARP_BACK) fb_draw_rect(fb, rx + 3, ry + 3, mk, mk, 88, 255, 178, 240);
                    if (rm->flags & (PSZ_MAP_FLAG_ARROW_BOSS | PSZ_MAP_FLAG_ARROW_EXIT)) {
                        uint8_t cr = (rm->flags & PSZ_MAP_FLAG_ARROW_BOSS) ? 255 : 96;
                        uint8_t cg = (rm->flags & PSZ_MAP_FLAG_ARROW_BOSS) ? 118 : 242;
                        uint8_t cb = (rm->flags & PSZ_MAP_FLAG_ARROW_BOSS) ? 56  : 255;
                        int aw = mk + 2;
                        if (rm->arrow_dir == 0)      fb_fill_rect(fb, rx + (cell - aw) / 2, ry + 2, aw, 4, cr, cg, cb, 250);
                        else if (rm->arrow_dir == 1) fb_fill_rect(fb, rx + cell - 6, ry + (cell - aw) / 2, 4, aw, cr, cg, cb, 250);
                        else if (rm->arrow_dir == 2) fb_fill_rect(fb, rx + (cell - aw) / 2, ry + cell - 6, aw, 4, cr, cg, cb, 250);
                        else                         fb_fill_rect(fb, rx + 2, ry + (cell - aw) / 2, 4, aw, cr, cg, cb, 250);
                    }
                    if (rm->flags & PSZ_MAP_FLAG_STATE_HEAL) fb_fill_rect(fb, rx + 3, ry + cell - mk - 2, mk, mk, 96, 255, 148, 240);
                    int dot = (cell * 20) / 100; if (dot < 4) dot = 4;
                    if (is_cur) {
                        int cx = rx + cell / 2, cy = ry + cell / 2;
                        float rad = (float)(g_fmap.player_yaw & 0xffff) * (6.2831853f / 65536.0f);
                        float sx = sinf(rad), sy = -cosf(rad);
                        fb_fill_rect(fb, cx - dot / 2, cy - dot / 2, dot, dot, 255, 255, 255, 255);
                        fb_fill_rect(fb, cx + (int)(sx * (float)dot) - 2, cy + (int)(sy * (float)dot) - 2, 4, 4, 255, 234, 96, 255);
                        fb_fill_rect(fb, cx + (int)(sx * (float)(dot + 4)) - 1, cy + (int)(sy * (float)(dot + 4)) - 1, 3, 3, 255, 210, 64, 255);
                    }
                    int pslot = 0;
                    for (int p = 1; p < 4; p++) {
                        if (!(rm->party_mask & (1u << p))) continue;
                        fb_fill_rect(fb, rx + 4 + pslot * (dot + 2), ry + cell - dot - 3, dot, dot,
                                     kPCol[p][0], kPCol[p][1], kPCol[p][2], 250);
                        pslot++;
                    }
                }
                int rx0 = px + pad_x + pane_gw + pad_x;
                int ry0 = py + hdr_h + pad_x + (ch - rad_h) / 2;
                fb_fill_rect(fb, rx0 - pad_x / 2, py + hdr_h + 6, 1, ch + pad_x * 2 - 12, 92, 178, 232, 140);
                gxm_blit_256(&g_gxm.e1_tex[slot], 1, 128, 96, 98, 96, rx0, ry0, rad_w, rad_h);
                fb_draw_text(fb, rx0 + rad_w - 10, ry0 + 2, 1, 255, 224, 112, 245, "N");
            }
        }
    }
}

/* ---- Input + Frame Presentation ---- */
static uint32_t g_prev_btns = 0;

static void poll_vita_input(struct w2c_env *env) {
    SceCtrlData pad;
    memset(&pad, 0, sizeof(pad));
    /* Use Ext2 polling so VitaSDK separates physical L/R (SCE_CTRL_L1/R1) from L2/R2
     * (SCE_CTRL_L2/R2 share bit masks with SCE_CTRL_LTRIGGER/RTRIGGER in standard polling!). */
    int ext2_ok = (sceCtrlPeekBufferPositiveExt2(0, &pad, 1) >= 0);
    if (!ext2_ok) {
        sceCtrlPeekBufferPositive(0, &pad, 1);
    }

    uint32_t raw_b = pad.buttons;
    int btn_l1 = ext2_ok ? ((raw_b & SCE_CTRL_L1) != 0u) : ((raw_b & SCE_CTRL_LTRIGGER) != 0u);
    int btn_r1 = ext2_ok ? ((raw_b & SCE_CTRL_R1) != 0u) : ((raw_b & SCE_CTRL_RTRIGGER) != 0u);
    int btn_l2 = ext2_ok ? (((raw_b & SCE_CTRL_L2) != 0u) || (pad.lt > 64u)) : 0;

    /* Normalize b so SCE_CTRL_LTRIGGER/RTRIGGER ALWAYS represent physical L/R (Lock-on / R-Palette) */
    uint32_t b = raw_b & ~(SCE_CTRL_LTRIGGER | SCE_CTRL_RTRIGGER | SCE_CTRL_L1 | SCE_CTRL_R1);
    if (btn_l1) b |= SCE_CTRL_LTRIGGER;
    if (btn_r1) b |= SCE_CTRL_RTRIGGER;

    uint32_t newly = b & ~g_prev_btns;
    g_prev_btns = b;
    g_single_swapped = 0u; /* PS Vita is strictly Single-Screen mode! */

    /* System hotkeys: SELECT+START quits, SELECT+UP toggles FPS counter.
     * Track solo SELECT taps (released without combo) so SELECT cleanly toggles the Field Grid Map! */
    static int s_sel_held = 0;
    static int s_sel_combo = 0;
    static int s_sel_pulse_frames = 0;
    if ((b & SCE_CTRL_SELECT) && (newly & SCE_CTRL_START)) {
        s_sel_combo = 1;
        g_running = 0;
        return;
    }
    if (((b & SCE_CTRL_SELECT) && (newly & SCE_CTRL_UP)) ||
        ((b & SCE_CTRL_UP) && (newly & SCE_CTRL_SELECT))) {
        s_sel_combo = 1;
        g_show_fps = !g_show_fps;
        vita_cfg_save();
        snprintf(g_toast_msg, sizeof(g_toast_msg), "FPS COUNTER: %s", g_show_fps ? "SHOW" : "HIDE");
        g_toast_frames = 45;
        return;
    }
    if (g_dev_mode && g_fe.gs == 1 && !g_autotest_active &&
        (((b & SCE_CTRL_SELECT) && (newly & SCE_CTRL_TRIANGLE)) ||
         ((b & SCE_CTRL_TRIANGLE) && (newly & SCE_CTRL_SELECT)))) {
        s_sel_combo = 1;
        g_vita_in_game_opt = !g_vita_in_game_opt;
        g_vita_opt_tab = 1;
        g_vita_opt_cur = 0;
        return;
    }
    if (b & SCE_CTRL_SELECT) {
        if (!s_sel_held) { s_sel_held = 1; s_sel_combo = 0; }
    } else {
        if (s_sel_held && !s_sel_combo) {
            s_sel_pulse_frames = 2;
        }
        s_sel_held = 0;
        s_sel_combo = 0;
    }

    /* Native PS Vita Options menu (GS 10 or in-game Start Menu Settings): 4 rows */
    static int s_opt_stick_prev = 0;
    static int s_opt_exit_frames = 0;
    if (g_fe.gs == 10 && g_prev_gs_for_opt != 10) {
        g_vita_opt_cur = 0;
        s_opt_exit_frames = 0;
    }
    g_prev_gs_for_opt = g_fe.gs;
    if ((g_fe.gs == 10 || g_vita_in_game_opt) && !g_autotest_active) {
        int sdir = 0;
        if ((int)pad.ly - 128 < -55) sdir |= 1;
        if ((int)pad.ly - 128 >  55) sdir |= 2;
        if ((int)pad.lx - 128 < -55) sdir |= 4;
        if ((int)pad.lx - 128 >  55) sdir |= 8;
        int snew = sdir & ~s_opt_stick_prev;
        s_opt_stick_prev = sdir;

        uint32_t btn_accept = g_swap_xo ? SCE_CTRL_CIRCLE : SCE_CTRL_CROSS;
        uint32_t btn_cancel = g_swap_xo ? SCE_CTRL_CROSS  : SCE_CTRL_CIRCLE;
        if (g_dev_mode && (newly & (SCE_CTRL_LTRIGGER | SCE_CTRL_RTRIGGER))) {
            g_vita_opt_tab = !g_vita_opt_tab;
            g_vita_opt_cur = 0;
        }
        int opt_count = (g_dev_mode && g_vita_opt_tab == 1) ? 7 : 8;
        if ((newly & SCE_CTRL_UP)   || (snew & 1)) g_vita_opt_cur = (g_vita_opt_cur + opt_count - 1) % opt_count;
        if ((newly & SCE_CTRL_DOWN) || (snew & 2)) g_vita_opt_cur = (g_vita_opt_cur + 1) % opt_count;
        int dir = ((newly & SCE_CTRL_LEFT) || (snew & 4)) ? -1 : 1;
        int do_toggle = ((newly & (SCE_CTRL_LEFT | SCE_CTRL_RIGHT | btn_accept)) != 0u) || ((snew & (4 | 8)) != 0);
        if (do_toggle && g_dev_mode && g_vita_opt_tab == 1) {
            if (g_vita_opt_cur == 0) {
                static const int k_mults[4] = { 1, 5, 20, 100 };
                int idx = 0;
                for (int mi = 0; mi < 4; mi++) if (k_mults[mi] == g_dev_exp_mult) { idx = mi; break; }
                g_dev_exp_mult = k_mults[(idx + dir + 4) % 4];
                w2c_psz__game_psz_port_set_dev_opts(&g_game_inst, (u32)g_dev_exp_mult, (u32)g_dev_god_mode, (u32)g_dev_inf_pp);
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "DEV EXP MULTIPLIER: %dX", g_dev_exp_mult);
                g_toast_frames = 60;
            } else if ((g_vita_opt_cur == 1 || g_vita_opt_cur == 2) && (newly & btn_accept)) {
                u32 new_lv = w2c_psz__game_psz_port_dev_action(&g_game_inst, g_vita_opt_cur == 1 ? 1u : 2u);
                if (new_lv > 0u) snprintf(g_toast_msg, sizeof(g_toast_msg), "LEVEL UP! NOW LV %u", new_lv);
                else             snprintf(g_toast_msg, sizeof(g_toast_msg), "ENTER CITY/FIELD TO LEVEL UP");
                g_toast_frames = 75;
            } else if (g_vita_opt_cur == 3) {
                g_dev_god_mode = !g_dev_god_mode;
                w2c_psz__game_psz_port_set_dev_opts(&g_game_inst, (u32)g_dev_exp_mult, (u32)g_dev_god_mode, (u32)g_dev_inf_pp);
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "DEV GOD MODE: %s", g_dev_god_mode ? "ON" : "OFF");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 4) {
                g_dev_inf_pp = !g_dev_inf_pp;
                w2c_psz__game_psz_port_set_dev_opts(&g_game_inst, (u32)g_dev_exp_mult, (u32)g_dev_god_mode, (u32)g_dev_inf_pp);
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "DEV INFINITE PP: %s", g_dev_inf_pp ? "ON" : "OFF");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 5 && (newly & btn_accept)) {
                u32 m = w2c_psz__game_psz_port_dev_action(&g_game_inst, 3u);
                if (m > 0u) snprintf(g_toast_msg, sizeof(g_toast_msg), "MESETA: %u M", m);
                else        snprintf(g_toast_msg, sizeof(g_toast_msg), "LOAD A CHARACTER FIRST");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 6 && (newly & btn_accept)) {
                u32 ok = w2c_psz__game_psz_port_dev_action(&g_game_inst, 4u);
                snprintf(g_toast_msg, sizeof(g_toast_msg), ok ? "HP & PP REFILLED!" : "ENTER CITY/FIELD TO HEAL");
                g_toast_frames = 60;
            }
        } else if (do_toggle) {
            if (g_vita_opt_cur == 0) {
                g_swap_xo = !g_swap_xo;
                w2c_psz__game_psz_port_set_control_opts(&g_game_inst, (u32)(!g_swap_xo), (u32)g_live_menu_walk);
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "CONFIRM & INTERACT: %s",
                         g_swap_xo ? "JAPANESE (O)" : "WESTERN (X)");
                g_toast_frames = 75;
            } else if (g_vita_opt_cur == 1) {
                g_live_menu_walk = !g_live_menu_walk;
                w2c_psz__game_psz_port_set_control_opts(&g_game_inst, (u32)(!g_swap_xo), (u32)g_live_menu_walk);
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "LIVE MENU WALK: %s", g_live_menu_walk ? "ON (PSO/PSU)" : "OFF");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 2) {
                g_cam_auto_follow = !g_cam_auto_follow;
                w2c_psz__game_psz_port_set_camera_opts(&g_game_inst, (u32)g_cam_auto_follow, (u32)g_cam_rstick_sens);
    w2c_psz__game_psz_port_set_control_opts(&g_game_inst, (u32)(!g_swap_xo), (u32)g_live_menu_walk);
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "CAMERA AUTO-FOLLOW: %s", g_cam_auto_follow ? "ON" : "OFF (FREE)");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 3) {
                static const int k_sens[6] = { 50, 75, 100, 125, 150, 200 };
                int idx = 2;
                for (int si = 0; si < 6; si++) if (k_sens[si] == g_cam_rstick_sens) { idx = si; break; }
                g_cam_rstick_sens = k_sens[(idx + dir + 6) % 6];
                w2c_psz__game_psz_port_set_camera_opts(&g_game_inst, (u32)g_cam_auto_follow, (u32)g_cam_rstick_sens);
    w2c_psz__game_psz_port_set_control_opts(&g_game_inst, (u32)(!g_swap_xo), (u32)g_live_menu_walk);
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "RIGHT-STICK CAMERA: %d%%", g_cam_rstick_sens);
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 4) {
                g_skip_intro = !g_skip_intro;
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "SKIP INTRO LOGOS: %s", g_skip_intro ? "ON" : "OFF");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 5) {
                g_show_fps = !g_show_fps;
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "FPS COUNTER: %s", g_show_fps ? "SHOW" : "HIDE");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 6) {
                g_rear_touch_dodge = !g_rear_touch_dodge;
                vita_cfg_save();
                snprintf(g_toast_msg, sizeof(g_toast_msg), "REAR TOUCH DODGE: %s", g_rear_touch_dodge ? "ON" : "OFF");
                g_toast_frames = 60;
            } else if (g_vita_opt_cur == 7 && (newly & btn_accept)) {
                if (g_vita_in_game_opt) g_vita_in_game_opt = 0;
                else s_opt_exit_frames = 5;
            }
        }
        if ((newly & btn_cancel) || (g_vita_in_game_opt && (newly & (SCE_CTRL_TRIANGLE | SCE_CTRL_START)))) {
            if (g_vita_in_game_opt) g_vita_in_game_opt = 0;
            else s_opt_exit_frames = 5;
        }
        /* Keep DS from seeing swallowed nav/accept presses; only forward Cancel pulse to exit GS 10 */
        if (!g_vita_in_game_opt && s_opt_exit_frames > 0) {
            s_opt_exit_frames--;
            uint32_t active_cancel = g_swap_xo ? SCE_CTRL_CROSS : SCE_CTRL_CIRCLE;
            b = active_cancel;
        } else {
            b = 0u;
        }
    } else {
        s_opt_stick_prev = 0;
        s_opt_exit_frames = 0;
    }

    /* InfoPanel page toggle + Port Settings shortcut on PSO Start Menu (GS 1 HUD[1]) */
    if (g_fe.gs == 1 && g_fe.hud_id == 1 && !g_vita_in_game_opt && !g_autotest_active) {
        if (newly & SCE_CTRL_LTRIGGER) g_pso_info_page = (g_pso_info_page + 3) & 3;
        if (newly & SCE_CTRL_RTRIGGER) g_pso_info_page = (g_pso_info_page + 1) & 3;
        if (newly & SCE_CTRL_TRIANGLE) {
            g_vita_in_game_opt = 1;
            g_vita_opt_tab = 0;
            g_vita_opt_cur = 0;
            b = 0u;
        }
    }

    /* Optional Skip Intro Logos (GS 14 -> Title GS 0) once on startup */
    {
        static uint32_t s_skip_tick = 0;
        s_skip_tick++;
        if (g_skip_intro && !g_skip_intro_done && !g_autotest_active) {
            if (g_fe.gs == 14) {
                if ((s_skip_tick % 12u) < 3u) b |= SCE_CTRL_START;
            } else if (g_fe.gs >= 0 && s_skip_tick > 10u) {
                g_skip_intro_done = 1;
            }
        }
    }

    if (g_autotest_active) {
        /* Automated Vita3K E2E walkthrough (ONLY runs when ux0:data/psz/vita_autotest.txt exists):
         * Tests Title -> Select File -> Select Race -> Select Class -> Customize (3D!) -> Name Entry
         * -> Confirm -> Prologue -> Dairon City (HUD[0]) -> Start Menu -> Items -> Palette -> Shop! */
        wasm_rt_memory_t *am = w2c_psz__game_memory(env->game);
        uint16_t mb0 = rd16(am->data, DS_IO_BASE + 0x6cu);
        uint32_t mb_mode = (mb0 >> 14) & 3u;
        uint32_t mb_evy  = mb0 & 0x1fu;
        int screen_clear = (mb_mode == 0u || mb_evy <= 2u);
        uint32_t ab = 0;
        g_autotest_timer++;
        if ((g_autotest_timer % 180) == 179 || (g_autotest_stage == 6 && (g_autotest_timer % 10) == 0)) {
            char hb[160];
            snprintf(hb, sizeof(hb), "[autotest] hb stg=%d t=%d in=%d gs=%d pg=%d cur=%d sub=%d hud=%d ci=%d fps=%u.%u\n",
                     g_autotest_stage, g_autotest_timer, g_autotest_in_st, g_fe.gs, g_fe.page_id,
                     g_fe.cursor, g_fe.sub_cursor, g_fe.hud_id, g_fe.can_input,
                     g_fps_tenths / 10u, g_fps_tenths % 10u);
            psz_vita_log(hb);
        }
        switch (g_autotest_stage) {
            case 0: /* Wait for Title Screen (GS 0) to fade in completely */
                if (g_fe.gs == 0 && screen_clear) g_autotest_in_st++;
                else g_autotest_in_st = 0;
                if (g_autotest_in_st >= 35) {
                    vita_dump_fb_raw("title");
                    g_autotest_stage = 1; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 1: /* Press START -> Select File (GS 3) settled */
                if (g_fe.gs == 0 && (g_autotest_timer % 20) < 4) ab |= SCE_CTRL_START;
                if (g_fe.gs == 3 && g_fe.can_input && screen_clear) g_autotest_in_st++;
                else g_autotest_in_st = 0;
                if (g_autotest_in_st >= 20) {
                    vita_dump_fb_raw("select_file");
                    g_autotest_stage = 2; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 2: /* Press CROSS on Slot 1 (New Character) -> Select Race settled */
                if (g_fe.gs == 3 && g_fe.can_input && (g_autotest_timer % 24) < 4) ab |= SCE_CTRL_CROSS;
                if (g_fe.gs == 9 && g_fe.page_id == 0 && g_fe.sub_cursor == 0 && g_fe.can_input && screen_clear) g_autotest_in_st++;
                else g_autotest_in_st = 0;
                if (g_autotest_in_st >= 20) {
                    vita_dump_fb_raw("select_race");
                    g_autotest_stage = 3; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 3: /* Press CROSS on Human -> Select Class settled */
                if (g_fe.gs == 9 && g_fe.page_id == 0 && g_fe.sub_cursor == 0 && (g_autotest_timer % 24) < 4) ab |= SCE_CTRL_CROSS;
                if (g_fe.gs == 9 && g_fe.page_id == 0 && g_fe.sub_cursor >= 1 && g_fe.can_input && screen_clear) g_autotest_in_st++;
                else g_autotest_in_st = 0;
                if (g_autotest_in_st >= 20) {
                    vita_dump_fb_raw("select_class");
                    g_autotest_stage = 4; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 4: /* Press CROSS on HUmar -> Customize (3D Hunter!) settled */
                if (g_fe.gs == 9 && g_fe.page_id == 0 && (g_autotest_timer % 24) < 4) ab |= SCE_CTRL_CROSS;
                if (g_fe.gs == 9 && g_fe.page_id == 1 && g_fe.can_input && screen_clear) g_autotest_in_st++;
                else g_autotest_in_st = 0;
                if (g_autotest_in_st >= 25) {
                    vita_dump_fb_raw("customize");
                    g_autotest_stage = 5; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 5: /* Walk cursor down to row 6 (Next: Name >) and confirm -> Name Entry settled */
                if (g_fe.gs == 9 && g_fe.page_id == 1 && g_fe.can_input && (g_autotest_timer % 14) < 3) {
                    ab |= (g_fe.cursor == 6) ? SCE_CTRL_CROSS : SCE_CTRL_DOWN;
                }
                if (g_fe.gs == 9 && g_fe.page_id == 2 && g_fe.can_input) g_autotest_in_st++;
                else g_autotest_in_st = 0;
                if (g_autotest_in_st >= 25) {
                    vita_dump_fb_raw("name_entry");
                    g_autotest_stage = 6; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 6: /* Type letter(s) -> START (moves to OK) -> CROSS (confirm!) -> Confirm Character */
                if (g_fe.gs == 9 && g_fe.page_id == 2 && g_fe.can_input) {
                    int cy = g_autotest_timer % 80;
                    if      (cy >= 8  && cy < 12) ab |= SCE_CTRL_CROSS;
                    else if (cy >= 24 && cy < 28) ab |= SCE_CTRL_RIGHT;
                    else if (cy >= 36 && cy < 40) ab |= SCE_CTRL_CROSS;
                    else if (cy >= 50 && cy < 54) ab |= SCE_CTRL_START;
                    else if (cy >= 66 && cy < 70) ab |= SCE_CTRL_CROSS;
                }
                if (g_fe.gs == 9 && g_fe.page_id == 3 && g_fe.can_input && screen_clear) g_autotest_in_st++;
                else g_autotest_in_st = 0;
                if (g_autotest_in_st >= 20) {
                    vita_dump_fb_raw("confirm_char");
                    g_autotest_stage = 7; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 7: /* Confirm YES -> wait for unfaded Prologue VN shot -> skip to Dairon City (GS 1) */
                if (g_fe.gs == 12 && screen_clear) {
                    g_autotest_in_st++;
                    if (g_autotest_in_st == 30) vita_dump_fb_raw("vn_prologue");
                }
                if (g_fe.gs != 1 && g_fe.gs != 12) {
                    if ((g_autotest_timer % 12) < 4) ab |= SCE_CTRL_CROSS;
                } else if (g_fe.gs == 12 && g_autotest_in_st > 35) {
                    /* Press TRIANGLE (DS X = Skip VN) + CROSS to skip Prologue cleanly into Dairon City */
                    int cy = g_autotest_timer % 24;
                    if      (cy >= 0  && cy < 4)  ab |= SCE_CTRL_TRIANGLE;
                    else if (cy >= 8  && cy < 12) ab |= SCE_CTRL_START;
                    else if (cy >= 16 && cy < 20) ab |= SCE_CTRL_CROSS;
                }
                if (g_fe.gs == 1 && screen_clear) {
                    g_autotest_stage = 8; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 8: /* Wait for Dairon City (GS 1) unfaded -> dump dairon_city -> open Start Menu */
                if (g_fe.gs == 1 && g_fe.hud_id <= 0 && screen_clear) g_autotest_in_st++;
                if (g_autotest_in_st == 25) vita_dump_fb_raw("dairon_city");
                if (g_autotest_in_st > 30 && g_fe.hud_id <= 0 && (g_autotest_timer % 20) < 4) ab |= SCE_CTRL_START;
                if (g_fe.gs == 1 && g_fe.hud_id == 1 && g_fe.sm_count > 0) {
                    g_autotest_stage = 9; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 9: /* Wait for Start Menu settled -> dump start_menu -> open Items (HUD[4]) */
                if (g_fe.gs == 1 && g_fe.hud_id == 1 && g_fe.sm_count > 0) g_autotest_in_st++;
                if (g_autotest_in_st == 18) vita_dump_fb_raw("start_menu");
                if (g_autotest_in_st > 24 && g_fe.hud_id == 1 && (g_autotest_timer % 20) < 4) ab |= SCE_CTRL_CROSS;
                if (g_fe.gs == 1 && g_fe.hud_id == 4) {
                    g_autotest_stage = 10; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 10: /* Wait for Items settled -> dump sm_items -> back to Start Menu -> open Palette (HUD[3]) */
                if (g_fe.gs == 1 && g_fe.hud_id == 4) {
                    g_autotest_in_st++;
                    if (g_autotest_in_st == 28) vita_dump_fb_raw("sm_items");
                    if (g_autotest_in_st > 34 && (g_autotest_timer % 18) < 4) ab |= SCE_CTRL_CIRCLE;
                } else if (g_fe.gs == 1 && g_fe.hud_id == 1 && g_fe.sm_count > 0) {
                    int cur_id = (g_fe.sm_cursor >= 0 && g_fe.sm_cursor < g_fe.sm_count) ? g_fe.sm_ids[g_fe.sm_cursor] : -1;
                    if ((g_autotest_timer % 16) < 4) {
                        ab |= (cur_id == 2) ? SCE_CTRL_CROSS : SCE_CTRL_DOWN;
                    }
                }
                if (g_fe.gs == 1 && g_fe.hud_id == 3) {
                    g_autotest_stage = 11; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 11: /* Wait for Palette settled -> dump sm_palette -> close menu -> walk to Shop (GS 8) */
                if (g_fe.gs == 1 && g_fe.hud_id == 3) {
                    g_autotest_in_st++;
                    if (g_autotest_in_st == 28) vita_dump_fb_raw("sm_palette");
                    if (g_autotest_in_st > 34 && (g_autotest_timer % 16) < 4) ab |= SCE_CTRL_START;
                } else if (g_fe.gs == 1 && g_fe.hud_id > 0) {
                    if ((g_autotest_timer % 16) < 4) ab |= SCE_CTRL_START;
                } else if (g_fe.gs == 1) {
                    if (g_autotest_timer < 120) {
                        ab |= SCE_CTRL_UP;
                        if ((g_autotest_timer % 12) < 3) ab |= SCE_CTRL_CROSS;
                    } else if (g_autotest_timer < 220) {
                        ab |= SCE_CTRL_LEFT;
                        if ((g_autotest_timer % 12) < 3) ab |= SCE_CTRL_CROSS;
                    } else {
                        ab |= SCE_CTRL_UP;
                        if ((g_autotest_timer % 12) < 3) ab |= SCE_CTRL_CROSS;
                    }
                }
                if (g_fe.gs == 8 && screen_clear) {
                    g_autotest_stage = 12; g_autotest_timer = 0; g_autotest_in_st = 0;
                }
                break;
            case 12: /* Capture Shop Root & Shop Buy -> Done! */
                if (g_fe.gs == 8 && screen_clear) g_autotest_in_st++;
                if (g_autotest_in_st == 25) vita_dump_fb_raw("shop_root");
                if (g_autotest_in_st >= 32 && g_autotest_in_st < 36) ab |= SCE_CTRL_CROSS;
                if (g_autotest_in_st == 65) {
                    vita_dump_fb_raw("shop_buy");
                    psz_vita_log("[autotest] DONE (Title->CharCreate->Prologue->City->StartMenu->Items->Palette->Shop)!\n");
                    g_running = 0;
                }
                break;
        }
        b = ab;
    }

    /* Map Vita buttons + Left/Right analog sticks -> DS active-low KEYINPUT (bits 0..9) + KEYXY (X=bit10, Y=bit11) */
    uint16_t ki  = 0x03ffu;
    uint16_t kxy = 0x2c00u; /* NitroSDK PAD_Read shared KEYXY: X=bit10, Y=bit11, Debug=bit13 (active-low) */
    int in_combat_palette = (g_fe.gs == 1 && g_fe.hud_id <= 0 && !g_single_swapped && !g_autotest_active && !g_shop_ui.active);
    uint32_t btn_a, btn_b;
    if (in_combat_palette) {
        /* Combat Action Palette is ALWAYS positional diamond: Square=Y, Cross=B, Circle=A! */
        btn_a = SCE_CTRL_CIRCLE;
        btn_b = SCE_CTRL_CROSS;
    } else {
        btn_a = (g_swap_xo && !g_autotest_active) ? SCE_CTRL_CIRCLE : SCE_CTRL_CROSS;
        btn_b = (g_swap_xo && !g_autotest_active) ? SCE_CTRL_CROSS  : SCE_CTRL_CIRCLE;
    }
    if (b & btn_a)             ki  &= ~(1u << 0);  /* DS A */
    if (b & btn_b)             ki  &= ~(1u << 1);  /* DS B */
    if (s_sel_pulse_frames > 0) {
        s_sel_pulse_frames--;
        ki &= ~(1u << 2);  /* DS SELECT (Field Grid Map toggle, combo-safe) */
    }
    if (b & SCE_CTRL_START)    ki  &= ~(1u << 3);  /* START */
    if (b & SCE_CTRL_RIGHT)    ki  &= ~(1u << 4);
    if (b & SCE_CTRL_LEFT)     ki  &= ~(1u << 5);
    if (b & SCE_CTRL_UP)       ki  &= ~(1u << 6);
    if (b & SCE_CTRL_DOWN)     ki  &= ~(1u << 7);
    if (b & SCE_CTRL_RTRIGGER) ki  &= ~(1u << 8);  /* R */
    if (b & SCE_CTRL_LTRIGGER) ki  &= ~(1u << 9);  /* L */
    if (b & SCE_CTRL_TRIANGLE) kxy &= ~(1u << 10); /* X */
    if (b & SCE_CTRL_SQUARE)   kxy &= ~(1u << 11); /* Y */

    /* True 360-degree Left Analog Movement + Smooth Right-Stick Horizontal Camera Orbit */
    {
        int alx = 0, aly = 0, arx = 0;
        if (!g_autotest_active && g_fe.gs != 10 && !g_vita_in_game_opt) {
            int lx = (int)pad.lx - 128;
            int ly = (int)pad.ly - 128;
            int rx = (int)pad.rx - 128;
            if (lx < -127) lx = -127; else if (lx > 127) lx = 127;
            if (ly < -127) ly = -127; else if (ly > 127) ly = 127;
            if (rx < -127) rx = -127; else if (rx > 127) rx = 127;
            int in_free_roam = (g_fe.gs == 1 && g_fe.hud_id <= 0 && !g_single_swapped && !g_shop_ui.active);
            int live_walk_menu = 0;
            if (g_live_menu_walk && !g_single_swapped && g_fe.gs == 1) {
                int h = g_fe.hud_id;
                if (h == 1 || h == 3 || h == 4 || h == 5 || h == 6 ||
                    h == 8 || h == 9 || h == 11 || h == 13 || h == 17) {
                    live_walk_menu = 1;
                }
            }
            int dpad_held = (b & (SCE_CTRL_UP | SCE_CTRL_DOWN | SCE_CTRL_LEFT | SCE_CTRL_RIGHT)) != 0;
            if (in_free_roam) {
                if (!dpad_held && (lx * lx + ly * ly) >= 26 * 26) {
                    alx = lx;
                    aly = ly;
                    ki &= ~(1u << 6); /* Hold consistent move trigger; FUN_0203d388 uses exact 360 deg (lx, ly) with cardinal snap */
                }
                if (rx >= 24 || rx <= -24) arx = rx;
            } else if (live_walk_menu) {
                /* #69 PSO/PSU-style Live Menu Walk: Left Stick walks character, D-Pad navigates open menu! */
                if ((lx * lx + ly * ly) >= 26 * 26) {
                    alx = lx;
                    aly = ly;
                }
                if (rx >= 24 || rx <= -24) arx = rx;
            } else if ((lx * lx + ly * ly) >= 52 * 52) {
                int ax = lx < 0 ? -lx : lx;
                int ay = ly < 0 ? -ly : ly;
                if (ax > ay) {
                    if (lx > 0) ki &= ~(1u << 4);
                    else        ki &= ~(1u << 5);
                } else {
                    if (ly < 0) ki &= ~(1u << 6);
                    else        ki &= ~(1u << 7);
                }
            }
        }
        w2c_psz__game_psz_port_set_analog(env->game, (u32)alx, (u32)aly, (u32)arx);
        {
            u32 extra_btns = 0u;
            if (!g_autotest_active && g_fe.gs == 1 && g_fe.hud_id <= 0 && !g_single_swapped && !g_vita_in_game_opt && !g_shop_ui.active) {
                /* Direct L2 Dodge Roll: true L2 trigger (PSTV/DS4/reVita via Ext2) OR optional Back Touchpad Left Half (#103) */
                if (btn_l2) extra_btns |= 1u;
                if (g_rear_touch_dodge) {
                    SceTouchData btd;
                    memset(&btd, 0, sizeof(btd));
                    if (sceTouchPeek(SCE_TOUCH_PORT_BACK, &btd, 1) > 0 && btd.reportNum > 0) {
                        for (int ti = 0; ti < (int)btd.reportNum && ti < 4; ti++) {
                            if (btd.report[ti].x < 960) { extra_btns |= 1u; break; }
                        }
                    }
                }
            }
            w2c_psz__game_psz_port_set_extra_btns(env->game, extra_btns);
        }
    }

    env->cur_keyinput = ki;
    env->cur_keyxy    = kxy;

    /* Front capacitive touchscreen (1920x1088 -> 960x544 -> DS 256x192 hitboxes) */
    SceTouchData td;
    memset(&td, 0, sizeof(td));
    env->touch_down = 0;
    if (sceTouchPeek(SCE_TOUCH_PORT_FRONT, &td, 1) > 0 && td.reportNum > 0) {
        int vx = td.report[0].x / 2;
        int vy = td.report[0].y / 2;
        if (g_single_swapped) {
            int dw = (VITA_H * DS_W) / DS_H;
            int dx0 = (VITA_W - dw) / 2;
            if (vx >= dx0 && vx < dx0 + dw) {
                env->touch_x = (uint16_t)(((vx - dx0) * DS_W) / dw);
                env->touch_y = (uint16_t)((vy * DS_H) / VITA_H);
                env->touch_down = 1;
            }
        } else if (g_fe.gs == 8) {
            int ax0, ay0, aw, ah;
            psz_shop_menu_rect_in(0, 0, VITA_W, VITA_H, &ax0, &ay0, &aw, &ah);
            if (vx >= ax0 && vx < ax0 + aw && vy >= ay0 && vy < ay0 + ah) {
                env->touch_x = (uint16_t)(((vx - ax0) * DS_W) / aw);
                env->touch_y = (uint16_t)(((vy - ay0) * DS_H) / ah);
                env->touch_down = 1;
            }
        } else if (g_fe.gs == 1 && (g_fe.hud_id == 14 || g_fe.hud_id == 2)) {
            int dw = 460, dh = 345;
            int dx = (VITA_W - dw) / 2, dy = VITA_H - dh - 18;
            if (vx >= dx && vx < dx + dw && vy >= dy && vy < dy + dh) {
                env->touch_x = (uint16_t)(((vx - dx) * DS_W) / dw);
                env->touch_y = (uint16_t)(((vy - dy) * DS_H) / dh);
                env->touch_down = 1;
            }
        } else if (g_fe.gs == 1 && g_fe.hud_id >= 3 && g_fe.hud_id != 4 && g_fe.hud_id != 5 &&
                   g_fe.hud_id != 6 && g_fe.hud_id != 7 && g_fe.hud_id != 11 && g_fe.hud_id != 12 &&
                   g_fe.hud_id != 14 && g_fe.hud_id != 15 && g_fe.hud_id != 16 && g_fe.hud_id != 19) {
            int blits[3][8];
            int nb = get_start_submenu_blits(g_fe.hud_id, blits);
            for (int i = 0; i < nb; i++) {
                int dx = blits[i][4], dy = blits[i][5], dw = blits[i][6], dh = blits[i][7];
                if (vx >= dx && vx < dx + dw && vy >= dy && vy < dy + dh) {
                    env->touch_x = (uint16_t)(blits[i][0] + ((vx - dx) * blits[i][2]) / dw);
                    env->touch_y = (uint16_t)(blits[i][1] + ((vy - dy) * blits[i][3]) / dh);
                    env->touch_down = 1;
                    break;
                }
            }
        } else if (g_fe.gs == 9 && g_fe.page_id == 2) {
            int dw = 480, dh = 360, dx = (VITA_W - dw) / 2, dy = (VITA_H - dh) / 2 - 12;
            if (vx >= dx && vx < dx + dw && vy >= dy && vy < dy + dh) {
                env->touch_x = (uint16_t)(((vx - dx) * DS_W) / dw);
                env->touch_y = (uint16_t)(((vy - dy) * DS_H) / dh);
                env->touch_down = 1;
            }
        }
    }

    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    m->data[DS_KEYINPUT_ADDR + 0] = (uint8_t)(env->cur_keyinput & 0xffu);
    m->data[DS_KEYINPUT_ADDR + 1] = (uint8_t)(env->cur_keyinput >> 8);
    m->data[DS_KEYXY_ADDR + 0]    = (uint8_t)(env->cur_keyxy & 0xffu);
    m->data[DS_KEYXY_ADDR + 1]    = (uint8_t)(env->cur_keyxy >> 8);
}

static void present_vita_frame_ex(struct w2c_env *env, int is_midpoint) {
    uint64_t t_ren0 = sceKernelGetProcessTimeWide();
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    g_swap_lcd = (rd16(m->data, DS_IO_BASE + 0x304) >> 15) & 1u;

    if (!is_midpoint) {
        u32 fe_ptr = w2c_psz__game_psz_port_query_frontend_ui(env->game);
        if (fe_ptr && (uint64_t)fe_ptr + sizeof(PszFrontendUiState) <= m->size) {
            memcpy(&g_fe, m->data + fe_ptr, sizeof(PszFrontendUiState));
        } else {
            memset(&g_fe, 0, sizeof(g_fe));
            g_fe.gs = -1;
        }
        g_gamestate = g_fe.gs;
        u32 fm_ptr = w2c_psz__game_psz_port_query_field_map(env->game);
        if (fm_ptr && (uint64_t)fm_ptr + sizeof(PszFieldMapState) <= m->size) {
            memcpy(&g_fmap, m->data + fm_ptr, sizeof(PszFieldMapState));
        } else {
            memset(&g_fmap, 0, sizeof(g_fmap));
        }
        if (g_fe.gs == 1 || g_fe.gs == 8) {
            u32 sh_ptr = w2c_psz__game_psz_port_query_shop_ui(env->game);
            if (sh_ptr && (uint64_t)sh_ptr + sizeof(PszShopUiState) <= m->size) {
                memcpy(&g_shop_ui, m->data + sh_ptr, sizeof(PszShopUiState));
            } else {
                memset(&g_shop_ui, 0, sizeof(g_shop_ui));
            }
        } else {
            g_shop_ui.active = 0;
            g_shop_ui.view_mode = 0;
        }
        memset(&g_sub_ui, 0, sizeof(g_sub_ui));
        if (g_fe.gs == 1 && (g_fe.hud_id == 3 || g_fe.hud_id == 4 || g_fe.hud_id == 5 ||
                             g_fe.hud_id == 6 || g_fe.hud_id == 11 || g_fe.hud_id == 12)) {
            u32 sm_ptr = w2c_psz__game_psz_port_query_submenu_ui(env->game);
            if (sm_ptr && (uint64_t)sm_ptr + sizeof(PszSubmenuUiState) <= m->size) {
                memcpy(&g_sub_ui, m->data + sm_ptr, sizeof(PszSubmenuUiState));
            }
        }
    }

    int scene_mode = psz_select_single_scene_mode(1, g_single_swapped != 0u, g_fe.gs, g_fe.page_id);
    gx_set_scene_shift_x(psz_scene_3d_shift_x(scene_mode, g_fe.gs));
    gx_set_vn_wide_bg(scene_mode == PSZ_SCENE_VN ? 1 : 0);

    uint32_t slot = g_gxm.back_idx;
    uint32_t e1_slot = is_midpoint ? g_last_2d_slot : slot;
    if (!is_midpoint) {
        int is_native_sub = (g_fe.hud_id == 3 || g_fe.hud_id == 4 || g_fe.hud_id == 5 ||
                             g_fe.hud_id == 6 || g_fe.hud_id == 7 || g_fe.hud_id == 11 ||
                             g_fe.hud_id == 12 || g_fe.hud_id == 15 || g_fe.hud_id == 16 || g_fe.hud_id == 19);
        int want_hud0  = (!g_single_swapped && g_fe.gs == 1 && g_fe.hud_id <= 0);
        int want_sub   = (!g_single_swapped && g_fe.gs == 1 && g_fe.hud_id >= 3 && g_fe.hud_id != 14 && !is_native_sub);
        int want_name  = (!g_single_swapped && g_fe.gs == 9 && g_fe.page_id == 2);
        int need_e1    = (g_single_swapped || want_hud0 || want_sub || want_name ||
                          (g_fe.gs == 1 && (g_fe.hud_id == 2 || g_fe.hud_id == 14)));
        if (need_e1) {
            static uint32_t s_e1_tmp[DS_W * DS_H];
            if (want_name) {
                render_ds_screen_layers(m->data, 1, s_e1_tmp, 0x0fu, 1, 0, 4u);
                memcpy(g_gxm.e1_px[slot], s_e1_tmp, DS_W * DS_H * sizeof(uint32_t));
            } else if (want_hud0) {
                /* Extract ONLY the 3 HUD corner widgets via cached RAM -> sequential write-combined burst! */
                render_ds_screen_ex(m->data, 1, g_fb_eng1_rgba, 16u);
                psz_extract_eng1_hud_widgets(g_fb_eng1_rgba, s_e1_tmp);
                uint32_t *dst = g_gxm.e1_px[slot];
                for (int y = 2; y < 60; y++) {
                    memcpy(dst + y * DS_W, s_e1_tmp + y * DS_W, 256u * sizeof(uint32_t));
                }
                for (int y = 96; y < 192; y++) {
                    memcpy(dst + y * DS_W + 128, s_e1_tmp + y * DS_W + 128, 98u * sizeof(uint32_t));
                }
            } else if (want_sub) {
                render_ds_screen_ex(m->data, 1, g_fb_eng1_rgba, 4u);
                psz_extract_eng1_start_submenu(g_fb_eng1_rgba, s_e1_tmp, 1);
                memcpy(g_gxm.e1_px[slot], s_e1_tmp, DS_W * DS_H * sizeof(uint32_t));
            } else {
                render_ds_screen_ex(m->data, 1, s_e1_tmp, 16u);
                memcpy(g_gxm.e1_px[slot], s_e1_tmp, DS_W * DS_H * sizeof(uint32_t));
            }
        }
    }

    render_vita_scene_gxm(m->data, scene_mode, slot, is_midpoint);
    render_vita_overlays(NULL, &g_fe, e1_slot);

    {
        uint64_t now_us = sceKernelGetProcessTimeWide();
        uint32_t dt = (uint32_t)(now_us - t_ren0);
        g_render_us_avg = g_render_us_avg ? ((g_render_us_avg * 7u + dt) >> 3) : dt;
        g_fps_win_frames++;
        if (g_fps_win_t0 == 0) {
            g_fps_win_t0 = now_us;
        } else if (now_us - g_fps_win_t0 >= 500000ULL) {
            uint64_t span = now_us - g_fps_win_t0;
            g_fps_tenths = (uint32_t)((g_fps_win_frames * 10000000ULL) / span);
            g_fps_win_t0 = now_us;
            g_fps_win_frames = 0;
        }
        if (g_show_fps) {
            char ftxt[96];
            snprintf(ftxt, sizeof(ftxt), "%u.%u FPS GXM  GM %u  GX %u  RN %u  AU %u.%uMS",
                     g_fps_tenths / 10u, g_fps_tenths % 10u,
                     g_game_us_avg / 1000u, g_gx_us_avg / 1000u,
                     g_render_us_avg / 1000u,
                     g_aud_mix_us_avg / 1000u, (g_aud_mix_us_avg % 1000u) / 100u);
            int tw = fb_text_width(ftxt, 1);
            int pw = tw + 16;
            int px = (VITA_W - pw) / 2;
            int py = 4;
            fb_fill_rect(NULL, px, py, pw, 16, 10, 18, 32, 210);
            fb_draw_rect(NULL, px, py, pw, 16, 120, 180, 235, 220);
            uint8_t cr = (g_fps_tenths >= 280u) ? 140 : ((g_fps_tenths >= 200u) ? 255 : 255);
            uint8_t cg = (g_fps_tenths >= 280u) ? 255 : ((g_fps_tenths >= 200u) ? 215 : 110);
            uint8_t cb = (g_fps_tenths >= 280u) ? 160 : ((g_fps_tenths >= 200u) ? 90  : 110);
            fb_draw_text(NULL, px + 8, py + 5, 1, cr, cg, cb, 255, ftxt);
        }
        if (g_toast_frames > 0) {
            g_toast_frames--;
            int tw = fb_text_width(g_toast_msg, 2);
            int pw = tw + 24;
            int px = (VITA_W - pw) / 2;
            int py = 28;
            fb_fill_rect(NULL, px, py, pw, 26, 14, 28, 52, 235);
            fb_draw_rect(NULL, px, py, pw, 26, 244, 178, 44, 255);
            fb_draw_text(NULL, px + 12, py + 6, 2, 255, 240, 180, 255, g_toast_msg);
        }
    }
    if (g_pending_shot_tag) {
        const char *tag = g_pending_shot_tag;
        g_pending_shot_tag = NULL;
        gxm_end_frame_ex(1);
        vita_dump_fb_raw_now(tag);
    } else if (g_autotest_active && env->frame_count < 6u) {
        gxm_end_frame_ex(1);
    } else {
        gxm_end_frame();
    }
    if (g_save_dirty > 0) {
        g_save_dirty--;
        if (g_save_dirty == 0) {
            g_save_dirty = 1;
            vita_save_flush();
        }
    }
    if (g_save_ext_dirty > 0) {
        g_save_ext_dirty--;
        if (g_save_ext_dirty == 0) {
            g_save_ext_dirty = 1;
            vita_save_flush();
        }
    }
    g_last_present_us = sceKernelGetProcessTimeWide();
    g_pres_us_frame += (uint32_t)(g_last_present_us - t_ren0);
    env->frame_count++;
}

static void present_vita_frame(struct w2c_env *env) {
    present_vita_frame_ex(env, 0);
}

/* ---- 3D GX MMIO + FIFO Hooks ---- */
void psz_gx_mmio_write32(uint8_t *ram, uint32_t addr, uint32_t val) {
    /* CRITICAL: Do NOT call sceKernelGetProcessTimeWide() per 32-bit MMIO write!
     * Dairon City issues ~15,000+ MMIO writes/frame; 30,000 kernel syscalls/frame costs ~10-15ms on Vita! */
    gx_process_mmio_write32(ram, addr, val);
}

void w2c_env_psz_host_gx_fifo(struct w2c_env *env, u32 src_ptr, u32 byte_len) {
    if (!env || !env->game || !src_ptr || byte_len < 4) return;
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    uint32_t words = byte_len >> 2;
    if ((uint64_t)src_ptr + (uint64_t)words * 4u > m->size) return;
    uint64_t t0 = sceKernelGetProcessTimeWide();
    for (uint32_t i = 0; i < words; i++) {
        gx_process_mmio_write32(m->data, 0x04000400u, rd32(m->data, src_ptr + i * 4u));
    }
    g_gx_us_frame += (uint32_t)(sceKernelGetProcessTimeWide() - t0);
}

/* ---- wasm2c Host Import Implementations (env module) ---- */
void w2c_env_psz_host_log(struct w2c_env *env, u32 msg_ptr) { (void)env; (void)msg_ptr; }
void w2c_env_psz_host_log_hex(struct w2c_env *env, u32 tag_ptr, u32 a, u32 b) { (void)env; (void)tag_ptr; (void)a; (void)b; }
void w2c_env_psz_host_stub_hit(struct w2c_env *env, u32 name_ptr) { (void)env; (void)name_ptr; }

static uint64_t g_tick_t0_us = 0;

void w2c_env_psz_host_vblank_wait(struct w2c_env *env) {
    if (!g_autotest_active) {
        wasm_rt_memory_t *em = w2c_psz__game_memory(env->game);
        psz_ds_update_entropy(em->data, (uint64_t)time(NULL), sceKernelGetProcessTimeWide(),
                              (uint32_t)env->frame_count, 0);
    }
    if (env->vblank_pumped_this_frame == 0) {
        poll_vita_input(env);
        if (g_skip_intro && !g_skip_intro_done && g_fe.gs == 14 && !g_autotest_active) {
            /* Fast-forward GS 14 boot logos straight to Title Screen without waiting for VSync */
            wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
            u32 fe_ptr = w2c_psz__game_psz_port_query_frontend_ui(env->game);
            if (fe_ptr && (size_t)fe_ptr + sizeof(g_fe) <= m->size) {
                memcpy(&g_fe, m->data + fe_ptr, sizeof(g_fe));
            }
            env->frame_count++;
            g_tick_t0_us = 0;
            env->vblank_pumped_this_frame++;
            return;
        }
        present_vita_frame_ex(env, 0);
    } else if (g_skip_intro && !g_skip_intro_done && g_fe.gs == 14 && !g_autotest_active) {
        g_tick_t0_us = 0;
    } else if (env->vblank_pumped_this_frame == 1 && g_fps_mode == 60u && g_gamestate == 1) {
        /* Interpolated 60 FPS midpoint frame (reuses primary 2D textures for ~0.4ms RN!) */
        uint64_t now = sceKernelGetProcessTimeWide();
        if (g_tick_t0_us == 0 || (now - g_tick_t0_us) < 28000ULL) {
            poll_vita_input(env);
            present_vita_frame_ex(env, 1);
        }
        uint64_t tw0 = sceKernelGetProcessTimeWide();
        if (g_tick_t0_us != 0 && (tw0 - g_tick_t0_us) < 30000ULL) {
            sceDisplayWaitVblankStart();
            if (sceKernelGetProcessTimeWide() - g_tick_t0_us < 30000ULL) {
                sceDisplayWaitVblankStart();
            }
        }
        uint64_t tw_end = sceKernelGetProcessTimeWide();
        g_tick_t0_us = tw_end;
        g_pres_us_frame += (uint32_t)(tw_end - tw0);
    } else {
        /* Lock authentic 30.0 Hz pacing (max 2 VBlanks = 33.33ms, 30ms threshold avoids both 34fps & 20fps!) */
        uint64_t tw0 = sceKernelGetProcessTimeWide();
        if (g_tick_t0_us != 0 && (tw0 - g_tick_t0_us) < 30000ULL) {
            sceDisplayWaitVblankStart();
            if (sceKernelGetProcessTimeWide() - g_tick_t0_us < 30000ULL) {
                sceDisplayWaitVblankStart();
            }
        }
        uint64_t tw_end = sceKernelGetProcessTimeWide();
        g_tick_t0_us = tw_end;
        g_pres_us_frame += (uint32_t)(tw_end - tw0);
        env->frame_count++;
    }
    env->vblank_pumped_this_frame++;
}

static uint64_t ds_ticks(struct w2c_env *env) {
    uint64_t now_us = sceKernelGetProcessTimeWide();
    uint64_t elapsed = (now_us >= env->t0_us) ? (now_us - env->t0_us) : 0ULL;
    return (elapsed * 523656ULL) / 1000000ULL;
}

u32 w2c_env_psz_host_get_ticks_lo(struct w2c_env *env) { return (u32)(ds_ticks(env) & 0xffffffffULL); }
u32 w2c_env_psz_host_get_ticks_hi(struct w2c_env *env) { return (u32)(ds_ticks(env) >> 32); }

u32 w2c_env_psz_host_fs_open(struct w2c_env *env, u32 path_ptr) {
    const char *rel = (const char *)mem_ptr(env, path_ptr);
    if (!rel) return (u32)-1;
    while (*rel == '/') rel++;
    int fid = nds_fnt_find_file_id(env, rel);
    if (fid < 0) return (u32)-1;
    uint32_t fs = 0, fsz = 0;
    if (!rom_fid_bounds(env, (uint32_t)fid, &fs, &fsz)) return (u32)-1;
    env->rom_seek_pos = 0;
    return 0x40000000u | (uint32_t)fid;
}
u32 w2c_env_psz_host_fs_open_by_id(struct w2c_env *env, u32 file_id) {
    uint32_t fs = 0, fsz = 0;
    if (!rom_fid_bounds(env, file_id, &fs, &fsz)) return (u32)-1;
    env->rom_seek_pos = 0;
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
    int got = vita_rom_read(env, fstart + env->rom_seek_pos, dst, to_read);
    env->rom_seek_pos += (uint32_t)got;
    return (u32)got;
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
u32 w2c_env_psz_host_debug_flags(struct w2c_env *env) { (void)env; return 0; }
u32 w2c_env_psz_host_overlay_load(struct w2c_env *env, u32 ov_id) { (void)env; (void)ov_id; return 1; }

u32 w2c_env_psz_host_save_read(struct w2c_env *env, u32 off, u32 dst_ptr, u32 len) {
    uint8_t *dst = mem_ptr(env, dst_ptr);
    if (!dst) return 0;
    if (off >= SAVE_BYTES) {
        u32 eoff = off - SAVE_BYTES;
        if (eoff >= SAVE_EXT_BYTES) return 0;
        if (eoff + len > SAVE_EXT_BYTES) len = SAVE_EXT_BYTES - eoff;
        memcpy(dst, g_save_ext_buf + eoff, len);
        return len;
    }
    if (off + len > SAVE_BYTES) len = SAVE_BYTES - off;
    memcpy(dst, g_save_buf + off, len);
    return len;
}
u32 w2c_env_psz_host_save_write(struct w2c_env *env, u32 off, u32 src_ptr, u32 len) {
    const uint8_t *src = mem_ptr(env, src_ptr);
    if (!src) return 0;
    if (off >= SAVE_BYTES) {
        u32 eoff = off - SAVE_BYTES;
        if (eoff >= SAVE_EXT_BYTES) return 0;
        if (eoff + len > SAVE_EXT_BYTES) len = SAVE_EXT_BYTES - eoff;
        memcpy(g_save_ext_buf + eoff, src, len);
        g_save_ext_dirty = 15;
        return len;
    }
    if (off + len > SAVE_BYTES) len = SAVE_BYTES - off;
    memcpy(g_save_buf + off, src, len);
    g_save_dirty = 15; /* Coalesce burst EEPROM chunk writes into one single SD flush */
    return len;
}
u32 w2c_env_psz_host_touch_read(struct w2c_env *env, u32 out_ptr) {
    uint8_t *p = mem_ptr(env, out_ptr);
    if (!p) return 0;
    uint16_t vals[4] = { env->touch_x, env->touch_y, env->touch_down, 0 };
    memcpy(p, vals, sizeof(vals));
    return env->touch_down;
}

/* Netplay stubs (offline-first Vita build) */
u32  w2c_env_psz_host_net_host(struct w2c_env *e, u32 beacon_ptr, u32 beacon_len) {
    const uint8_t *b = beacon_ptr ? mem_ptr(e, beacon_ptr) : NULL;
    return (u32)vita_ws_host(b, beacon_len);
}
u32  w2c_env_psz_host_net_scan(struct w2c_env *e) {
    (void)e;
    return (u32)vita_ws_scan();
}
u32  w2c_env_psz_host_net_join(struct w2c_env *e, u32 room_idx) {
    (void)e;
    return (u32)vita_ws_join(room_idx);
}
void w2c_env_psz_host_net_disconnect(struct w2c_env *e) {
    (void)e;
    vita_ws_disconnect();
}
void w2c_env_psz_host_net_set_entry(struct w2c_env *e, u32 allow) {
    (void)e;
    vita_ws_set_entry(allow != 0u);
}
u32  w2c_env_psz_host_net_send(struct w2c_env *e, u32 buf_ptr, u32 len) {
    const uint8_t *p = buf_ptr ? mem_ptr(e, buf_ptr) : NULL;
    return (u32)vita_ws_send_binary(p, len);
}
u32  w2c_env_psz_host_net_poll(struct w2c_env *e, u32 out_ptr, u32 max_len) {
    uint8_t *dst = out_ptr ? mem_ptr(e, out_ptr) : NULL;
    return (u32)vita_ws_poll_event(dst, max_len);
}

/* ---- Audio Host Imports (mutex-guarded with Vita SceAudioOut thread) ---- */
static void aud_lock(void)   { if (g_aud_mtx >= 0) sceKernelLockMutex(g_aud_mtx, 1, NULL); }
static void aud_unlock(void) { if (g_aud_mtx >= 0) sceKernelUnlockMutex(g_aud_mtx, 1); }

void w2c_env_psz_host_snd_init(struct w2c_env *env) { (void)env; aud_lock(); psz_audio_init_state(); aud_unlock(); }

static SceUID   s_bgm_sdat_uid = -1;
static uint8_t *s_bgm_sdat_buf = NULL;
static uint32_t s_bgm_sdat_len = 0;

u32 w2c_env_psz_host_snd_open_sdat(struct w2c_env *env, u32 slot, u32 path_ptr) {
    const char *raw = (const char *)mem_ptr(env, path_ptr);
    if (!raw || slot >= PSZ_AUDIO_MAX_SDATS) return 0;
    const char *path = raw;
    if (path[0] == 'r' && path[1] == 'o' && path[2] == 'm' && path[3] == ':') path += 4;
    while (*path == '/') path++;

    /* Fast path: exact same SDAT already active in this slot (0 mallocs, 0 SD reads) */
    aud_lock();
    if (g_audio.sdats[slot].loaded && strcmp(g_audio.sdats[slot].path, path) == 0) {
        g_audio.cur_sdat = (int)slot;
        aud_unlock();
        return 1u;
    }
    aud_unlock();

    int fid = nds_fnt_find_file_id(env, path);
    uint32_t fo = 0, fl = 0;
    if (fid < 0 || !rom_fid_bounds(env, (uint32_t)fid, &fo, &fl) || fl < 64) return 0;

    /* Pin the 16.3 MiB main sound_data_bgm.sdat once in its own dedicated Vita USER_RW
     * memblock outside newlib heap! Prevents 16 MiB malloc fragmentation/OOM when switching
     * back from field stage SDATs to boss fights (Octo Diablo) or Dairon City, and makes
     * every subsequent switch instant (0 ms, 0 SD I/O)! */
    if (strcmp(path, "sound/sound_data_bgm.sdat") == 0) {
        if (!s_bgm_sdat_buf) {
            uint32_t alloc_sz = (fl + 4095u) & ~4095u;
            SceUID uid = sceKernelAllocMemBlock("psz_bgm_sdat", SCE_KERNEL_MEMBLOCK_TYPE_USER_RW, alloc_sz, NULL);
            if (uid >= 0) {
                void *base = NULL;
                if (sceKernelGetMemBlockBase(uid, &base) >= 0 && base) {
                    vita_rom_read(env, fo, base, fl);
                    s_bgm_sdat_uid = uid;
                    s_bgm_sdat_buf = (uint8_t *)base;
                    s_bgm_sdat_len = fl;
                } else {
                    sceKernelFreeMemBlock(uid);
                }
            }
        }
        if (s_bgm_sdat_buf && s_bgm_sdat_len == fl) {
            aud_lock();
            int ok = psz_audio_load_sdat_mem((int)slot, path, s_bgm_sdat_buf, fl, 0);
            aud_unlock();
            return ok ? 1u : 0u;
        }
    }

    uint8_t *buf = (uint8_t *)malloc(fl);
    if (!buf) {
        /* Fallback: stop all players/voices on this slot and free its old SDAT first */
        aud_lock();
        psz_audio_stop_handle(0xFFFFFFE0u | (slot & 7u), 0);
        for (int v = 0; v < PSZ_AUDIO_MAX_VOICES; v++) {
            if (g_audio.voices[v].active && g_audio.voices[v].sdat_slot == (int)slot) {
                g_audio.voices[v].active = 0;
                g_audio.voices[v].wave = NULL;
            }
        }
        psz_audio_free_sdat(&g_audio.sdats[slot]);
        aud_unlock();
        buf = (uint8_t *)malloc(fl);
        if (!buf) return 0;
    }
    vita_rom_read(env, fo, buf, fl);
    aud_lock();
    int ok = psz_audio_load_sdat_mem((int)slot, path, buf, fl, 1);
    aud_unlock();
    if (!ok) free(buf);
    return ok ? 1u : 0u;
}
void w2c_env_psz_host_snd_select_sdat(struct w2c_env *e, u32 s) { (void)e; aud_lock(); if (s < PSZ_AUDIO_MAX_SDATS) g_audio.cur_sdat = (int)s; aud_unlock(); }
u32  w2c_env_psz_host_snd_play_seq(struct w2c_env *e, u32 h, u32 n) { (void)e; aud_lock(); int r = psz_audio_start_seq(h, n); aud_unlock(); return (u32)r; }
u32  w2c_env_psz_host_snd_play_seqarc(struct w2c_env *e, u32 h, u32 a, u32 i) { (void)e; aud_lock(); int r = psz_audio_start_seqarc(h, a, i); aud_unlock(); return (u32)r; }
u32  w2c_env_psz_host_snd_play_strm(struct w2c_env *e, u32 h, u32 n, u32 p) { (void)e; aud_lock(); int r = psz_audio_start_strm(h, n, p); aud_unlock(); return (u32)r; }
void w2c_env_psz_host_snd_stop(struct w2c_env *e, u32 h, u32 f) { (void)e; aud_lock(); psz_audio_stop_handle(h, (int)f); aud_unlock(); }
void w2c_env_psz_host_snd_stop_all(struct w2c_env *e, u32 f) { (void)e; aud_lock(); psz_audio_stop_all((int)f); aud_unlock(); }
void w2c_env_psz_host_snd_set_vol(struct w2c_env *e, u32 h, u32 v, u32 f) { (void)e; aud_lock(); if ((int)f > 0) psz_audio_move_vol(h, (int)v, (int)f); else psz_audio_set_vol(h, (int)v); aud_unlock(); }
void w2c_env_psz_host_snd_set_pan(struct w2c_env *e, u32 h, u32 m, u32 p) { (void)e; aud_lock(); psz_audio_set_pan(h, m, (int)(int32_t)p); aud_unlock(); }
void w2c_env_psz_host_snd_set_master_vol(struct w2c_env *e, u32 v) { (void)e; aud_lock(); int iv = (int)v; if (iv < 0) iv = 0; if (iv > 127) iv = 127; g_audio.master_vol = (float)iv / 127.0f; aud_unlock(); }
u32  w2c_env_psz_host_snd_is_active(struct w2c_env *e, u32 h) { (void)e; aud_lock(); u32 r = (u32)psz_audio_is_active(h); aud_unlock(); return r; }
u32  w2c_env_psz_host_snd_var(struct w2c_env *e, u32 h, u32 v, u32 w, u32 x) {
    (void)e;
    aud_lock();
    u32 r = 0u;
    if (w) psz_audio_write_var(h, (int)v, (int16_t)x);
    else   r = (u32)(int32_t)psz_audio_read_var(h, (int)v);
    aud_unlock();
    return r;
}
u32  w2c_env_psz_host_fps_mode(struct w2c_env *e) { (void)e; return 30u; }

static int vita_audio_thread(SceSize args, void *argp) {
    (void)args; (void)argp;
    /* SCE_AUDIO_OUT_PORT_TYPE_MAIN natively runs at 48000 Hz (matches PSZ_AUDIO_RATE=48000!) */
    int port = sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN, AUDIO_SAMPLES, PSZ_AUDIO_RATE, SCE_AUDIO_OUT_MODE_STEREO);
    if (port < 0) {
        char buf[96];
        snprintf(buf, sizeof(buf), "[audio] sceAudioOutOpenPort failed: 0x%08x\n", (unsigned)port);
        psz_vita_log(buf);
        return 0;
    }
    psz_vita_log("[audio] sceAudioOutOpenPort MAIN 48000Hz stereo OK\n");
    int vols[2] = { SCE_AUDIO_VOLUME_0DB, SCE_AUDIO_VOLUME_0DB };
    sceAudioOutSetVolume(port, SCE_AUDIO_VOLUME_FLAG_L_CH | SCE_AUDIO_VOLUME_FLAG_R_CH, vols);
    int bi = 0;
    while (g_running) {
        uint64_t t0 = sceKernelGetProcessTimeWide();
        aud_lock();
        psz_audio_mix_s16(g_aud_pcm[bi], AUDIO_SAMPLES);
        aud_unlock();
        uint32_t dt = (uint32_t)(sceKernelGetProcessTimeWide() - t0);
        g_aud_mix_us_avg = g_aud_callbacks ? ((g_aud_mix_us_avg * 7u + dt) >> 3) : dt;
        g_aud_callbacks++;
        sceAudioOutOutput(port, g_aud_pcm[bi]);
        bi ^= 1;
    }
    sceAudioOutReleasePort(port);
    return 0;
}

/* ---- ROM Auto-Discovery + Setup Screen ---- */
static int check_rom_path(const char *path, SceUID *fd_out, uint32_t *sz_out, char *err_out, size_t err_cap) {
    SceUID fd = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (fd < 0) return 0;
    uint8_t hdr[0x20];
    int got = sceIoRead(fd, hdr, sizeof(hdr));
    SceOff sz = sceIoLseek(fd, 0, SCE_SEEK_END);
    sceIoLseek(fd, 0, SCE_SEEK_SET);
    if (got < 0x10 || sz < 0x100000) {
        char msg[160];
        snprintf(msg, sizeof(msg), "[rom] Rejected %s: file too small/corrupt (%lld bytes)\n", path, (long long)sz);
        psz_vita_log(msg);
        if (err_out && err_cap) {
            snprintf(err_out, err_cap, "CORRUPT OR TRUNCATED ROM (< 1 MB)");
        }
        sceIoClose(fd);
        return -1;
    }
    if (memcmp(hdr + 0x0c, "C24E", 4) != 0) {
        char code[5];
        for (int i = 0; i < 4; i++) {
            uint8_t c = hdr[0x0c + i];
            code[i] = (c >= 0x20 && c <= 0x7e) ? (char)c : '?';
        }
        code[4] = '\0';
        char msg[160];
        snprintf(msg, sizeof(msg), "[rom] Rejected %s: wrong game code '%s' (need C24E USA)\n", path, code);
        psz_vita_log(msg);
        if (err_out && err_cap) {
            if (strcmp(code, "C24P") == 0) snprintf(err_out, err_cap, "FOUND EUR ROM (C24P) - NEEDS USA (C24E)");
            else if (strcmp(code, "C24J") == 0) snprintf(err_out, err_cap, "FOUND JPN ROM (C24J) - NEEDS USA (C24E)");
            else snprintf(err_out, err_cap, "WRONG ROM CODE (%s) - NEEDS USA (C24E)", code);
        }
        sceIoClose(fd);
        return -1;
    }
    *fd_out = fd;
    *sz_out = (uint32_t)sz;
    return 1;
}

static int find_rom_on_vita(SceUID *fd_out, uint32_t *sz_out, char *found_path, size_t path_cap, char *err_out, size_t err_cap) {
    if (err_out && err_cap) err_out[0] = '\0';
    static const char *kCands[] = {
        "ux0:data/psz/psz-us.nds",
        "ux0:data/psz/Phantasy Star 0 (USA).nds",
        "ux0:data/psz/psz.nds",
        "app0:psz-us.nds"
    };
    for (int i = 0; i < 4; i++) {
        if (check_rom_path(kCands[i], fd_out, sz_out, err_out, err_cap) == 1) {
            snprintf(found_path, path_cap, "%s", kCands[i]);
            return 1;
        }
    }
    SceUID dfd = sceIoDopen(PSZ_DATA_DIR);
    if (dfd >= 0) {
        SceIoDirent ent;
        memset(&ent, 0, sizeof(ent));
        while (sceIoDread(dfd, &ent) > 0) {
            size_t nl = strlen(ent.d_name);
            if (nl > 4 && nds_ci_eq(ent.d_name + nl - 4, ".nds", 4)) {
                char full[512];
                snprintf(full, sizeof(full), "%s/%s", PSZ_DATA_DIR, ent.d_name);
                if (check_rom_path(full, fd_out, sz_out, err_out, err_cap) == 1) {
                    sceIoDclose(dfd);
                    snprintf(found_path, path_cap, "%s", full);
                    return 1;
                }
            }
            memset(&ent, 0, sizeof(ent));
        }
        sceIoDclose(dfd);
    }
    return 0;
}

static void show_status_screen(const char *title, const char *l1, const char *l2, const char *l3, const char *hint) {
    uint32_t slot = g_gxm.back_idx;
    ensure_studio_bg_tex(slot, 0);
    gxm_begin_frame(0.75f, 0.85f, 0.93f, 1.0f);
    gxm_push_2d_quad(&g_gxm.bg_tex[slot], 0, 0, 0, (float)VITA_W, (float)VITA_H,
                     0.0f, 0.0f, 340.0f / 344.0f, 1.0f, 0xffffffffu);
    draw_psz_win(NULL, 140, 120, 680, 290, title);
    fb_fill_rect(NULL, 158, 174, 644, 172, 255, 255, 255, 224);
    fb_draw_rect(NULL, 158, 174, 644, 172, 150, 180, 210, 220);
    if (l1) fb_draw_text(NULL, 176, 198, 2, 20, 36, 62, 255, l1);
    if (l2) fb_draw_text(NULL, 176, 240, 2, 42, 82, 130, 255, l2);
    if (l3) fb_draw_text(NULL, 176, 286, 2, 58, 74, 96, 255, l3);
    if (hint) draw_hint_bar(NULL, hint);
    if (g_pending_shot_tag) {
        const char *tag = g_pending_shot_tag;
        g_pending_shot_tag = NULL;
        gxm_end_frame_ex(1);
        vita_dump_fb_raw_now(tag);
    } else {
        gxm_end_frame();
    }
}

static int boot_psz_from_rom(SceUID rom_fd, uint32_t rom_size) {
    memset(&g_env, 0, sizeof(g_env));
    memset(&g_game_inst, 0, sizeof(g_game_inst));
    g_env.game = &g_game_inst;
    g_env.rom_fd = rom_fd;
    g_env.rom_size = rom_size;
    g_env.cur_keyinput = 0x03ffu;
    g_env.cur_keyxy = 0x2c00u;
    g_env.t0_us = sceKernelGetProcessTimeWide();

    vita_cfg_load();
    vita_save_load();
    wasm_rt_init();
    gx_init();
    gx_set_viewport_mode((int)g_res_scale, (int)g_base_w);
    wasm2c_psz__game_instantiate(&g_game_inst, &g_env);
    wasm_rt_memory_t *m = w2c_psz__game_memory(&g_game_inst);

    uint8_t hdr[0x170];
    vita_rom_read(&g_env, 0u, hdr, sizeof(hdr));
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
    vita_rom_read(&g_env, g_env.fnt_off, g_fnt_buf, g_env.fnt_sz);
    vita_rom_read(&g_env, g_env.fat_off, g_fat_buf, g_env.fat_sz);

    /* BLZ-decompress ARM9 into arena 0 */
    u32 a0_ptr = w2c_psz__game_psz_port_arena_ptr(&g_game_inst, 0);
    u32 a0_rsz = w2c_psz__game_psz_port_arena_rom_size(&g_game_inst, 0);
    u32 a0_tsz = w2c_psz__game_psz_port_arena_total_size(&g_game_inst, 0);
    memset(m->data + a0_ptr, 0, a0_tsz);
    uint8_t *raw_arm9 = (uint8_t *)malloc(arm9_size);
    if (!raw_arm9) return -4;
    vita_rom_read(&g_env, arm9_off, raw_arm9, arm9_size);
    uint32_t comp_end = 0;
    for (uint32_t k = 0x20; k + 0x20 < arm9_size && k < 0x4000; k += 4) {
        if (rd32(raw_arm9, k) == 0xdec00621u) { comp_end = rd32(raw_arm9, k - 0x10); break; }
    }
    size_t dec_len = arm9_size;
    uint8_t *dec_arm9 = raw_arm9;
    if (comp_end > arm9_ram) {
        size_t clen = ((comp_end - arm9_ram) <= arm9_size) ? (size_t)(comp_end - arm9_ram) : (size_t)arm9_size;
        dec_arm9 = blz_decompress(raw_arm9, clen, &dec_len);
    }
    if (!dec_arm9 || dec_len < a0_rsz || a0_rsz > a0_tsz) {
        if (dec_arm9 && dec_arm9 != raw_arm9) free(dec_arm9);
        free(raw_arm9);
        return -5;
    }
    memcpy(m->data + a0_ptr, dec_arm9, a0_rsz);
    if (dec_arm9 != raw_arm9) free(dec_arm9);
    free(raw_arm9);
    w2c_psz__game_psz_port_set_arena_meta(&g_game_inst, 0u, a0_rsz, a0_tsz - a0_rsz, 0u, 0u);

    /* BLZ-decompress all 32 overlays -> arenas 1..32 */
    uint8_t ov_tbl[32 * 32];
    if (num_ov > 32) num_ov = 32;
    vita_rom_read(&g_env, ov9_off, ov_tbl, num_ov * 32u);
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
        uint8_t *raw_ov = (uint8_t *)malloc(raw_len);
        if (!raw_ov) return -8;
        vita_rom_read(&g_env, fo, raw_ov, raw_len);
        if (flags & 0x01000000u) {
            uint32_t csz = flags & 0x00ffffffu;
            size_t dlen = 0;
            uint8_t *dec = blz_decompress(raw_ov, csz <= raw_len ? csz : raw_len, &dlen);
            if (!dec || dlen < rsz) { if (dec) free(dec); free(raw_ov); return -9; }
            memcpy(m->data + ptr, dec, rsz);
            free(dec);
        } else {
            memcpy(m->data + ptr, raw_ov, rsz <= raw_len ? rsz : raw_len);
        }
        free(raw_ov);
        w2c_psz__game_psz_port_set_arena_meta(&g_game_inst, oid + 1u, rsz, bsz, ctor_s, ctor_e);
    }

    m->data[DS_IO_BASE + 0x304 + 0] = 0x0f;
    m->data[DS_IO_BASE + 0x304 + 1] = 0x82;
    m->data[DS_KEYINPUT_ADDR + 0] = 0xff;
    m->data[DS_KEYINPUT_ADDR + 1] = 0x03;
    m->data[DS_KEYXY_ADDR + 0] = 0x00;
    m->data[DS_KEYXY_ADDR + 1] = 0x2c;

    w2c_psz__game_psz_port_apply_relocs(&g_game_inst);
    g_arm9_ptr = w2c_psz__game_psz_port_arena_ptr(&g_game_inst, 0);
    /* Seed DS hardware entropy (SysWork RTC/MAC/VBlank + Timer0 + VCOUNT) BEFORE psz_boot_init
     * so initial global RNG (FUN_020c1450) and every field run (FUN_02078158) randomize cleanly! */
    if (!g_autotest_active) {
        psz_ds_update_entropy(m->data, (uint64_t)time(NULL), sceKernelGetProcessTimeWide(), 0u, 1);
    }
    psz_vita_log("[vita] Relocations applied; booting Phantasy Star Zero...\n");
    w2c_psz__game_psz_port_set_camera_opts(&g_game_inst, (u32)g_cam_auto_follow, (u32)g_cam_rstick_sens);
    w2c_psz__game_psz_port_set_control_opts(&g_game_inst, (u32)(!g_swap_xo), (u32)g_live_menu_walk);
    if (g_dev_mode) {
        w2c_psz__game_psz_port_set_dev_opts(&g_game_inst, (u32)g_dev_exp_mult, (u32)g_dev_god_mode, (u32)g_dev_inf_pp);
    }
    u32 ok = w2c_psz__game_psz_boot_init(&g_game_inst);
    return (ok == 1u) ? 1 : -10;
}

int main(int argc, char *argv[]) {
    (void)argc; (void)argv;
    scePowerSetArmClockFrequency(444);
    scePowerSetBusClockFrequency(222);
    scePowerSetGpuClockFrequency(222);
    scePowerSetGpuXbarClockFrequency(166);
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
    sceCtrlSetSamplingModeExt(SCE_CTRL_MODE_ANALOG_WIDE);
    sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT, SCE_TOUCH_SAMPLING_STATE_START);
    sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK, SCE_TOUCH_SAMPLING_STATE_START);
    sceIoMkdir("ux0:data", 0777);
    sceIoMkdir(PSZ_DATA_DIR, 0777);
    {
        SceUID afd = sceIoOpen("ux0:data/psz/vita_autotest.txt", SCE_O_RDONLY, 0);
        if (afd >= 0) {
            sceIoClose(afd);
            g_autotest_active = 1;
            psz_vita_log("[autotest] Enabled via ux0:data/psz/vita_autotest.txt\n");
        }
        SceUID dfd = sceIoOpen("ux0:data/psz/dev.flag", SCE_O_RDONLY, 0);
        if (dfd >= 0) {
            sceIoClose(dfd);
            g_dev_mode = 1;
            psz_vita_log("[dev] Local dev tools enabled via ux0:data/psz/dev.flag\n");
        }
    }

    /* Initialize hardware SceGxm 960x544 3D + 2D GPU renderer */
    int gxm_rc = vita_gxm_init(k_font5x7);
    if (gxm_rc < 0) {
        char buf[96];
        snprintf(buf, sizeof(buf), "[ERROR] vita_gxm_init failed: %d\n", gxm_rc);
        psz_vita_log(buf);
        sceKernelExitProcess(1);
    }
    psz_vita_log("[gxm] Hardware SceGxm 960x544 3D+2D renderer initialized OK\n");

    SceUID rom_fd = -1;
    uint32_t rom_size = 0;
    char rom_path[512] = "";
    char rom_err[128] = "";
    while (!find_rom_on_vita(&rom_fd, &rom_size, rom_path, sizeof(rom_path), rom_err, sizeof(rom_err))) {
        show_status_screen("PHANTASY STAR ZERO - BYO ROM REQUIRED",
                           "COPY PHANTASY STAR 0 (USA).NDS TO:",
                           "UX0:DATA/PSZ/PSZ-US.NDS",
                           rom_err[0] ? rom_err : "REQUIRES USA RETAIL DUMP (GAME CODE C24E)",
                           "X: RETRY SCAN     O: EXIT TO LIVEAREA");
        SceCtrlData pad;
        memset(&pad, 0, sizeof(pad));
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if (pad.buttons & SCE_CTRL_CIRCLE) sceKernelExitProcess(0);
        if (pad.buttons & SCE_CTRL_CROSS) sceKernelDelayThread(250000);
    }

    show_status_screen("PHANTASY STAR ZERO - LOADING",
                       "DECOMPRESSING ARM9 + 32 OVERLAYS...",
                       rom_path,
                       "SINGLE-SCREEN PS VITA EDITION v0.10.0",
                       "PLEASE WAIT...");

    g_aud_mtx = sceKernelCreateMutex("psz_aud_mtx", 0, 0, NULL);
    int boot_rc = boot_psz_from_rom(rom_fd, rom_size);
    if (boot_rc != 1) {
        char err[64];
        snprintf(err, sizeof(err), "BOOT FAILED (ERROR CODE %d)", boot_rc);
        psz_vita_log(err);
        for (int i = 0; i < 240; i++) {
            show_status_screen("BOOT ERROR", err, rom_path, "CHECK UX0:DATA/PSZ/PSZ_VITA.LOG", "O: EXIT");
            SceCtrlData pad;
            sceCtrlPeekBufferPositive(0, &pad, 1);
            if (pad.buttons & SCE_CTRL_CIRCLE) break;
        }
        sceKernelExitProcess(2);
    }

    /* Start 44.1 kHz stereo audio synthesizer thread at elevated priority (0x40) pinned to CPU core 1 */
    g_aud_thread = sceKernelCreateThread("psz_audio", vita_audio_thread, 0x40, 0x20000, 0, SCE_KERNEL_CPU_MASK_USER_1, NULL);
    if (g_aud_thread >= 0) sceKernelStartThread(g_aud_thread, 0, NULL);

    while (g_running) {
        uint64_t tf0 = sceKernelGetProcessTimeWide();
        g_gx_us_frame = 0;
        g_pres_us_frame = 0;
        g_env.vblank_pumped_this_frame = 0;
        u32 cont = w2c_psz__game_psz_boot_frame(&g_game_inst);
        if (!g_env.vblank_pumped_this_frame) {
            poll_vita_input(&g_env);
            present_vita_frame(&g_env);
        }
        if (!g_autotest_active && w2c_psz__game_psz_port_consume_options_request(&g_game_inst) != 0u) {
            g_vita_in_game_opt = 1;
            g_vita_opt_cur = 0;
        }
        uint32_t tot = (uint32_t)(sceKernelGetProcessTimeWide() - tf0);
        uint32_t non_game = g_gx_us_frame + g_pres_us_frame;
        uint32_t gmu = (tot > non_game) ? (tot - non_game) : 0u;
        g_game_us_avg = g_game_us_avg ? ((g_game_us_avg * 7u + gmu) >> 3) : gmu;
        g_gx_us_avg   = g_gx_us_avg   ? ((g_gx_us_avg * 7u + g_gx_us_frame) >> 3) : g_gx_us_frame;
        if (!cont) break;
    }

    g_running = 0;
    vita_save_flush();
    if (g_aud_thread >= 0) sceKernelWaitThreadEnd(g_aud_thread, NULL, NULL);
    if (rom_fd >= 0) sceIoClose(rom_fd);
    vita_gxm_shutdown();
    sceKernelExitProcess(0);
    return 0;
}
