/* Native Apple Silicon (arm64) macOS SDL2 host for Phantasy Star Zero.
 *
 * Executes the 13,600-function decompiled C game natively as compiled arm64
 * machine code (via wasm32 ILP32 -> wasm2c -> Apple Clang -O2 -arch arm64).
 * Loads retail game data directly from a user-supplied .nds ROM (--rom, zero
 * BIOS / zero pre-extraction needed!) or an extracted folder (--rom-dir),
 * patches all internal data/vtable pointers, and renders both Nintendo DS
 * screens (256x192 Top + 256x192 Bottom) in a native SDL2 window with vertical
 * or side-by-side layout (press F2 to toggle) and keyboard + gamepad + touch.
 */
#ifdef _WIN32
#define SDL_MAIN_HANDLED
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <direct.h>
#include <io.h>
#define strcasecmp _stricmp
#define psz_mkdir(p) _mkdir(p)
#define psz_unlink(p) _unlink(p)
#elif defined(__APPLE__)
#include <copyfile.h>
#include <execinfo.h>
#include <mach-o/dyld.h>
#include <mach/mach_time.h>
#include <signal.h>
#include <unistd.h>
#define psz_mkdir(p) mkdir((p), 0755)
#define psz_unlink(p) unlink(p)
#else
#include <execinfo.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#define psz_mkdir(p) mkdir((p), 0755)
#define psz_unlink(p) unlink(p)
#endif
#include <SDL.h>
#ifdef main
#undef main
#endif
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define GX_MAX_SCALE 6
#define PSZ_GX_RUNTIME_HW
#include "wasm-rt.h"
#include "psz_game.h"
#include "psz_gx3d.h"
#include "psz_gpu_3d.h"
#include "psz_audio.h"
#include "psz_setup_ui.h"
#include "psz_frontend_ui.h"
#include "psz_rom_icons.h"
#include "psz_story.h"
#include "psz_field_map.h"
#include "host_mac_dialog.h"
#include "psz_net_ws.h"
#include "rl_achievements.h"

#define PSZ_EXIT_NO_ROM     10
#define PSZ_EXIT_WRONG_ROM  11
#define PSZ_EXIT_BAD_ROM    12

static FILE *g_log_fp = NULL;

static void host_log_open(const char *log_path) {
    if (!log_path || !log_path[0]) return;
    g_log_fp = fopen(log_path, "w");
    if (g_log_fp) setvbuf(g_log_fp, NULL, _IOLBF, 0);
}

static void host_log_close(void) {
    if (g_log_fp) { fclose(g_log_fp); g_log_fp = NULL; }
}

#define HOST_LOG(...) do { \
    fprintf(stderr, __VA_ARGS__); \
    if (g_log_fp) fprintf(g_log_fp, __VA_ARGS__); \
} while (0)

#ifndef _WIN32
static void psz_sigalrm_handler(int sig) {
    void *bt[32];
    int n = backtrace(bt, 32);
    fprintf(stderr, "\n=== TIMEOUT (SIGALRM %d) — likely DS hardware spinloop ===\n", sig);
    backtrace_symbols_fd(bt, n, 2);
    fprintf(stderr, "=========================================================\n");
    _exit(124);
}
#endif

void psz_log_call_indirect_fail(unsigned int idx, unsigned int table_size) {
    HOST_LOG("\n[CALL_INDIRECT FAIL] idx=%u (0x%08x) table_size=%u\n", idx, idx, table_size);
    fflush(stderr);
}

void psz_trap_handler(wasm_rt_trap_t code) {
    HOST_LOG("\n=== WASM_RT TRAP: %s (code=%d) ===\n", wasm_rt_strerror(code), (int)code);
#ifndef _WIN32
    void *bt[32];
    int n = backtrace(bt, 32);
    backtrace_symbols_fd(bt, n, 2);
#endif
    HOST_LOG("====================================\n");
    exit(100 + (int)code);
}

/* DS screen constants */
#define DS_W 256
#define DS_H 192
#define WIN_SCALE 2

/* DS hardware memory offsets inside 128 MiB linear memory */
#define DS_IO_BASE       0x04000000u
#define DS_PAL_BASE      0x05000000u
#define DS_VRAM_BASE     0x06000000u
#define DS_OAM_BASE      0x07000000u
#define DS_HEADER_BASE   0x027ffe00u
#define DS_KEYXY_ADDR    0x027fffa8u
#define DS_KEYINPUT_ADDR 0x04000130u

static const char *k_arena_files[33] = {
    "arm9/arm9.bin",
    "arm9_overlays/ov000.bin", "arm9_overlays/ov001.bin", "arm9_overlays/ov002.bin",
    "arm9_overlays/ov003.bin", "arm9_overlays/ov004.bin", "arm9_overlays/ov005.bin",
    "arm9_overlays/ov006.bin", "arm9_overlays/ov007.bin", "arm9_overlays/ov008.bin",
    "arm9_overlays/ov009.bin", "arm9_overlays/ov010.bin", "arm9_overlays/ov011.bin",
    "arm9_overlays/ov012.bin", "arm9_overlays/ov013.bin", "arm9_overlays/ov014.bin",
    "arm9_overlays/ov015.bin", "arm9_overlays/ov016.bin", "arm9_overlays/ov017.bin",
    "arm9_overlays/ov018.bin", "arm9_overlays/ov019.bin", "arm9_overlays/ov020.bin",
    "arm9_overlays/ov021.bin", "arm9_overlays/ov022.bin", "arm9_overlays/ov023.bin",
    "arm9_overlays/ov024.bin", "arm9_overlays/ov025.bin", "arm9_overlays/ov026.bin",
    "arm9_overlays/ov027.bin", "arm9_overlays/ov028.bin", "arm9_overlays/ov029.bin",
    "arm9_overlays/ov030.bin", "arm9_overlays/ov031.bin",
};

struct HostFile {
    int in_use;
    FILE *fp;            /* non-NULL when backed by extracted directory */
    uint32_t rom_start;  /* byte offset inside env->rom_buf when backed by .nds */
    uint32_t size;
    uint32_t pos;
};

/* Global host state (passed as w2c_env*) */
struct w2c_env {
    w2c_psz__game *game;
    SDL_Window *win;
    SDL_Renderer *ren;
    SDL_Texture *tex_eng0; /* Main 3D+2D engine (base_w*res_scale x 192*res_scale) */
    SDL_Texture *tex_eng1; /* Sub 2D engine (256 x 192, opaque for Dual-Screen) */
    SDL_Texture *tex_eng1_alpha; /* Sub 2D engine with transparent backdrop (Single-Screen overlay) */
    SDL_Texture *tex_hud_hp_card;/* Crisp nearest-neighbor 128x58 authentic DS pixel-art top-left HP/PP/PB card */
    int hud_hp_card_ready;       /* 1 once tex_hud_hp_card has captured a live non-blank gameplay frame */
    SDL_Texture *tex_race_art[3]; /* Runtime ROM-loaded official Race group art (0=Human, 1=CAST, 2=Newman) */
    SDL_Texture *tex_class_art;   /* Live cropped official DS Class art (256x112, zero DS text) */
    int race_art_loaded;
    SDL_Texture *tex_act_icons[2]; /* Runtime ROM-loaded original DS 24x24 Action/Technique icons (obs_btlap2a/b) */
    int act_icons_loaded;
    SDL_Texture *tex_menu_icons;   /* Runtime ROM-loaded original DS 16x16 Equip/Item/Badge/Class icons */
    int menu_icons_loaded;
    SDL_Texture *tex_title_logo;   /* Optional user-supplied HD logo.png for Title Screen */
    int title_logo_w, title_logo_h;
    int title_logo_loaded;
    SDL_Texture *tex_prompts[4][8]; /* CC0 PlayStation/Xbox/Switch/Keyboard button prompt icons */
    SDL_GameController *pad;
    SDL_AudioDeviceID audio_dev;
    int screen_mode;      /* PSZ_LAYOUT_SINGLE (default), DUAL_VERT, DUAL_HORIZ */
    int aspect_mode;      /* PSZ_ASPECT_FIT (default), 4_3, 16_10, 16_9, 21_9 */
    int active_base_w;    /* Active 1x Eng0 width (256..448) */
    int active_eng0_scale;/* Active tex_eng0 scale (may be >= 2 during GS 8 shops for crisp text) */
    int active_eng0_crisp;/* 1 when tex_eng0 was created with nearest filtering (GS 8) */
    int hud_prompts;      /* 1 = draw Single-Screen native CC0 button prompt HUD in gameplay */
    int single_swap;
    int last_fe_gs;
    int last_fe_page_id;
    int last_fe_hud_id;      /* 0 = Normal Single-Screen, 1 = Start Menu, 2..18 = Submenus */
    int pso_info_page;       /* 0..3 Start Menu Info Panel page (cycled with L/R) */
    int opt_cursor;          /* 0..8 Desktop GS 10 Options cursor */
    int opt_exit_frames;     /* Pulse DS B to exit GS 10 back to Select File */
    int vc_close_frames;     /* Pulse DS START to cleanly close Visual Chat (HUD[2]) */
    int last_input_kb;       /* 1 if last gameplay input was keyboard (for AUTO prompt/color switching) */
    int qm_open;             /* 1 when bottom-left PSZ Quick Weapon Menu is open in free-roam */
    int qm_cursor;           /* Selected row index inside Quick Weapon Menu */
    int qm_r2_was_down;      /* Rising-edge latch for Gamepad R2/RT Quick Menu toggle */
    PszQuickWeaponState qm_state;
    PszFriendsState friends; /* Persistent Friend Code, Friend Roster, & Direct Join UI state */
    int friends_scan_active; /* 1 while background /ws/scan?mode=friends is connected in GS 4 lstate 0 */
    int controller_style; /* PSZ_CTRL_AUTO / PLAYSTATION / XBOX / SWITCH / KEYBOARD / POSITIONAL */
    int confirm_south;    /* 1 = Western Standard (South = Confirm & Interact), 0 = Japanese/Nintendo (East) */
    int confirm_south_set;/* 1 if user/settings explicitly chose confirm_south */
    int live_menu_walk;   /* 1 = PSO/PSU-style analog walk while navigating open menus with D-Pad */
    int cam_auto_follow;  /* 1 = classic auto-follow behind movement, 0 = manual/free camera */
    int cam_rstick_sens;  /* right-stick camera orbit sensitivity % (50..200, default 100) */
    int skip_intro;       /* 1 = auto-skip GS 14 boot logos straight to Title Screen */
    int skip_intro_done;  /* 1 once GS 14 has exited so skip_intro never fires again */
    int setup_complete;   /* 1 once user has confirmed First-Boot Setup */
    int fullscreen;
    int res_scale;        /* 1..6 internal 3D resolution scale (default 2 = HD, #85) */
    int fps_mode;         /* 30 (classic DS) or 60 (interpolated 60 FPS at 1.0x speed) */
    int fps60_slow_streak;    /* Consecutive VBlanks exceeding 60Hz budget (#100) */
    int fps60_backoff_frames; /* Temporary midpoint backoff on slow iGPUs so we hold 30 FPS instead of 10 FPS */
    int show_fps;         /* 1 = show live FPS counter pill overlay (#106) */
    uint64_t fps_win_t0;  /* Performance counter timestamp at start of FPS window */
    uint32_t fps_win_frames;
    uint32_t fps_tenths;  /* Measured FPS * 10 */
    int gpu_backend;      /* PSZ_GPU_AUTO / D3D11 / D3D12 / VULKAN / OPENGL / METAL / SOFTWARE */
    int font_mode;        /* 0 = Classic DS NFTR, 1 = Clean Sans-Serif (OCR / MORT) (#87) */
    int audio_muted;      /* 0 = sound on, 1 = muted */
    int audio_vol_pct;    /* 0..100 user volume percentage */
    int debug_hotkeys;
    int save_loaded_reported;
    SDL_Rect rect_top;    /* Last rendered Top-screen rect in window/renderer coords */
    SDL_Rect rect_bot;    /* Last rendered Bottom-screen rect (used for exact touch hit-test) */
    uint32_t arm9_arena_ptr; /* WASM linear offset of 0x02000000 (g_arm9_mem) */
    uint32_t active_ov0_ptr; /* WASM linear offset of active Slot-0 overlay (0x0211e640) */
    uint32_t fb_top[DS_W * DS_H];
    uint32_t fb_bot[DS_W * DS_H];
    uint32_t fb_eng0_hd[GX_MAX_W * GX_MAX_H];
    uint32_t fb_2d_front[DS_W * DS_H];
    char data_dir[1024];
    char settings_path[1024];
    char rom_path[1024];
    char extracted_dir[1024];
    uint8_t *rom_buf;
    size_t rom_size;
    uint32_t fnt_off, fnt_sz;
    uint32_t fat_off, fat_sz;
    int running;
    int headless_frames;
    int save_frame_num;
    char save_frame_path[256];
    int auto_start_frame; /* >0: press START for 4 frames starting here */
    int auto_a_frame;     /* >0: press A for 4 frames starting here */
    struct { int frame; uint16_t mask; int dur; } seq[512];
    int seq_count;
    uint64_t frame_count;
    uint64_t t0_ns;
    uint64_t last_vblank_ns;
    int vblank_pumped_this_frame;
    int resume_suppress_frames; /* Brief input suppression after closing modal Port Menu */
#ifdef _WIN32
    LARGE_INTEGER qpc_freq;
#elif defined(__APPLE__)
    mach_timebase_info_data_t tb;
#endif
    /* Touch state */
    uint16_t touch_x, touch_y, touch_down;
    uint8_t touch_latched; /* keep quick single-frame clicks visible to FUN_020bc150 */
    /* Open host file handles (extracted-dir fallback) + stateless ROM cursor */
    struct HostFile files[64];
    uint32_t rom_seek_pos;
    /* Deduplicated stub log */
    char logged_stubs[256][48];
    int logged_stub_count;
    /* Story-testing convenience toggles (--debug: F3/3 1-Hit, F4/4 3x Turbo, F5/5 Clear Wave) */
    int dbg_one_hit;
    int dbg_turbo;
    int dbg_kill_wave;
    int dbg_play_credits;
    /* Automated headless verification mode (--verify=..., --save-path=...) */
    char save_path[1024];
    int save_pri_loaded;
    int save_ext_loaded;
    uint8_t save_pri_buf[0x10000];
    uint8_t save_ext_buf[0x20000];
    int verify_mode;
    int verify_fps60;
    uint16_t verify_keys;
    int verify_rc;
    uint32_t chaos_seed;
    uint32_t chaos_frames;
};

static uint64_t now_ns(struct w2c_env *env) {
#ifdef _WIN32
    LARGE_INTEGER cnt;
    QueryPerformanceCounter(&cnt);
    return (uint64_t)((double)cnt.QuadPart * 1000000000.0 / (double)env->qpc_freq.QuadPart);
#elif defined(__APPLE__)
    uint64_t t = mach_absolute_time();
    return (t * env->tb.numer) / env->tb.denom;
#else
    (void)env;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
#endif
}

static uint64_t ds_ticks(struct w2c_env *env) {
    /* In headless --verify mode, synthesize deterministic 60Hz DS ticks per frame
     * (523,656 / 60 = 8,728 ticks/frame) so timers/fades run cleanly at 1000+ FPS. */
    if (env->verify_mode != 0) {
        return env->frame_count * 8728ULL;
    }
    /* DS OS_GetTick runs at 33,513,982 / 64 = 523,655.97 Hz */
    uint64_t elapsed_ns = now_ns(env) - env->t0_ns;
    return (elapsed_ns * 523656ULL) / 1000000000ULL;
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

/* ---- Direct Nintendo DS .nds ROM BLZ Decompressor & NitroFS FNT/FAT ---- */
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

/* Resolve a NitroFS path (e.g. "sprite/logo/bgm_logo_sega.NCGR") inside env->rom_buf -> file_id or -1 */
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

/* Find LCDC VRAM address backing BG Extended Palette (eng=0 Main, eng=1 Sub) */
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

/* Find LCDC VRAM address backing OBJ Extended Palette (eng=0 Main, eng=1 Sub) */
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

/* Composite one Nintendo DS 2D engine screen (eng=0 Main, eng=1 Sub) */
static inline uint32_t composite_3d_over_bg(uint32_t px3, uint32_t bg, int premul) {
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
                if (eng == 0 && bg == 0 && (dispcnt & 8u)) { /* BG0 is 3D GX layer! */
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
                                if ((out[idx] >> 24) == 0u) {
                                    out[idx] = composite_3d_over_bg(px3, 0xff000000u, premul);
                                } else {
                                    out[idx] = composite_3d_over_bg(px3, out[idx], premul);
                                }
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
}

static void render_ds_screen_ex(const uint8_t *mem, int eng, uint32_t *out, uint32_t max_white_evy) {
    render_ds_screen_layers(mem, eng, out, 0x0fu, 1, 1, max_white_evy);
}

static void render_ds_screen(const uint8_t *mem, int eng, uint32_t *out) {
    render_ds_screen_ex(mem, eng, out, 16u);
}

/* Render Sub 2D engine (eng=1) with transparent backdrop (alpha=0 on untouched pixels)
 * for MelonMix-style Single-Screen transparent menu/title overlay (zero Picture-in-Picture). */
static void render_ds_sub_transparent(const uint8_t *mem, uint32_t *out) {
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
    if ((mb_mode == 1 || mb_mode == 2) && evy > 0) {
        for (int i = 0; i < DS_W * DS_H; i++) {
            uint32_t p = out[i];
            if ((p >> 24) == 0u) continue;
            uint32_t r = (p >> 16) & 0xffu, g = (p >> 8) & 0xffu, b = p & 0xffu;
            if (mb_mode == 1) { r += ((255u - r) * evy) >> 4; g += ((255u - g) * evy) >> 4; b += ((255u - b) * evy) >> 4; }
            else { r -= (r * evy) >> 4; g -= (g * evy) >> 4; b -= (b * evy) >> 4; }
            out[i] = (p & 0xff000000u) | (r << 16) | (g << 8) | b;
        }
    }
}

static int read_live_gamestate(const uint8_t *ram, size_t mem_sz, uint32_t arm9_base) {
    if (!ram || !arm9_base) return -1;
    uint32_t ptr_off = arm9_base + (0x02101df8u - 0x02000000u);
    if ((size_t)ptr_off + 4u > mem_sz) return -1;
    uint32_t gsm = rd32(ram, ptr_off);
    if (gsm < 0x10000u || (size_t)gsm + 16u > mem_sz) return -1;
    return (int)rd32(ram, gsm + 12u);
}

/* Draw sleek Single-Screen Native Action Palette HUD with CC0 Switch/Xbox/PS/KB textures (zero PIP!). */
static void draw_single_screen_hud(struct w2c_env *env, SDL_Rect r_main, uint16_t keyinput) {
    if (!env->ren || !env->hud_prompts) return;
    int plat = psz_resolve_prompt_platform(env->controller_style, env->pad);
    int r_held = !(keyinput & (1u << 8)); /* active-low DS R */

    int ic = (r_main.h >= 700) ? 32 : 24;
    int margin = (r_main.w >= 800) ? 18 : 10;
    int card_w = ic * 5 + 88;
    int card_h = ic * 2 + 26;
    int x0 = r_main.x + r_main.w - card_w - margin;
    int y0 = r_main.y + r_main.h - card_h - margin;

    SDL_SetRenderDrawBlendMode(env->ren, SDL_BLENDMODE_BLEND);
    SDL_Rect bg = { x0, y0, card_w, card_h };
    SDL_SetRenderDrawColor(env->ren, 10, 17, 32, 185);
    SDL_RenderFillRect(env->ren, &bg);
    SDL_SetRenderDrawColor(env->ren, r_held ? 250 : 56, r_held ? 204 : 189, r_held ? 21 : 248, 210);
    SDL_RenderDrawRect(env->ren, &bg);

    int confirm_ic = env->confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int cancel_ic  = env->confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    const int row1_ic[3] = { confirm_ic, cancel_ic, PSZ_PROMPT_WEST };
    const char *row1_txt[3] = {
        r_held ? "PAL4" : "ATK",
        r_held ? "PAL5" : "DODGE",
        r_held ? "PAL6" : "HEAVY"
    };

    int bx = x0 + 10;
    int by = y0 + 8;
    for (int i = 0; i < 3; i++) {
        psz_draw_prompt_icon(env->ren, env->tex_prompts, plat, row1_ic[i], bx, by, ic);
        psz_ui_draw_text(env->ren, bx + ic + 4, by + (ic - 7) / 2, 1, 232, 240, 250, 255, row1_txt[i]);
        bx += ic + psz_ui_text_width(row1_txt[i], 1) + 14;
    }

    int r2y = by + ic + 8;
    int r2x = x0 + 10;
    const int row2_ic[3] = { PSZ_PROMPT_R, PSZ_PROMPT_START, PSZ_PROMPT_SELECT };
    const char *row2_txt[3] = { r_held ? "BACK" : "FLIP", "MENU", "MAP" };
    for (int i = 0; i < 3; i++) {
        psz_draw_prompt_icon(env->ren, env->tex_prompts, plat, row2_ic[i], r2x, r2y, ic - 4);
        psz_ui_draw_text(env->ren, r2x + (ic - 4) + 4, r2y + (ic - 4 - 7) / 2, 1, 164, 184, 210, 255, row2_txt[i]);
        r2x += (ic - 4) + psz_ui_text_width(row2_txt[i], 1) + 16;
    }
}

static void draw_single_screen_play_status(struct w2c_env *env, SDL_Rect r_main, const PszFrontendUiState *fe) {
    if (!env->ren || !env->hud_prompts || !fe || fe->play_max_hp <= 0) return;
    int margin = (r_main.w >= 800) ? 18 : 10;
    int cw = 232, ch = 76;
    int x0 = r_main.x + margin, y0 = r_main.y + margin;
    const char *pname = "HUNTER";
    const char *pcls = "";
    if (fe->active_slot >= 0 && fe->active_slot < 3 && fe->slots[fe->active_slot].name[0]) {
        pname = fe->slots[fe->active_slot].name;
        pcls = psz_class_name_safe(fe->slots[fe->active_slot].class_id);
    }
    int hp = fe->play_hp < 0 ? 0 : (fe->play_hp > fe->play_max_hp ? fe->play_max_hp : fe->play_hp);
    int pp = fe->play_pp < 0 ? 0 : (fe->play_pp > fe->play_max_pp ? fe->play_max_pp : fe->play_pp);
    int hp_w = (fe->play_max_hp > 0) ? (116 * hp) / fe->play_max_hp : 116;
    int pp_w = (fe->play_max_pp > 0) ? (116 * pp) / fe->play_max_pp : 116;
    int low_hp = (fe->play_max_hp > 0 && hp * 4 <= fe->play_max_hp);

    SDL_SetRenderDrawBlendMode(env->ren, SDL_BLENDMODE_BLEND);
    SDL_Rect bg = { x0, y0, cw, ch };
    SDL_SetRenderDrawColor(env->ren, 10, 17, 32, 196);
    SDL_RenderFillRect(env->ren, &bg);
    SDL_SetRenderDrawColor(env->ren, 96, 165, 250, 200);
    SDL_RenderDrawRect(env->ren, &bg);

    char hdr[64], num[32], foot[64];
    snprintf(hdr, sizeof(hdr), "%s %s", pname, pcls);
    psz_ui_draw_text(env->ren, x0 + 9, y0 + 8, 1, 238, 246, 255, 255, hdr);
    snprintf(num, sizeof(num), "Lv%d", fe->play_lv);
    psz_ui_draw_text(env->ren, x0 + cw - 9 - psz_ui_text_width(num, 1), y0 + 8, 1, 251, 191, 36, 255, num);

    psz_ui_draw_text(env->ren, x0 + 9, y0 + 24, 1, 147, 197, 253, 255, "HP");
    SDL_Rect htr = { x0 + 30, y0 + 24, 116, 8 };
    SDL_SetRenderDrawColor(env->ren, 15, 23, 42, 230);
    SDL_RenderFillRect(env->ren, &htr);
    SDL_Rect hfl = { x0 + 30, y0 + 24, hp_w, 8 };
    SDL_SetRenderDrawColor(env->ren, low_hp ? 239 : 52, low_hp ? 68 : 211, low_hp ? 68 : 153, 255);
    SDL_RenderFillRect(env->ren, &hfl);
    snprintf(num, sizeof(num), "%d/%d", hp, fe->play_max_hp);
    psz_ui_draw_text(env->ren, x0 + cw - 9 - psz_ui_text_width(num, 1), y0 + 24, 1, 226, 232, 240, 255, num);

    psz_ui_draw_text(env->ren, x0 + 9, y0 + 39, 1, 147, 197, 253, 255, "PP");
    SDL_Rect ptr = { x0 + 30, y0 + 39, 116, 8 };
    SDL_SetRenderDrawColor(env->ren, 15, 23, 42, 230);
    SDL_RenderFillRect(env->ren, &ptr);
    SDL_Rect pfl = { x0 + 30, y0 + 39, pp_w, 8 };
    SDL_SetRenderDrawColor(env->ren, 56, 189, 248, 255);
    SDL_RenderFillRect(env->ren, &pfl);
    snprintf(num, sizeof(num), "%d/%d", pp, fe->play_max_pp);
    psz_ui_draw_text(env->ren, x0 + cw - 9 - psz_ui_text_width(num, 1), y0 + 39, 1, 226, 232, 240, 255, num);

    snprintf(foot, sizeof(foot), "PB %d%%   %d MST", fe->play_pb < 0 ? 0 : (fe->play_pb > 100 ? 100 : fe->play_pb), fe->play_meseta);
    psz_ui_draw_text(env->ren, x0 + 9, y0 + 57, 1, 186, 230, 253, 255, foot);
}

static void draw_single_screen_vn_prompts(struct w2c_env *env, SDL_Rect r_main) {
    if (!env->ren) return;
    int plat = psz_resolve_prompt_platform(env->controller_style, env->pad);
    int ic = 20, margin = (r_main.w >= 800) ? 16 : 10;
    int cw = 136, ch = 30;
    int x0 = r_main.x + r_main.w - cw - margin, y0 = r_main.y + margin;
    SDL_SetRenderDrawBlendMode(env->ren, SDL_BLENDMODE_BLEND);
    SDL_Rect bg = { x0, y0, cw, ch };
    SDL_SetRenderDrawColor(env->ren, 10, 17, 32, 192);
    SDL_RenderFillRect(env->ren, &bg);
    SDL_SetRenderDrawColor(env->ren, 96, 165, 250, 200);
    SDL_RenderDrawRect(env->ren, &bg);
    psz_draw_prompt_icon(env->ren, env->tex_prompts, plat, PSZ_PROMPT_NORTH, x0 + 8, y0 + 5, ic);
    psz_ui_draw_text(env->ren, x0 + 32, y0 + 11, 1, 226, 241, 255, 255, "SKIP");
    psz_draw_prompt_icon(env->ren, env->tex_prompts, plat, PSZ_PROMPT_WEST, x0 + 74, y0 + 5, ic);
    psz_ui_draw_text(env->ren, x0 + 98, y0 + 11, 1, 226, 241, 255, 255, "LOG");
}

/* Composite Main Engine (eng 0) at native HD 3D scale (base_w*S x 192*S, where base_w is
 * 256 for 4:3, 308 for 16:10, 342 for 16:9, 448 for 21:9, or dynamic Fit-to-Device width). */
static PszShopUiState g_mac_shop_ui;
static PszOffice g_office;
static uint32_t       g_mac_shop_bg_3d[GX_MAX_W * GX_MAX_H];
static int            g_mac_shop_bg_w = 0, g_mac_shop_bg_h = 0;
static int            g_mac_cur_gs = -1;

static void render_ds_eng0_hd(const uint8_t *mem, uint32_t *out_hd,
                              uint32_t *tmp_behind, uint32_t *tmp_front,
                              int scale, int base_w, int scene_mode, int skip_oam_title_logo) {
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

    /* Controlled Single-Screen 3D Scenes (Title clouds & Select/Create Character 3D Studio):
     * Full-bleed widescreen backdrop + pure HD 3D layer (+ Main Engine OAM title logo on GS 0). */
    if (scene_mode == PSZ_SCENE_TITLE || scene_mode == PSZ_SCENE_STUDIO_3D) {
        int starry = (scene_mode == PSZ_SCENE_TITLE) ? 1 : 0;
        /* Cap blinding white fade in Character Studio so transitions feel crisp & instant */
        int cover_title = (starry && has_3d && x_off > 0) ? 1 : 0;
        int title_src_w = DS_W * scale;
        int title_src_h = (hd_h * 90) / 100;
        uint32_t use_evy = evy;
        if (scene_mode == PSZ_SCENE_STUDIO_3D && mb_mode == 1 && use_evy > 4u) use_evy = 4u;
        int premul = g_gx.fb_premul;
        if (starry && !skip_oam_title_logo) {
            /* Render Sub Engine (eng=1) OAM-only: authentic Phantasy Star Zero title logo sprites.
             * The DS OAM tiles around "PHANTASY STAR Ø" carry baked-in dark-blue sky rectangles
             * outside the logo's solid black letter outlines; flood-fill from transparent/edge
             * pixels stopping at the black outline (and discarding the tiny floating bg stars
             * outside the logo band) so ONLY the razor-sharp logo floats over the HD 3D cosmos! */
            render_ds_screen_layers(mem, 1, tmp_front, 0x00u, 1, 0, 16u);
            static uint8_t logo_bg[DS_W * DS_H];
            static uint16_t lq[DS_W * DS_H];
            int qh = 0, qt = 0;
            memset(logo_bg, 0, sizeof(logo_bg));
            for (int y = 0; y < DS_H; y++) {
                for (int x = 0; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    uint32_t p = tmp_front[idx];
                    if ((p >> 24) == 0u) {
                        logo_bg[idx] = 1;
                    } else if (y < 42 || y > 124) {
                        /* Clear stray star/sparkle OAM outside the logo band */
                        logo_bg[idx] = 1;
                        tmp_front[idx] = 0u;
                    }
                }
            }
            /* Seed flood-fill at every opaque logo-band pixel adjacent to transparent/border */
            for (int y = 42; y <= 124; y++) {
                for (int x = 0; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if (logo_bg[idx]) continue;
                    int on_edge = (x == 0 || x == DS_W - 1 || y == 42 || y == 124 ||
                                   logo_bg[idx - 1] || logo_bg[idx + 1] ||
                                   logo_bg[idx - DS_W] || logo_bg[idx + DS_W]);
                    if (!on_edge) continue;
                    uint32_t p = tmp_front[idx];
                    int r = (int)((p >> 16) & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)(p & 0xffu);
                    if (r <= 82 && g <= 86 && b <= 104 && (b - r) < 28) continue; /* solid/AA dark letter outline */
                    logo_bg[idx] = 1;
                    lq[qt++] = (uint16_t)idx;
                }
            }
            while (qh < qt) {
                int idx = (int)lq[qh++];
                int cx = idx & 255, cy = idx >> 8;
                static const int dx4[4] = { -1, 1, 0, 0 };
                static const int dy4[4] = { 0, 0, -1, 1 };
                for (int k = 0; k < 4; k++) {
                    int nx = cx + dx4[k], ny = cy + dy4[k];
                    if (nx < 0 || nx >= DS_W || ny < 42 || ny > 124) continue;
                    int ni = ny * DS_W + nx;
                    if (logo_bg[ni]) continue;
                    uint32_t np = tmp_front[ni];
                    int r = (int)((np >> 16) & 0xffu), g = (int)((np >> 8) & 0xffu), b = (int)(np & 0xffu);
                    if (r <= 82 && g <= 86 && b <= 104 && (b - r) < 28) continue; /* stop at dark letter outline */
                    logo_bg[ni] = 1;
                    lq[qt++] = (uint16_t)ni;
                }
            }
            /* Also clear enclosed dark-blue sky inside closed letter counters (e.g. inside Ø, P, R, A) */
            for (int y = 42; y <= 124; y++) {
                for (int x = 0; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if (logo_bg[idx]) {
                        tmp_front[idx] = 0u;
                    } else {
                        uint32_t p = tmp_front[idx];
                        int r = (int)((p >> 16) & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)(p & 0xffu);
                        /* Deep navy/sky blue inside Ø counter (not icy-white letter fill where r>=130) */
                        if (r < 95 && b > r + 28) {
                            tmp_front[idx] = 0u;
                        }
                    }
                }
            }
        }
        for (int hy = 0; hy < hd_h; hy++) {
            uint32_t *dst = out_hd + hy * hd_w;
            int sy3 = cover_title ? ((hy * title_src_h) / hd_h) : hy;
            const uint32_t *gxr = has_3d ? (g_gx.fb_front + sy3 * hd_w) : NULL;
            /* Position the extracted PSZ logo cleanly near the upper-center over the moon/pillar */
            int oam_y = (hy / scale) + 28;
            const uint32_t *oam_row = (starry && !skip_oam_title_logo && oam_y >= 42 && oam_y <= 124) ? (tmp_front + oam_y * DS_W) : NULL;
            for (int hx = 0; hx < hd_w; hx++) {
                uint32_t bg = psz_studio_bg_pixel(hx, hy, hd_w, hd_h, starry);
                uint32_t p = bg;
                if (gxr) {
                    int sx3 = cover_title ? (x_off + (hx * title_src_w) / hd_w) : hx;
                    p = composite_3d_over_bg(gxr[sx3], bg, premul);
                }
                if (oam_row && hx >= x_off && hx < x_off + DS_W * scale) {
                    int oam_x = (hx - x_off) / scale;
                    uint32_t op = oam_row[oam_x];
                    if ((op >> 24) != 0u) {
                        p = op;
                    }
                }
                if ((mb_mode == 1 || mb_mode == 2) && use_evy > 0u) {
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
                    p = 0xff000000u | (r << 16) | (g << 8) | b;
                }
                dst[hx] = p;
            }
        }
        return;
    }

    /* Unified Seamless Single-Screen City Shop / Facility (GS 8):
     * Separate DS PPU layers (BG3 vs BG0..2 + OAM) on BOTH engines so Shopkeeper+Stall fills full-bleed,
     * Shop Menu cutout floats cleanly in the Center, Item Description floats Bottom-Left, and
     * L/R Stats + Capacity + Rarity card floats cleanly on the Right — zero PiP and zero overlap! */
    if (scene_mode == PSZ_SCENE_FACILITY || scene_mode == PSZ_SCENE_QUEST_COUNTER) {
        static uint32_t tmp_shop_fg[DS_W * DS_H];
        static uint32_t tmp_shop_e0full[DS_W * DS_H];
        static uint8_t  tmp_shop_sky[DS_W * DS_H];
        static uint16_t tmp_shop_q[DS_W * DS_H];
        if (g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0) {
            if (g_mac_shop_bg_w <= 0) render_ds_screen_layers(mem, 1, tmp_front, 0x08u, 0, 1, 4u);
            psz_compose_shop_3d_hd(out_hd, hd_w, hd_h,
                                   g_mac_shop_bg_w > 0 ? g_mac_shop_bg_3d : NULL,
                                   g_mac_shop_bg_w, g_mac_shop_bg_h,
                                   tmp_front, NULL, NULL, 0, 1, 0);
            return;
        }
        render_ds_screen_layers(mem, 1, tmp_front,       0x08u, 0, 1, 4u);
        render_ds_screen_layers(mem, 1, tmp_shop_fg,     0x07u, 1, 0, 4u);
        render_ds_screen_layers(mem, 0, tmp_behind,      0x07u, 1, 0, 4u);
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
                int cx = idx % DS_W, cy = idx / DS_W;
                uint32_t fg = tmp_behind[idx];
                uint32_t p  = tmp_shop_e0full[idx]; /* ARGB */
                int r = (int)((p >> 16) & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)(p & 0xffu);
                int is_dark = (r < 142 && g < 142 && b < 142);
                int is_pill = (cy >= 27 && cy <= 47 && cx >= 6 && cx <= 140 && r >= 220 && (b - r) <= 32);
                if ((fg >> 24) != 0u || is_dark || is_pill) {
                    tmp_shop_sky[idx] = 0;
                    continue;
                }
                static const int dx4[4] = { -1, 1, 0, 0 };
                static const int dy4[4] = { 0, 0, -1, 1 };
                for (int k = 0; k < 4; k++) {
                    int nx = cx + dx4[k], ny = cy + dy4[k];
                    if (nx < 0 || nx >= DS_W || ny < 26 || ny > 170) continue;
                    int ni = ny * DS_W + nx;
                    if (tmp_shop_sky[ni]) continue;
                    if ((tmp_behind[ni] >> 24) != 0u) continue;
                    uint32_t np = tmp_shop_e0full[ni];
                    int nr = (int)((np >> 16) & 0xffu), ng = (int)((np >> 8) & 0xffu), nb = (int)(np & 0xffu);
                    if (nr < 142 && ng < 142 && nb < 142) continue;
                    if (ny >= 27 && ny <= 47 && nx >= 6 && nx <= 140 && nr >= 220 && (nb - nr) <= 32) continue;
                    tmp_shop_sky[ni] = 1;
                    tmp_shop_q[qt++] = (uint16_t)ni;
                }
            }
            for (int y = 171; y < DS_H; y++) {
                for (int x = 0; x < DS_W; x++) {
                    int idx = y * DS_W + x;
                    if ((tmp_behind[idx] >> 24) != 0u) continue;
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
                    if ((tmp_behind[idx] >> 24) != 0u) continue;
                    uint32_t p = tmp_shop_e0full[idx];
                    int r = (int)((p >> 16) & 0xffu), g = (int)((p >> 8) & 0xffu), b = (int)(p & 0xffu);
                    if (r >= 175 && g >= 195 && b >= 215) tmp_shop_sky[idx] = 1;
                }
            }
            for (int i = 0; i < DS_W * DS_H; i++) {
                tmp_behind[i] = tmp_shop_sky[i] ? 0u : tmp_shop_e0full[i];
            }
        }

        psz_compose_shop_3d_hd(out_hd, hd_w, hd_h,
                               g_mac_shop_bg_w > 0 ? g_mac_shop_bg_3d : NULL,
                               g_mac_shop_bg_w, g_mac_shop_bg_h,
                               tmp_front, tmp_behind, tmp_shop_fg,
                               scene_mode == PSZ_SCENE_QUEST_COUNTER, 0, 0);
        return;
    }

    /* Controlled Single-Screen Race/Class Artwork Showcase & Name Input (GS9 p0 / p2):
     * Capture Engine 0 into tmp_behind (for live cropped Class art), and fill the full widescreen
     * canvas with Mock 1's seamless cyber-cyan digital studio backdrop (zero white sidebars!). */
    if (scene_mode == PSZ_SCENE_STUDIO_ART) {
        render_ds_screen_ex(mem, 0, tmp_behind, 4u);
        for (int hy = 0; hy < hd_h; hy++) {
            uint32_t *dst = out_hd + hy * hd_w;
            for (int hx = 0; hx < hd_w; hx++) {
                dst[hx] = psz_studio_bg_pixel(hx, hy, hd_w, hd_h, 0);
            }
        }
        return;
    }

    if (!has_3d) {
        render_ds_screen(mem, 0, tmp_behind);
        if (x_off > 0) {
            for (int hy = 0; hy < hd_h; hy++) {
                int sy = hy / scale;
                uint32_t *dst = out_hd + hy * hd_w;
                uint32_t col_l = (scene_mode == PSZ_SCENE_SPLASH) ? 0xffffffffu : tmp_behind[sy * DS_W + 0];
                uint32_t col_r = (scene_mode == PSZ_SCENE_SPLASH) ? 0xffffffffu : tmp_behind[sy * DS_W + (DS_W - 1)];
                if (psz_is_ds_magenta_key(col_l)) col_l = (scene_mode == PSZ_SCENE_SPLASH) ? 0xffffffffu : 0xff0a1020u;
                if (psz_is_ds_magenta_key(col_r)) col_r = (scene_mode == PSZ_SCENE_SPLASH) ? 0xffffffffu : 0xff0a1020u;
                if (scene_mode == PSZ_SCENE_SPLASH && (mb_mode == 1 || mb_mode == 2) && evy > 0u) {
                    uint32_t r = 255u, g = 255u, b = 255u;
                    if (mb_mode == 2) { r -= (r * evy) >> 4; g -= (g * evy) >> 4; b -= (b * evy) >> 4; }
                    col_l = col_r = 0xff000000u | (r << 16) | (g << 8) | b;
                }
                for (int hx = 0; hx < x_off; hx++) dst[hx] = col_l;
                for (int hx = x_off + DS_W * scale; hx < hd_w; hx++) dst[hx] = col_r;
            }
        }
        for (int sy = 0; sy < DS_H; sy++) {
            for (int sx = 0; sx < DS_W; sx++) {
                uint32_t px = tmp_behind[sy * DS_W + sx];
                if (scene_mode == PSZ_SCENE_SPLASH && psz_is_ds_magenta_key(px)) px = 0xffffffffu;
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
    for (int i = 0; i < DS_W * DS_H; i++) {
        tmp_behind[i] = backdrop;
        tmp_front[i] = 0u;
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
            uint32_t *dst2d = seen_3d ? tmp_front : tmp_behind;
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
            render_ds_oam_prio(mem, 0, dispcnt, prio, seen_3d ? tmp_front : tmp_behind);
        }
    }

    /* Left & right widescreen 3D wings (when x_off > 0): composite 3D over clean non-magenta wing backdrop */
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
                    uint32_t edge = tmp_behind[sy * DS_W + (side == 0 ? 0 : (DS_W - 1))];
                    wbg = psz_is_ds_magenta_key(edge) ? 0xff141c2au : edge;
                }
                for (int hx = x0; hx < x1; hx++) {
                    dst[hx] = composite_3d_over_bg(gxr[hx], wbg, premul);
                }
            }
        }
    }

    for (int sy = 0; sy < DS_H; sy++) {
        const uint32_t *fg_row = tmp_front + sy * DS_W;
        const uint32_t *bg_row = tmp_behind + sy * DS_W;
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
                        row[dx] = composite_3d_over_bg(gxr[dx], bg, premul);
                    }
                }
            }
        }
    }

    if ((mb_mode == 1 || mb_mode == 2) && evy > 0) {
        int npix = hd_w * hd_h;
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
            out_hd[i] = 0xff000000u | (r << 16) | (g << 8) | b;
        }
    } else if (g_mac_cur_gs == 1 && has_3d) {
        memcpy(g_mac_shop_bg_3d, out_hd, (size_t)(hd_w * hd_h) * sizeof(uint32_t));
        g_mac_shop_bg_w = hd_w;
        g_mac_shop_bg_h = hd_h;
    }
}

static int env_compute_base_w(const struct w2c_env *env) {
    if (env->screen_mode != PSZ_LAYOUT_SINGLE) return DS_W;
    switch (env->aspect_mode) {
    case PSZ_ASPECT_4_3:   return DS_W;
    case PSZ_ASPECT_16_10: return GX_WIDE_16_10_W;
    case PSZ_ASPECT_16_9:  return GX_WIDE_W;
    case PSZ_ASPECT_21_9:  return GX_WIDE_21_9_W;
    case PSZ_ASPECT_FIT:
    default: {
        int ww = 0, wh = 0;
        if (env->ren) SDL_GetRendererOutputSize(env->ren, &ww, &wh);
        else if (env->win) SDL_GetWindowSize(env->win, &ww, &wh);
        if (ww > 0 && wh > 0) {
            int bw = (int)((double)DS_H * (double)ww / (double)wh + 0.5);
            return gx_clamp_base_w(bw);
        }
        return GX_WIDE_W; /* Default 16:9 when headless / before window creation */
    }
    }
}

static void recreate_eng0_texture_ex(struct w2c_env *env, int eff_scale, int crisp) {
    if (!env->ren) return;
    if (env->tex_eng0) {
        SDL_DestroyTexture(env->tex_eng0);
        env->tex_eng0 = NULL;
    }
    int s = (eff_scale >= 1 && eff_scale <= GX_MAX_SCALE) ? eff_scale : 1;
    int bw = env_compute_base_w(env);
    env->active_base_w = bw;
    env->active_eng0_scale = s;
    env->active_eng0_crisp = crisp ? 1 : 0;
    int tw = bw * s;
    int th = DS_H * s;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, crisp ? "0" : "1");
    env->tex_eng0 = SDL_CreateTexture(env->ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, tw, th);
}

static void recreate_eng0_texture(struct w2c_env *env) {
    int s = (env->res_scale >= 1 && env->res_scale <= GX_MAX_SCALE) ? env->res_scale : 1;
    int crisp = (env->screen_mode == PSZ_LAYOUT_SINGLE && env->last_fe_gs == 8) ? 1 : 0;
    if (crisp && s < 2) s = 2;
    recreate_eng0_texture_ex(env, s, crisp);
}

static void env_apply_controller_auto_default(struct w2c_env *env) {
    if (!env || !env->pad) return;
    int plat = psz_resolve_prompt_platform(env->controller_style, env->pad);
    const char *cname = SDL_GameControllerName(env->pad);
    const char *pname = (plat == PSZ_PROMPT_PLAT_PS) ? "PlayStation"
                      : (plat == PSZ_PROMPT_PLAT_SWITCH ? "Switch/SFC"
                      : (plat == PSZ_PROMPT_PLAT_XBOX ? "Xbox"
                      : (plat == PSZ_PROMPT_PLAT_POS ? "Positional" : "Keyboard")));
#if SDL_VERSION_ATLEAST(2, 0, 12)
    HOST_LOG("[host] Controller active: \"%s\" (sdl_type=%d) -> %s\n",
             cname ? cname : "(unnamed)", (int)SDL_GameControllerGetType(env->pad), pname);
#else
    HOST_LOG("[host] Controller active: \"%s\" -> %s\n", cname ? cname : "(unnamed)", pname);
#endif
    env->last_input_kb = 0;
    if (env->confirm_south_set) return;
    if (plat == PSZ_PROMPT_PLAT_SWITCH) {
        env->confirm_south = 0; /* Switch: East (A) confirms, South (B) cancels in menus */
    } else if (plat == PSZ_PROMPT_PLAT_XBOX || plat == PSZ_PROMPT_PLAT_PS) {
        env->confirm_south = 1; /* Xbox/PS: South (A / Cross) confirms by default in menus */
    }
}

static int host_refresh_quick_weapons(struct w2c_env *env) {
    if (!env || !env->game) return 0;
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    if (!m || !m->data) return 0;
    u32 qp = w2c_psz__game_psz_port_query_quick_weapons(env->game);
    if (!qp || (size_t)qp + sizeof(PszQuickWeaponState) > m->size) return 0;
    memcpy(&env->qm_state, m->data + qp, sizeof(PszQuickWeaponState));
    if (env->qm_state.count <= 0) {
        env->qm_cursor = 0;
    } else {
        if (env->qm_cursor < 0) env->qm_cursor = 0;
        if (env->qm_cursor >= env->qm_state.count) env->qm_cursor = env->qm_state.count - 1;
    }
    return env->qm_state.can_open ? 1 : 0;
}

static void host_open_quick_menu(struct w2c_env *env) {
    if (!env || !env->game) return;
    if (!host_refresh_quick_weapons(env)) return;
    env->qm_open = 1;
    env->qm_cursor = 0; /* Always start at index 0 (first non-equipped weapon) for 1-tap swap! */
    w2c_psz__game_psz_port_play_ui_sfx(env->game, 4u);
}

static void host_close_quick_menu(struct w2c_env *env, int play_sfx) {
    if (!env || !env->qm_open) return;
    env->qm_open = 0;
    env->resume_suppress_frames = 5;
    if (play_sfx && env->game) {
        w2c_psz__game_psz_port_play_ui_sfx(env->game, 1u);
    }
}

static void host_confirm_quick_menu(struct w2c_env *env) {
    if (!env || !env->qm_open || !env->game) return;
    host_refresh_quick_weapons(env);
    if (env->qm_state.count > 0 && env->qm_cursor >= 0 && env->qm_cursor < env->qm_state.count) {
        s32 slot = env->qm_state.entries[env->qm_cursor].bag_slot;
        w2c_psz__game_psz_port_quick_equip_weapon(env->game, (u32)slot);
    } else {
        w2c_psz__game_psz_port_play_ui_sfx(env->game, 5u);
    }
    env->qm_open = 0;
    env->resume_suppress_frames = 6;
}

/* ---- Friend Roster & Direct Friend Party Join helpers (GS 4 Multi-Play Lobby) ---- */
static void host_friends_sfx(struct w2c_env *env, u32 sfx_id) {
    if (env && env->game) w2c_psz__game_psz_port_play_ui_sfx(env->game, sfx_id);
}

static void host_friends_copy_my_code(struct w2c_env *env) {
    if (!env || !env->friends.my_code[0]) return;
    char fmt[20];
    psz_fc_format(env->friends.my_code, fmt);
    SDL_SetClipboardText(fmt);
    psz_friends_set_toast(&env->friends, "FRIEND CODE COPIED TO CLIPBOARD!", 150);
    host_friends_sfx(env, 0u);
}

static void host_friends_paste_clipboard(struct w2c_env *env) {
    if (!env) return;
    char *clip = SDL_GetClipboardText();
    if (!clip) {
        psz_friends_set_toast(&env->friends, "CLIPBOARD IS EMPTY", 120);
        host_friends_sfx(env, 1u);
        return;
    }
    /* Extract up to 12 digits (works even on "JayNeko | 3656-7582-7473"!) */
    int n = 0;
    for (const char *p = clip; *p && n < 12; p++) {
        if (*p >= '0' && *p <= '9') {
            env->friends.input_digits[n++] = *p;
        }
    }
    env->friends.input_digits[n] = '\0';
    env->friends.input_len = n;
    /* If clipboard looks like "Name | 3656-7582-7473", prefill optional nickname if empty */
    if (!env->friends.input_name[0]) {
        const char *bar = strchr(clip, '|');
        if (bar && bar > clip) {
            char tmp[32];
            size_t len = (size_t)(bar - clip);
            if (len >= sizeof(tmp)) len = sizeof(tmp) - 1;
            memcpy(tmp, clip, len);
            tmp[len] = '\0';
            psz_friends_sanitize_label(tmp, env->friends.input_name, sizeof(env->friends.input_name));
        }
    }
    SDL_free(clip);
    if (n == 12) {
        psz_friends_set_toast(&env->friends, "PASTED 12-DIGIT FRIEND CODE!", 120);
        host_friends_sfx(env, 0u);
    } else if (n > 0) {
        psz_friends_set_toast(&env->friends, "PASTED PARTIAL DIGITS (NEED 12)", 120);
        host_friends_sfx(env, 2u);
    } else {
        psz_friends_set_toast(&env->friends, "NO FRIEND CODE FOUND IN CLIPBOARD", 120);
        host_friends_sfx(env, 1u);
    }
}

static void host_friends_open_roster(struct w2c_env *env) {
    if (!env) return;
    env->friends.panel_open = 1;
    env->friends.cursor = 0;
    if (!env->friends_scan_active && env->friends.count > 0) {
        psz_ws_scan_friends();
        env->friends_scan_active = 1;
    }
    host_friends_sfx(env, 0u);
}

static void host_friends_close_roster(struct w2c_env *env, int play_sfx) {
    if (!env) return;
    if (env->friends.panel_open == 2) SDL_StopTextInput();
    env->friends.panel_open = 0;
    if (play_sfx) host_friends_sfx(env, 1u);
}

static void host_friends_commit_add(struct w2c_env *env) {
    if (!env) return;
    int rc = psz_friends_add(&env->friends, env->friends.input_digits, env->friends.input_name);
    if (rc == 1) {
        SDL_StopTextInput();
        env->friends.panel_open = 1;
        if (!env->friends_scan_active) {
            psz_ws_scan_friends();
            env->friends_scan_active = 1;
        }
        psz_friends_set_toast(&env->friends, "FRIEND REGISTERED!", 150);
        host_friends_sfx(env, 0u);
    } else if (rc == 0) {
        psz_friends_set_toast(&env->friends, "ALREADY IN FRIEND ROSTER", 120);
        host_friends_sfx(env, 1u);
    } else if (rc == -2) {
        psz_friends_set_toast(&env->friends, "CANNOT ADD YOUR OWN FRIEND CODE", 120);
        host_friends_sfx(env, 1u);
    } else if (rc == -3) {
        psz_friends_set_toast(&env->friends, "FRIEND ROSTER IS FULL (MAX 32)", 120);
        host_friends_sfx(env, 1u);
    } else {
        psz_friends_set_toast(&env->friends, "ENTER ALL 12 DIGITS FIRST", 120);
        host_friends_sfx(env, 1u);
    }
}

static void host_friends_add_first_peer(struct w2c_env *env) {
    if (!env) return;
    int idx = psz_friends_first_unadded_peer(&env->friends);
    if (idx < 0) return;
    const PszWsPeerMeta *pm = &env->friends.recent_peers[idx];
    int rc = psz_friends_add(&env->friends, pm->fc, pm->name);
    if (rc == 1) {
        char msg[96];
        snprintf(msg, sizeof(msg), "ADDED %s AS FRIEND!", pm->name[0] ? pm->name : "HUNTER");
        psz_friends_set_toast(&env->friends, msg, 150);
        if (env->last_fe_gs == 4 && env->last_fe_page_id == 0 && !env->friends_scan_active) {
            psz_ws_scan_friends();
            env->friends_scan_active = 1;
        }
        host_friends_sfx(env, 0u);
    }
}

static void host_friends_direct_join(struct w2c_env *env, int fi) {
    if (!env || !env->game || fi < 0 || fi >= env->friends.count) return;
    const PszFriendEntry *e = &env->friends.entries[fi];
    if (!e->online || !e->room_id[0]) {
        char msg[96];
        snprintf(msg, sizeof(msg), "%s IS NOT HOSTING RIGHT NOW", e->name[0] ? e->name : "FRIEND");
        psz_friends_set_toast(&env->friends, msg, 120);
        host_friends_sfx(env, 1u);
        return;
    }
    psz_ws_stop_friend_scan();
    env->friends_scan_active = 0;
    psz_ws_arm_direct_join(e->room_id, e->beacon);
    if (env->friends.panel_open == 2) SDL_StopTextInput();
    env->friends.panel_open = 0;
    w2c_psz__game_psz_port_lobby_action(env->game, 3u);
    char msg[96];
    snprintf(msg, sizeof(msg), "JOINING %s'S PARTY...", e->name[0] ? e->name : "FRIEND");
    psz_friends_set_toast(&env->friends, msg, 120);
}

static void save_settings_ini(const struct w2c_env *env);

static void sync_gx_and_textures(struct w2c_env *env) {
    int bw = env_compute_base_w(env);
    env->active_base_w = bw;
    gx_set_viewport_mode(env->res_scale, bw);
    g_gpu.front_dirty = 1;
    g_gpu.vp_cache_valid = 0;
    recreate_eng0_texture(env);
}

static void apply_window_layout(struct w2c_env *env) {
    if (!env->win || env->fullscreen) return;
    if (env->screen_mode == PSZ_LAYOUT_SINGLE) {
        if (env->aspect_mode == PSZ_ASPECT_4_3) {
            SDL_SetWindowSize(env->win, DS_W * 3, DS_H * 3);
        } else if (env->aspect_mode == PSZ_ASPECT_16_10) {
            SDL_SetWindowSize(env->win, 924, 576);
        } else if (env->aspect_mode == PSZ_ASPECT_21_9) {
            SDL_SetWindowSize(env->win, 1260, 540);
        } else if (env->aspect_mode == PSZ_ASPECT_16_9) {
            SDL_SetWindowSize(env->win, 960, 544);
        } else {
            /* Fit to Device: size cleanly to current display aspect ratio */
            SDL_DisplayMode dm;
            if (SDL_GetCurrentDisplayMode(SDL_GetWindowDisplayIndex(env->win), &dm) == 0 && dm.w > 0 && dm.h > 0) {
                int target_h = 544;
                int target_w = (target_h * dm.w) / dm.h;
                if (target_w < 720) target_w = 720;
                if (target_w > 1344) target_w = 1344;
                SDL_SetWindowSize(env->win, target_w, target_h);
            } else {
                SDL_SetWindowSize(env->win, 960, 544);
            }
        }
    } else if (env->screen_mode == PSZ_LAYOUT_DUAL_HORIZ) {
        SDL_SetWindowSize(env->win, DS_W * 2 * WIN_SCALE, DS_H * WIN_SCALE);
    } else {
        SDL_SetWindowSize(env->win, DS_W * WIN_SCALE, DS_H * 2 * WIN_SCALE);
    }
}

static void apply_fullscreen_state(struct w2c_env *env) {
    if (!env->win) return;
    SDL_SetWindowFullscreen(env->win, env->fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
    if (!env->fullscreen) {
        apply_window_layout(env);
    }
    sync_gx_and_textures(env);
}

static void update_window_title(struct w2c_env *env) {
    if (!env->win) return;
    char title[224];
    const char *mute_tag = env->audio_muted ? " [MUTED]" : "";
    const char *mode_tag = (env->screen_mode == PSZ_LAYOUT_SINGLE)
                           ? (env->aspect_mode == PSZ_ASPECT_4_3 ? "Single 4:3"
                             : env->aspect_mode == PSZ_ASPECT_16_10 ? "Single 16:10"
                             : env->aspect_mode == PSZ_ASPECT_16_9 ? "Single 16:9"
                             : env->aspect_mode == PSZ_ASPECT_21_9 ? "Single 21:9"
                             : "Single Fit")
                           : (env->screen_mode == PSZ_LAYOUT_DUAL_HORIZ ? "Dual Side" : "Dual Vert");
    if (!env->debug_hotkeys) {
        snprintf(title, sizeof(title), "Phantasy Star Zero [%s · %dx HD · %d FPS · %s]%s (F1:Setup F2:Layout F8:Aspect Tab:Swap)",
                 mode_tag, env->res_scale, env->fps_mode == 60 ? 60 : 30, psz_gpu_active_tag(), mute_tag);
        SDL_SetWindowTitle(env->win, title);
        return;
    }
    snprintf(title, sizeof(title), "Phantasy Star Zero [%s · %dx · %d FPS · %s]%s (F1:Setup F2:Layout F8:Aspect Tab:Swap F6:Scale F7:FPS M:Mute)%s%s",
             mode_tag, env->res_scale, env->fps_mode == 60 ? 60 : 30, psz_gpu_active_tag(), mute_tag,
             env->dbg_one_hit ? " [1-HIT]" : "", env->dbg_turbo ? " [3x]" : "");
    SDL_SetWindowTitle(env->win, title);
}

/* Fit a source aspect (sw x sh) cleanly centered inside (ww x wh) without stretching. */
static SDL_Rect fit_aspect_rect(int ww, int wh, int sw, int sh) {
    if (ww <= 0 || wh <= 0 || sw <= 0 || sh <= 0) {
        SDL_Rect z = { 0, 0, ww, wh };
        return z;
    }
    int dw = ww;
    int dh = (ww * sh) / sw;
    if (dh > wh) {
        dh = wh;
        dw = (wh * sw) / sh;
    }
    SDL_Rect r = { (ww - dw) / 2, (wh - dh) / 2, dw, dh };
    return r;
}

static void open_ingame_setup_overlay(struct w2c_env *env) {
    if (!env->win || !env->ren) return;
    PszSetupState st;
    memset(&st, 0, sizeof(st));
    st.screen_mode = env->screen_mode;
    st.aspect_mode = env->aspect_mode;
    st.hud_prompts = env->hud_prompts;
    st.controller_style = env->controller_style;
    st.confirm_south = env->confirm_south;
    st.live_menu_walk = env->live_menu_walk;
    st.cam_auto_follow = env->cam_auto_follow;
    st.cam_rstick_sens = env->cam_rstick_sens;
    st.res_scale = env->res_scale;
    st.fps_mode = env->fps_mode;
    st.show_fps = env->show_fps;
    st.gpu_backend = env->gpu_backend;
    st.font_mode = env->font_mode;
    st.skip_intro = env->skip_intro;
    st.rom_ready = 1;
    st.in_game_overlay = 1;
    const char *bn = strrchr(env->rom_path, '/');
    if (!bn) bn = strrchr(env->rom_path, '\\');
    snprintf(st.rom_display, sizeof(st.rom_display), "%s [ACTIVE]",
             (bn && bn[1]) ? (bn + 1) : (env->rom_path[0] ? env->rom_path : "EXTRACTED ROM"));

    int old_mode = env->screen_mode;
    int old_asp = env->aspect_mode;
    int old_scale = env->res_scale;
    int old_gpu = env->gpu_backend;

    int rc = psz_run_setup_screen(env->win, env->ren, env->pad, &st, GX_MAX_SCALE, NULL, NULL, NULL);
    if (rc == 0) {
        env->running = 0;
        return;
    }
    env->screen_mode = st.screen_mode;
    env->aspect_mode = st.aspect_mode;
    env->hud_prompts = st.hud_prompts;
    env->controller_style = st.controller_style;
    env->confirm_south = st.confirm_south;
    env->confirm_south_set = 1;
    env->live_menu_walk = st.live_menu_walk;
    env->cam_auto_follow = st.cam_auto_follow;
    env->cam_rstick_sens = st.cam_rstick_sens;
    if (env->game) {
        w2c_psz__game_psz_port_set_camera_opts(env->game, (u32)env->cam_auto_follow, (u32)env->cam_rstick_sens);
        w2c_psz__game_psz_port_set_control_opts(env->game, (u32)env->confirm_south, (u32)env->live_menu_walk);
    }
    env->res_scale = st.res_scale;
    env->fps_mode = st.fps_mode;
    env->show_fps = st.show_fps;
    env->gpu_backend = st.gpu_backend;
    env->font_mode = st.font_mode;
    env->skip_intro = st.skip_intro;
    env->setup_complete = 1;
    if (env->gpu_backend != old_gpu) {
        int active = psz_gpu_init_backend(env->gpu_backend, 0);
        HOST_LOG("[host] Switched 3D backend (requested=%s) -> active=%s\n",
                 psz_gpu_id_to_ini(env->gpu_backend), psz_gpu_active_tag());
        (void)active;
    }
    if (env->screen_mode != old_mode || env->aspect_mode != old_asp || env->res_scale != old_scale) {
        if (env->screen_mode != old_mode || env->aspect_mode != old_asp) {
            apply_window_layout(env);
        }
        sync_gx_and_textures(env);
    }
    update_window_title(env);
    save_settings_ini(env);

    /* Flush stale SDL events and briefly suppress held exit buttons/sticks so closing
     * the Port Menu never bleeds inputs into gameplay or Start Menu, and reset VBlank
     * pacing so we don't try to catch up elapsed menu time. */
    SDL_PumpEvents();
    SDL_FlushEvents(SDL_FIRSTEVENT, SDL_LASTEVENT);
    env->touch_down = 0;
    env->touch_latched = 0;
    env->last_vblank_ns = 0;
    env->resume_suppress_frames = 12;
    if (env->game) {
        w2c_psz__game_psz_port_set_analog(env->game, 0u, 0u, 0u);
        w2c_psz__game_psz_port_set_extra_btns(env->game, 0u);
    }
}

static void trigger_desktop_option_row(struct w2c_env *env, int row, int dir, int is_accept) {
    if (!env) return;
    switch (row) {
    case 0: { /* Button Prompts */
        static const int k_ctrl_order[6] = {
            PSZ_CTRL_AUTO, PSZ_CTRL_XBOX, PSZ_CTRL_PLAYSTATION,
            PSZ_CTRL_SWITCH, PSZ_CTRL_POSITIONAL, PSZ_CTRL_KEYBOARD
        };
        int idx = 0;
        for (int ci = 0; ci < 6; ci++) {
            if (k_ctrl_order[ci] == env->controller_style) { idx = ci; break; }
        }
        env->controller_style = k_ctrl_order[(idx + dir + 6) % 6];
        if (env->controller_style == PSZ_CTRL_SWITCH) { env->confirm_south = 0; env->confirm_south_set = 1; }
        else if (env->controller_style == PSZ_CTRL_PLAYSTATION || env->controller_style == PSZ_CTRL_XBOX) {
            env->confirm_south = 1; env->confirm_south_set = 1;
        }
        if (env->game) w2c_psz__game_psz_port_set_control_opts(env->game, (u32)env->confirm_south, (u32)env->live_menu_walk);
        save_settings_ini(env);
        break;
    }
    case 1: /* Confirm & Interact Standard */
        env->confirm_south = !env->confirm_south;
        env->confirm_south_set = 1;
        if (env->game) w2c_psz__game_psz_port_set_control_opts(env->game, (u32)env->confirm_south, (u32)env->live_menu_walk);
        save_settings_ini(env);
        break;
    case 2: /* Live Menu Walk (PSO/PSU-style analog walk + D-Pad menu nav) */
        env->live_menu_walk = !env->live_menu_walk;
        if (env->game) w2c_psz__game_psz_port_set_control_opts(env->game, (u32)env->confirm_south, (u32)env->live_menu_walk);
        save_settings_ini(env);
        break;
    case 3: /* Camera Auto-Follow */
        env->cam_auto_follow = !env->cam_auto_follow;
        if (env->game) w2c_psz__game_psz_port_set_camera_opts(env->game, (u32)env->cam_auto_follow, (u32)env->cam_rstick_sens);
        save_settings_ini(env);
        break;
    case 4: { /* Right-Stick Camera Sensitivity */
        static const int k_sens[6] = { 50, 75, 100, 125, 150, 200 };
        int idx = 2;
        for (int si = 0; si < 6; si++) if (k_sens[si] == env->cam_rstick_sens) { idx = si; break; }
        env->cam_rstick_sens = k_sens[(idx + dir + 6) % 6];
        if (env->game) w2c_psz__game_psz_port_set_camera_opts(env->game, (u32)env->cam_auto_follow, (u32)env->cam_rstick_sens);
        save_settings_ini(env);
        break;
    }
    case 5: /* Skip Intro */
        env->skip_intro = !env->skip_intro;
        save_settings_ini(env);
        break;
    case 6: /* 3D Resolution */
        env->res_scale = ((env->res_scale - 1 + dir + GX_MAX_SCALE) % GX_MAX_SCALE) + 1;
        sync_gx_and_textures(env);
        update_window_title(env);
        save_settings_ini(env);
        break;
    case 7: /* Frame Rate */
        env->fps_mode = (env->fps_mode == 60) ? 30 : 60;
        update_window_title(env);
        save_settings_ini(env);
        break;
    case 8: /* FPS Counter (#106) */
        env->show_fps = !env->show_fps;
        save_settings_ini(env);
        break;
    case 9: /* Graphics API */
        env->gpu_backend = psz_gpu_cycle_option(env->gpu_backend, dir);
        psz_gpu_init_backend(env->gpu_backend, 0);
        update_window_title(env);
        save_settings_ini(env);
        break;
    case 10: /* Text Font (#87) */
        env->font_mode = !env->font_mode;
        save_settings_ini(env);
        break;
    case 11: /* Screen Layout */
        env->screen_mode = (env->screen_mode + dir + 3) % 3;
        apply_window_layout(env);
        sync_gx_and_textures(env);
        update_window_title(env);
        save_settings_ini(env);
        break;
    case 12: /* Aspect Ratio */
        env->aspect_mode = (env->aspect_mode + dir + 5) % 5;
        apply_window_layout(env);
        sync_gx_and_textures(env);
        update_window_title(env);
        save_settings_ini(env);
        break;
    case 13: /* Return to Select File */
        if (is_accept) env->opt_exit_frames = 6;
        break;
    default:
        break;
    }
}

static void update_touch_from_mouse(struct w2c_env *env, int mx, int my, uint32_t btns) {
    if (!(btns & SDL_BUTTON_LMASK) || !env->win || !env->ren) {
        env->touch_down = 0;
        return;
    }
    int win_w = 0, win_h = 0, ren_w = 0, ren_h = 0;
    SDL_GetWindowSize(env->win, &win_w, &win_h);
    SDL_GetRendererOutputSize(env->ren, &ren_w, &ren_h);
    if (win_w <= 0 || win_h <= 0 || ren_w <= 0 || ren_h <= 0) { env->touch_down = 0; return; }
    int rx = (mx * ren_w) / win_w;
    int ry = (my * ren_h) / win_h;
    SDL_Rect rb = env->rect_bot;
    if (rb.w > 0 && rb.h > 0 && rx >= rb.x && rx < rb.x + rb.w && ry >= rb.y && ry < rb.y + rb.h) {
        env->touch_down = 1;
        env->touch_x = (uint16_t)(((rx - rb.x) * DS_W) / rb.w);
        env->touch_y = (uint16_t)(((ry - rb.y) * DS_H) / rb.h);
    } else {
        env->touch_down = 0;
    }
}

static int rom_fid_bounds(struct w2c_env *env, uint32_t fid, uint32_t *out_start, uint32_t *out_size);

/* Read a read-only NitroFS file into a newly allocated buffer (ROM FNT/FAT first, extracted_dir fallback) */
static uint8_t *psz_host_read_rom_file(struct w2c_env *env, const char *rel, size_t *out_len) {
    if (out_len) *out_len = 0;
    if (!env || !rel) return NULL;
    if (env->rom_buf) {
        int fid = nds_fnt_find_file_id(env, rel);
        uint32_t fstart = 0, fsize = 0;
        if (fid >= 0 && rom_fid_bounds(env, (uint32_t)fid, &fstart, &fsize) && fsize > 0) {
            uint8_t *buf = (uint8_t *)malloc(fsize);
            if (!buf) return NULL;
            memcpy(buf, env->rom_buf + fstart, fsize);
            if (out_len) *out_len = fsize;
            return buf;
        }
    }
    if (env->extracted_dir[0]) {
        char path[1200];
        snprintf(path, sizeof(path), "%s/data/%s", env->extracted_dir, rel);
        FILE *fp = fopen(path, "rb");
        if (fp) {
            fseek(fp, 0, SEEK_END);
            long sz = ftell(fp);
            fseek(fp, 0, SEEK_SET);
            if (sz > 0) {
                uint8_t *buf = (uint8_t *)malloc((size_t)sz);
                if (buf && fread(buf, 1, (size_t)sz, fp) == (size_t)sz) {
                    fclose(fp);
                    if (out_len) *out_len = (size_t)sz;
                    return buf;
                }
                free(buf);
            }
            fclose(fp);
        }
    }
    return NULL;
}

static uint8_t *psz_host_read_rom_cb(void *ctx, const char *rel, size_t *out_len) {
    return psz_host_read_rom_file((struct w2c_env *)ctx, rel, out_len);
}

/* Dynamically load the 3 official PSZ Race group illustrations (252x116, zero DS text) from the user's ROM */
static void psz_ensure_race_art_textures(struct w2c_env *env) {
    if (!env || !env->ren || env->race_art_loaded) return;
    env->race_art_loaded = 1;
    uint32_t *art[3] = { NULL, NULL, NULL };
    if (!psz_rom_decode_race_art(psz_host_read_rom_cb, env, art)) return;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    for (int r = 0; r < 3; r++) {
        if (!art[r]) continue;
        env->tex_race_art[r] = SDL_CreateTexture(env->ren, SDL_PIXELFORMAT_ARGB8888,
                                                 SDL_TEXTUREACCESS_STATIC, 252, 116);
        if (env->tex_race_art[r]) {
            SDL_SetTextureBlendMode(env->tex_race_art[r], SDL_BLENDMODE_BLEND);
            SDL_UpdateTexture(env->tex_race_art[r], NULL, art[r], 252 * (int)sizeof(uint32_t));
        }
        free(art[r]);
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
}

/* Dynamically decode original DS 24x24 Action & Technique pixel-art icons from the user's ROM */
static void psz_ensure_act_icon_textures(struct w2c_env *env) {
    if (!env || !env->ren || env->act_icons_loaded) return;
    env->act_icons_loaded = 1;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    for (int b = 0; b < 2; b++) {
        int sw = 0, sh = 0;
        uint32_t *rgba = psz_rom_decode_act_icons(psz_host_read_rom_cb, env, b, &sw, &sh);
        if (rgba && sw > 0 && sh > 0) {
            env->tex_act_icons[b] = SDL_CreateTexture(env->ren, SDL_PIXELFORMAT_ARGB8888,
                                                      SDL_TEXTUREACCESS_STATIC, sw, sh);
            if (env->tex_act_icons[b]) {
                SDL_SetTextureBlendMode(env->tex_act_icons[b], SDL_BLENDMODE_BLEND);
                SDL_UpdateTexture(env->tex_act_icons[b], NULL, rgba, sw * (int)sizeof(uint32_t));
            }
        }
        free(rgba);
    }
}

/* Dynamically decode original DS 16x16 Equip / Item / Badge / Star / Class pixel-art icons from the user's ROM */
static void psz_ensure_menu_icon_texture(struct w2c_env *env) {
    if (!env || !env->ren || env->menu_icons_loaded) return;
    env->menu_icons_loaded = 1;
    int sw = 0, sh = 0;
    uint32_t *rgba = psz_rom_decode_menu_icons(psz_host_read_rom_cb, env, &sw, &sh);
    if (rgba && sw > 0 && sh > 0) {
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
        env->tex_menu_icons = SDL_CreateTexture(env->ren, SDL_PIXELFORMAT_ARGB8888,
                                                SDL_TEXTUREACCESS_STATIC, sw, sh);
        if (env->tex_menu_icons) {
            SDL_SetTextureBlendMode(env->tex_menu_icons, SDL_BLENDMODE_BLEND);
            SDL_UpdateTexture(env->tex_menu_icons, NULL, rgba, sw * (int)sizeof(uint32_t));
        }
    }
    free(rgba);
}

/* Load optional user-supplied HD Title Screen logo.png from data dir, app bundle Resources,
 * executable directory, or local assets/ directory. Falls back to ROM-extracted DS logo if absent. */
static void psz_ensure_title_logo_texture(struct w2c_env *env) {
    if (!env || !env->ren || env->title_logo_loaded) return;
    env->title_logo_loaded = 1;
#ifdef __APPLE__
    char cand[6][1024];
    int ncand = 0;
    if (env->data_dir[0]) {
        snprintf(cand[ncand++], sizeof(cand[0]), "%s/logo.png", env->data_dir);
    }
    char *base = SDL_GetBasePath();
    if (base) {
        snprintf(cand[ncand++], sizeof(cand[0]), "%slogo.png", base);
        snprintf(cand[ncand++], sizeof(cand[0]), "%s../Resources/logo.png", base);
        SDL_free(base);
    }
    snprintf(cand[ncand++], sizeof(cand[0]), "logo.png");
    snprintf(cand[ncand++], sizeof(cand[0]), "assets/logo.png");

    for (int i = 0; i < ncand; i++) {
        int w = 0, h = 0;
        uint32_t *px = psz_mac_load_png_argb(cand[i], &w, &h);
        if (px && w > 0 && h > 0) {
            SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "2");
            env->tex_title_logo = SDL_CreateTexture(env->ren, SDL_PIXELFORMAT_ARGB8888,
                                                    SDL_TEXTUREACCESS_STATIC, w, h);
            SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
            if (env->tex_title_logo) {
                SDL_SetTextureBlendMode(env->tex_title_logo, SDL_BLENDMODE_BLEND);
                SDL_UpdateTexture(env->tex_title_logo, NULL, px, w * (int)sizeof(uint32_t));
                env->title_logo_w = w;
                env->title_logo_h = h;
                printf("[host] Loaded HD title logo (%dx%d): %s\n", w, h, cand[i]);
            }
            free(px);
            if (env->tex_title_logo) return;
        }
    }
#endif
}

static void pump_input_and_render(struct w2c_env *env) {
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    uint16_t keyinput = 0x03ffu; /* Active-low DS buttons bits 0..9 */
    uint16_t keyxy = 0x2c00u;    /* NitroSDK PAD_Read shared KEYXY: X=bit10, Y=bit11, Debug=bit13 (active-low), bit15=lid */

    env->dbg_kill_wave = 0;
    env->dbg_play_credits = 0;

    if (env->win) {
        int pressed_this_frame = 0;
        if (env->touch_latched) {
            /* Release a single-frame latched tap on the following frame */
            env->touch_latched = 0;
            if (!(SDL_GetMouseState(NULL, NULL) & SDL_BUTTON_LMASK)) {
                env->touch_down = 0;
            }
        }
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                env->running = 0;
            } else if (ev.type == SDL_WINDOWEVENT &&
                       (ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || ev.window.event == SDL_WINDOWEVENT_RESIZED)) {
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && env->aspect_mode == PSZ_ASPECT_FIT) {
                    int want_bw = env_compute_base_w(env);
                    if (want_bw != env->active_base_w) {
                        sync_gx_and_textures(env);
                    }
                }
            } else if (ev.type == SDL_TEXTINPUT) {
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 4 && env->friends.panel_open == 2) {
                    const char *t = ev.text.text;
                    for (const char *p = t; p && *p; p++) {
                        unsigned char c = (unsigned char)*p;
                        if (env->friends.input_focus == 0) {
                            if (c >= '0' && c <= '9' && env->friends.input_len < 12) {
                                env->friends.input_digits[env->friends.input_len++] = (char)c;
                                env->friends.input_digits[env->friends.input_len] = '\0';
                                host_friends_sfx(env, 2u);
                            }
                        } else {
                            size_t nlen = strlen(env->friends.input_name);
                            if (c >= 32 && c <= 126 && c != '|' && nlen + 1 < sizeof(env->friends.input_name)) {
                                env->friends.input_name[nlen] = (char)c;
                                env->friends.input_name[nlen + 1] = '\0';
                            }
                        }
                    }
                    continue;
                }
            } else if (ev.type == SDL_KEYDOWN) {
                if (env->resume_suppress_frames > 0) continue;
                SDL_Keycode sym = ev.key.keysym.sym;
                SDL_Keymod mod = ev.key.keysym.mod;
                /* Track active keyboard gameplay input for AUTO-DETECT prompts & palette colors */
                if (sym == SDLK_z || sym == SDLK_x || sym == SDLK_a || sym == SDLK_s ||
                    sym == SDLK_q || sym == SDLK_w || sym == SDLK_e || sym == SDLK_c ||
                    sym == SDLK_UP || sym == SDLK_DOWN || sym == SDLK_LEFT || sym == SDLK_RIGHT ||
                    sym == SDLK_RETURN || sym == SDLK_ESCAPE) {
                    env->last_input_kb = 1;
                }
                /* Single-Screen Multi-Play Lobby & Friend Roster (GS 4) */
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap && env->last_fe_gs == 4 && !ev.key.repeat) {
                    if (env->friends.panel_open == 2) {
                        /* Add Friend by Code modal */
                        if (sym == SDLK_v && (mod & (KMOD_GUI | KMOD_CTRL))) {
                            host_friends_paste_clipboard(env);
                            continue;
                        }
                        if (sym == SDLK_TAB) {
                            env->friends.input_focus = 1 - env->friends.input_focus;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (sym == SDLK_BACKSPACE) {
                            if (env->friends.input_focus == 0) {
                                if (env->friends.input_len > 0) {
                                    env->friends.input_digits[--env->friends.input_len] = '\0';
                                    host_friends_sfx(env, 2u);
                                }
                            } else {
                                size_t nlen = strlen(env->friends.input_name);
                                if (nlen > 0) env->friends.input_name[nlen - 1] = '\0';
                            }
                            continue;
                        }
                        if (sym == SDLK_RETURN || sym == SDLK_KP_ENTER) {
                            host_friends_commit_add(env);
                            continue;
                        }
                        if (sym == SDLK_ESCAPE) {
                            SDL_StopTextInput();
                            env->friends.panel_open = 1;
                            host_friends_sfx(env, 1u);
                            continue;
                        }
                        if (env->friends.input_focus == 0) {
                            if (sym == SDLK_UP || sym == SDLK_RIGHT) {
                                env->friends.pad_digit = (env->friends.pad_digit + 1) % 10;
                                host_friends_sfx(env, 2u);
                                continue;
                            }
                            if (sym == SDLK_DOWN || sym == SDLK_LEFT) {
                                env->friends.pad_digit = (env->friends.pad_digit + 9) % 10;
                                host_friends_sfx(env, 2u);
                                continue;
                            }
                            if (sym == SDLK_q) {
                                host_friends_paste_clipboard(env);
                                continue;
                            }
                            if (sym == SDLK_z || sym == SDLK_SPACE) {
                                if (env->friends.input_len < 12) {
                                    env->friends.input_digits[env->friends.input_len++] = (char)('0' + env->friends.pad_digit);
                                    env->friends.input_digits[env->friends.input_len] = '\0';
                                    host_friends_sfx(env, 0u);
                                } else {
                                    host_friends_commit_add(env);
                                }
                                continue;
                            }
                            if (sym == SDLK_s) {
                                if (env->friends.input_len > 0) {
                                    env->friends.input_digits[--env->friends.input_len] = '\0';
                                    host_friends_sfx(env, 2u);
                                }
                                continue;
                            }
                            if (sym == SDLK_x) {
                                SDL_StopTextInput();
                                env->friends.panel_open = 1;
                                host_friends_sfx(env, 1u);
                                continue;
                            }
                        }
                        continue;
                    } else if (env->friends.panel_open == 3) {
                        /* Remove Friend confirmation */
                        if (sym == SDLK_UP || sym == SDLK_DOWN || sym == SDLK_LEFT || sym == SDLK_RIGHT) {
                            env->friends.remove_confirm = 1 - env->friends.remove_confirm;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (sym == SDLK_z || sym == SDLK_RETURN || sym == SDLK_SPACE) {
                            if (env->friends.remove_confirm == 1) {
                                psz_friends_remove(&env->friends, env->friends.remove_idx);
                                psz_friends_set_toast(&env->friends, "FRIEND REMOVED", 120);
                                if (env->friends.cursor > 0) env->friends.cursor--;
                            }
                            env->friends.panel_open = 1;
                            host_friends_sfx(env, 0u);
                            continue;
                        }
                        if (sym == SDLK_x || sym == SDLK_ESCAPE) {
                            env->friends.panel_open = 1;
                            host_friends_sfx(env, 1u);
                            continue;
                        }
                        continue;
                    } else if (env->friends.panel_open == 1) {
                        /* Friend Roster List */
                        int unadded = psz_friends_first_unadded_peer(&env->friends);
                        int extra = 1 + (unadded >= 0 ? 1 : 0);
                        int total = extra + env->friends.count;
                        if (total < 1) total = 1;
                        if (env->friends.cursor >= total) env->friends.cursor = total - 1;
                        if (sym == SDLK_UP) {
                            env->friends.cursor = (env->friends.cursor + total - 1) % total;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (sym == SDLK_DOWN) {
                            env->friends.cursor = (env->friends.cursor + 1) % total;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (sym == SDLK_c || sym == SDLK_q) {
                            host_friends_copy_my_code(env);
                            continue;
                        }
                        if (sym == SDLK_z || sym == SDLK_RETURN || sym == SDLK_SPACE) {
                            if (env->friends.cursor == 0) {
                                env->friends.panel_open = 2;
                                env->friends.input_digits[0] = '\0';
                                env->friends.input_len = 0;
                                env->friends.input_name[0] = '\0';
                                env->friends.input_focus = 0;
                                env->friends.pad_digit = 0;
                                SDL_StartTextInput();
                                host_friends_sfx(env, 0u);
                            } else if (unadded >= 0 && env->friends.cursor == 1) {
                                host_friends_add_first_peer(env);
                            } else {
                                int fi = env->friends.cursor - extra;
                                host_friends_direct_join(env, fi);
                            }
                            continue;
                        }
                        if (sym == SDLK_s || sym == SDLK_BACKSPACE || sym == SDLK_DELETE) {
                            int fi = env->friends.cursor - extra;
                            if (fi >= 0 && fi < env->friends.count) {
                                env->friends.remove_idx = fi;
                                env->friends.remove_confirm = 0;
                                env->friends.panel_open = 3;
                                host_friends_sfx(env, 0u);
                            }
                            continue;
                        }
                        if (sym == SDLK_x || sym == SDLK_ESCAPE) {
                            host_friends_close_roster(env, 1);
                            continue;
                        }
                        continue;
                    } else if (env->last_fe_page_id == 0) {
                        /* GS 4 Main Lobby (3 rows: Form Party, Join Party, Friend Roster) */
                        if (sym == SDLK_UP) {
                            env->friends.lobby_row = (env->friends.lobby_row + 2) % 3;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (sym == SDLK_DOWN) {
                            env->friends.lobby_row = (env->friends.lobby_row + 1) % 3;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if ((sym == SDLK_LEFT || sym == SDLK_RIGHT) && env->friends.lobby_row == 0) {
                            env->friends.host_friends_only = 1 - env->friends.host_friends_only;
                            psz_ws_set_host_privacy(env->friends.host_friends_only);
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (sym == SDLK_c || sym == SDLK_q) {
                            host_friends_copy_my_code(env);
                            continue;
                        }
                        if (sym == SDLK_f || sym == SDLK_s) {
                            host_friends_open_roster(env);
                            continue;
                        }
                        if (sym == SDLK_z || sym == SDLK_RETURN || sym == SDLK_SPACE) {
                            if (env->friends.lobby_row == 0) {
                                psz_ws_stop_friend_scan();
                                env->friends_scan_active = 0;
                                psz_ws_set_host_privacy(env->friends.host_friends_only);
                                if (env->game) w2c_psz__game_psz_port_lobby_action(env->game, 1u);
                            } else if (env->friends.lobby_row == 1) {
                                psz_ws_stop_friend_scan();
                                env->friends_scan_active = 0;
                                if (env->game) w2c_psz__game_psz_port_lobby_action(env->game, 2u);
                            } else {
                                host_friends_open_roster(env);
                            }
                            continue;
                        }
                        if (sym == SDLK_x || sym == SDLK_ESCAPE) {
                            psz_ws_stop_friend_scan();
                            env->friends_scan_active = 0;
                            if (env->game) w2c_psz__game_psz_port_lobby_action(env->game, 4u);
                            continue;
                        }
                    } else if (env->last_fe_page_id == 1 || env->last_fe_page_id == 3 || env->last_fe_page_id == 4) {
                        if (sym == SDLK_c || sym == SDLK_q) {
                            host_friends_copy_my_code(env);
                            continue;
                        }
                        if (sym == SDLK_f || sym == SDLK_s) {
                            host_friends_add_first_peer(env);
                            continue;
                        }
                    }
                }
                /* Single-Screen Visual Chat (HUD[2]): Top (S) / Cancel (X) / ESC closes cleanly */
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 1 && env->last_fe_hud_id == 2 && !ev.key.repeat) {
                    if (sym == SDLK_s || sym == SDLK_x || sym == SDLK_ESCAPE) {
                        env->vc_close_frames = 3;
                        continue;
                    }
                }
                /* Single-Screen Quick Weapon Menu (in free-roam) */
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 1 && env->last_fe_hud_id == 0 && !g_mac_shop_ui.active && !ev.key.repeat) {
                    const uint8_t *kcur = SDL_GetKeyboardState(NULL);
                    int r_plus_top = (sym == SDLK_s && kcur[SDL_SCANCODE_W]);
                    if (env->qm_open) {
                        if (sym == SDLK_UP) {
                            if (env->qm_state.count > 1) {
                                env->qm_cursor = (env->qm_cursor + env->qm_state.count - 1) % env->qm_state.count;
                                if (env->game) w2c_psz__game_psz_port_play_ui_sfx(env->game, 2u);
                            }
                            continue;
                        }
                        if (sym == SDLK_DOWN) {
                            if (env->qm_state.count > 1) {
                                env->qm_cursor = (env->qm_cursor + 1) % env->qm_state.count;
                                if (env->game) w2c_psz__game_psz_port_play_ui_sfx(env->game, 2u);
                            }
                            continue;
                        }
                        if (sym == SDLK_z || sym == SDLK_RETURN || sym == SDLK_SPACE) {
                            host_confirm_quick_menu(env);
                            continue;
                        }
                        if (sym == SDLK_x || sym == SDLK_ESCAPE || sym == SDLK_c || r_plus_top) {
                            host_close_quick_menu(env, 1);
                            continue;
                        }
                    } else if (sym == SDLK_c || r_plus_top) {
                        host_open_quick_menu(env);
                        continue;
                    }
                }
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap && env->last_fe_gs == 10 && !ev.key.repeat) {
                    if (sym == SDLK_UP) { env->opt_cursor = (env->opt_cursor + 13) % 14; continue; }
                    if (sym == SDLK_DOWN) { env->opt_cursor = (env->opt_cursor + 1) % 14; continue; }
                    if (sym == SDLK_LEFT) { trigger_desktop_option_row(env, env->opt_cursor, -1, 0); continue; }
                    if (sym == SDLK_RIGHT) { trigger_desktop_option_row(env, env->opt_cursor, 1, 0); continue; }
                    if (sym == SDLK_z || sym == SDLK_RETURN || sym == SDLK_SPACE) {
                        trigger_desktop_option_row(env, env->opt_cursor, 1, 1); continue;
                    }
                    if (sym == SDLK_x || sym == SDLK_ESCAPE || sym == SDLK_BACKSPACE) {
                        env->opt_exit_frames = 6; continue;
                    }
                }
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 1 && (env->last_fe_hud_id == 1 || env->last_fe_hud_id == 6) && !ev.key.repeat) {
                    if (sym == SDLK_q) { env->pso_info_page = (env->pso_info_page + 3) & 3; }
                    else if (sym == SDLK_w) { env->pso_info_page = (env->pso_info_page + 1) & 3; }
                    else if (env->last_fe_hud_id == 1 && sym == SDLK_s) { open_ingame_setup_overlay(env); break; }
                }
                if (sym == SDLK_F1) {
                    open_ingame_setup_overlay(env);
                    break;
                } else if (sym == SDLK_F2 || (env->debug_hotkeys && sym == SDLK_2)) {
                    env->screen_mode = (env->screen_mode + 1) % 3;
                    apply_window_layout(env);
                    sync_gx_and_textures(env);
                    update_window_title(env);
                    save_settings_ini(env);
                } else if (sym == SDLK_F8 && env->screen_mode == PSZ_LAYOUT_SINGLE) {
                    env->aspect_mode = (env->aspect_mode + 1) % 5;
                    apply_window_layout(env);
                    sync_gx_and_textures(env);
                    update_window_title(env);
                    save_settings_ini(env);
                    HOST_LOG("[host] Aspect ratio -> %s (%dx%d)\n",
                             psz_aspect_label(env->aspect_mode), g_gx.w, g_gx.h);
                } else if (sym == SDLK_TAB && env->screen_mode == PSZ_LAYOUT_SINGLE) {
                    env->single_swap = !env->single_swap;
                } else if (sym == SDLK_F6 || (!env->debug_hotkeys && sym == SDLK_F3)) {
                    env->res_scale = (env->res_scale % GX_MAX_SCALE) + 1;
                    sync_gx_and_textures(env);
                    update_window_title(env);
                    save_settings_ini(env);
                    HOST_LOG("[host] 3D resolution scale -> %dx (%dx%d)\n",
                             env->res_scale, g_gx.w, g_gx.h);
                } else if (sym == SDLK_F7) {
                    env->fps_mode = (env->fps_mode == 60) ? 30 : 60;
                    update_window_title(env);
                    save_settings_ini(env);
                    HOST_LOG("[host] Frame rate mode -> %d FPS\n", env->fps_mode);
                } else if (sym == SDLK_m && (mod & (KMOD_CTRL | KMOD_ALT))) {
                    env->audio_muted = !env->audio_muted;
                    if (env->audio_dev) SDL_LockAudioDevice(env->audio_dev);
                    g_audio.user_muted = env->audio_muted;
                    if (env->audio_dev) SDL_UnlockAudioDevice(env->audio_dev);
                    update_window_title(env);
                    save_settings_ini(env);
                    HOST_LOG("[host] Audio mute -> %s\n", env->audio_muted ? "ON" : "OFF");
                } else if (sym == SDLK_F11 || (sym == SDLK_f && (mod & KMOD_GUI)) || (sym == SDLK_RETURN && (mod & KMOD_ALT))) {
                    env->fullscreen = !env->fullscreen;
                    apply_fullscreen_state(env);
                    save_settings_ini(env);
                } else if (env->debug_hotkeys && (sym == SDLK_F3 || sym == SDLK_3)) {
                    env->dbg_one_hit = !env->dbg_one_hit;
                    if (env->dbg_one_hit) rl_ach_casual("debug");
                    fprintf(stderr, "[DEBUG] 1-Hit Kill mode: %s\n", env->dbg_one_hit ? "ON" : "OFF");
                    update_window_title(env);
                } else if (env->debug_hotkeys && (sym == SDLK_F4 || sym == SDLK_4)) {
                    env->dbg_turbo = !env->dbg_turbo;
                    if (env->dbg_turbo) rl_ach_casual("debug");
                    fprintf(stderr, "[DEBUG] Turbo 3x speed: %s\n", env->dbg_turbo ? "ON" : "OFF");
                    update_window_title(env);
                } else if (env->debug_hotkeys && (sym == SDLK_F5 || sym == SDLK_5)) {
                    env->dbg_kill_wave = 1;
                    rl_ach_casual("debug");
                    fprintf(stderr, "[DEBUG] 5: Kill active wave requested\n");
                } else if (env->debug_hotkeys && (sym == SDLK_F9 || sym == SDLK_9)) {
                    env->dbg_play_credits = 1;
                    rl_ach_casual("debug");
                    fprintf(stderr, "[DEBUG] 9: Replay Ending & Credits requested\n");
                }
            } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                if (env->resume_suppress_frames > 0) continue;
                env->last_input_kb = 0;
                int cb = ev.cbutton.button;
                int ok_btn   = env->confirm_south ? SDL_CONTROLLER_BUTTON_A : SDL_CONTROLLER_BUTTON_B;
                int back_btn = env->confirm_south ? SDL_CONTROLLER_BUTTON_B : SDL_CONTROLLER_BUTTON_A;
                /* Single-Screen Multi-Play Lobby & Friend Roster (GS 4) */
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap && env->last_fe_gs == 4) {
                    if (env->friends.panel_open == 2) {
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_UP || cb == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) {
                            env->friends.pad_digit = (env->friends.pad_digit + 1) % 10;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_DOWN || cb == SDL_CONTROLLER_BUTTON_DPAD_LEFT) {
                            env->friends.pad_digit = (env->friends.pad_digit + 9) % 10;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) {
                            host_friends_paste_clipboard(env);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_Y) {
                            if (env->friends.input_len > 0) {
                                env->friends.input_digits[--env->friends.input_len] = '\0';
                                host_friends_sfx(env, 2u);
                            }
                            continue;
                        }
                        if (cb == ok_btn) {
                            if (env->friends.input_len < 12) {
                                env->friends.input_digits[env->friends.input_len++] = (char)('0' + env->friends.pad_digit);
                                env->friends.input_digits[env->friends.input_len] = '\0';
                                host_friends_sfx(env, 0u);
                            } else {
                                host_friends_commit_add(env);
                            }
                            continue;
                        }
                        if (cb == back_btn) {
                            SDL_StopTextInput();
                            env->friends.panel_open = 1;
                            host_friends_sfx(env, 1u);
                            continue;
                        }
                        continue;
                    } else if (env->friends.panel_open == 3) {
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_UP || cb == SDL_CONTROLLER_BUTTON_DPAD_DOWN ||
                            cb == SDL_CONTROLLER_BUTTON_DPAD_LEFT || cb == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) {
                            env->friends.remove_confirm = 1 - env->friends.remove_confirm;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (cb == ok_btn) {
                            if (env->friends.remove_confirm == 1) {
                                psz_friends_remove(&env->friends, env->friends.remove_idx);
                                psz_friends_set_toast(&env->friends, "FRIEND REMOVED", 120);
                                if (env->friends.cursor > 0) env->friends.cursor--;
                            }
                            env->friends.panel_open = 1;
                            host_friends_sfx(env, 0u);
                            continue;
                        }
                        if (cb == back_btn) {
                            env->friends.panel_open = 1;
                            host_friends_sfx(env, 1u);
                            continue;
                        }
                        continue;
                    } else if (env->friends.panel_open == 1) {
                        int unadded = psz_friends_first_unadded_peer(&env->friends);
                        int extra = 1 + (unadded >= 0 ? 1 : 0);
                        int total = extra + env->friends.count;
                        if (total < 1) total = 1;
                        if (env->friends.cursor >= total) env->friends.cursor = total - 1;
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_UP) {
                            env->friends.cursor = (env->friends.cursor + total - 1) % total;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_DOWN) {
                            env->friends.cursor = (env->friends.cursor + 1) % total;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) {
                            host_friends_copy_my_code(env);
                            continue;
                        }
                        if (cb == ok_btn) {
                            if (env->friends.cursor == 0) {
                                env->friends.panel_open = 2;
                                env->friends.input_digits[0] = '\0';
                                env->friends.input_len = 0;
                                env->friends.input_name[0] = '\0';
                                env->friends.input_focus = 0;
                                env->friends.pad_digit = 0;
                                SDL_StartTextInput();
                                host_friends_sfx(env, 0u);
                            } else if (unadded >= 0 && env->friends.cursor == 1) {
                                host_friends_add_first_peer(env);
                            } else {
                                int fi = env->friends.cursor - extra;
                                host_friends_direct_join(env, fi);
                            }
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_Y) {
                            int fi = env->friends.cursor - extra;
                            if (fi >= 0 && fi < env->friends.count) {
                                env->friends.remove_idx = fi;
                                env->friends.remove_confirm = 0;
                                env->friends.panel_open = 3;
                                host_friends_sfx(env, 0u);
                            }
                            continue;
                        }
                        if (cb == back_btn) {
                            host_friends_close_roster(env, 1);
                            continue;
                        }
                        continue;
                    } else if (env->last_fe_page_id == 0) {
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_UP) {
                            env->friends.lobby_row = (env->friends.lobby_row + 2) % 3;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_DOWN) {
                            env->friends.lobby_row = (env->friends.lobby_row + 1) % 3;
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if ((cb == SDL_CONTROLLER_BUTTON_DPAD_LEFT || cb == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) &&
                            env->friends.lobby_row == 0) {
                            env->friends.host_friends_only = 1 - env->friends.host_friends_only;
                            psz_ws_set_host_privacy(env->friends.host_friends_only);
                            host_friends_sfx(env, 2u);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) {
                            host_friends_copy_my_code(env);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_Y) {
                            host_friends_open_roster(env);
                            continue;
                        }
                        if (cb == ok_btn) {
                            if (env->friends.lobby_row == 0) {
                                psz_ws_stop_friend_scan();
                                env->friends_scan_active = 0;
                                psz_ws_set_host_privacy(env->friends.host_friends_only);
                                if (env->game) w2c_psz__game_psz_port_lobby_action(env->game, 1u);
                            } else if (env->friends.lobby_row == 1) {
                                psz_ws_stop_friend_scan();
                                env->friends_scan_active = 0;
                                if (env->game) w2c_psz__game_psz_port_lobby_action(env->game, 2u);
                            } else {
                                host_friends_open_roster(env);
                            }
                            continue;
                        }
                        if (cb == back_btn) {
                            psz_ws_stop_friend_scan();
                            env->friends_scan_active = 0;
                            if (env->game) w2c_psz__game_psz_port_lobby_action(env->game, 4u);
                            continue;
                        }
                    } else if (env->last_fe_page_id == 1 || env->last_fe_page_id == 3 || env->last_fe_page_id == 4) {
                        if (cb == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) {
                            host_friends_copy_my_code(env);
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_Y) {
                            host_friends_add_first_peer(env);
                            continue;
                        }
                    }
                }
                /* Single-Screen Visual Chat (HUD[2]): Top face button (Y) or Cancel exits cleanly */
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 1 && env->last_fe_hud_id == 2) {
                    if (cb == SDL_CONTROLLER_BUTTON_Y || cb == back_btn) {
                        env->vc_close_frames = 3;
                        continue;
                    }
                }
                /* Single-Screen Quick Weapon Menu (free-roam: R1+Top opens/toggles; D-Pad/OK/Cancel navigates) */
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 1 && env->last_fe_hud_id == 0 && !g_mac_shop_ui.active) {
                    int r_held = (env->pad && SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER));
                    int r_plus_top = (cb == SDL_CONTROLLER_BUTTON_Y && r_held);
                    if (env->qm_open) {
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_UP) {
                            if (env->qm_state.count > 1) {
                                env->qm_cursor = (env->qm_cursor + env->qm_state.count - 1) % env->qm_state.count;
                                if (env->game) w2c_psz__game_psz_port_play_ui_sfx(env->game, 2u);
                            }
                            continue;
                        }
                        if (cb == SDL_CONTROLLER_BUTTON_DPAD_DOWN) {
                            if (env->qm_state.count > 1) {
                                env->qm_cursor = (env->qm_cursor + 1) % env->qm_state.count;
                                if (env->game) w2c_psz__game_psz_port_play_ui_sfx(env->game, 2u);
                            }
                            continue;
                        }
                        if (cb == ok_btn) {
                            host_confirm_quick_menu(env);
                            continue;
                        }
                        if (cb == back_btn || r_plus_top || cb == SDL_CONTROLLER_BUTTON_START) {
                            host_close_quick_menu(env, 1);
                            continue;
                        }
                    } else if (r_plus_top) {
                        host_open_quick_menu(env);
                        continue;
                    }
                }
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap && env->last_fe_gs == 10) {
                    if (cb == SDL_CONTROLLER_BUTTON_DPAD_UP) { env->opt_cursor = (env->opt_cursor + 13) % 14; continue; }
                    if (cb == SDL_CONTROLLER_BUTTON_DPAD_DOWN) { env->opt_cursor = (env->opt_cursor + 1) % 14; continue; }
                    if (cb == SDL_CONTROLLER_BUTTON_DPAD_LEFT) { trigger_desktop_option_row(env, env->opt_cursor, -1, 0); continue; }
                    if (cb == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) { trigger_desktop_option_row(env, env->opt_cursor, 1, 0); continue; }
                    if (cb == ok_btn) { trigger_desktop_option_row(env, env->opt_cursor, 1, 1); continue; }
                    if (cb == back_btn) { env->opt_exit_frames = 6; continue; }
                    if (cb == SDL_CONTROLLER_BUTTON_START || cb == SDL_CONTROLLER_BUTTON_GUIDE) {
                        open_ingame_setup_overlay(env); break;
                    }
                }
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 1 && (env->last_fe_hud_id == 1 || env->last_fe_hud_id == 6)) {
                    if (cb == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) { env->pso_info_page = (env->pso_info_page + 3) & 3; }
                    else if (cb == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) { env->pso_info_page = (env->pso_info_page + 1) & 3; }
                    else if (env->last_fe_hud_id == 1 && cb == SDL_CONTROLLER_BUTTON_Y) { open_ingame_setup_overlay(env); break; }
                }
                if (cb == SDL_CONTROLLER_BUTTON_RIGHTSTICK && env->screen_mode == PSZ_LAYOUT_SINGLE) {
                    env->single_swap = !env->single_swap;
                } else if (cb == SDL_CONTROLLER_BUTTON_GUIDE) {
                    open_ingame_setup_overlay(env);
                    break;
                }
            } else if (ev.type == SDL_CONTROLLERDEVICEADDED && !env->pad) {
                if (SDL_IsGameController(ev.cdevice.which)) {
                    env->pad = SDL_GameControllerOpen(ev.cdevice.which);
                    env_apply_controller_auto_default(env);
                }
            } else if (ev.type == SDL_CONTROLLERDEVICEREMOVED && env->pad) {
                SDL_Joystick *js = SDL_GameControllerGetJoystick(env->pad);
                if (!js || SDL_JoystickInstanceID(js) == ev.cdevice.which) {
                    SDL_GameControllerClose(env->pad);
                    env->pad = NULL;
                }
            } else if (ev.type == SDL_MOUSEWHEEL) {
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
                    env->last_fe_gs == 1 && env->last_fe_hud_id == 0 && !g_mac_shop_ui.active && ev.wheel.y != 0) {
                    if (!env->qm_open) {
                        host_open_quick_menu(env);
                    } else if (env->qm_state.count > 1) {
                        int dir = (ev.wheel.y > 0) ? -1 : 1;
                        env->qm_cursor = (env->qm_cursor + dir + env->qm_state.count) % env->qm_state.count;
                        if (env->game) w2c_psz__game_psz_port_play_ui_sfx(env->game, 2u);
                    }
                }
            } else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                update_touch_from_mouse(env, ev.button.x, ev.button.y, SDL_BUTTON_LMASK);
                if (env->touch_down) pressed_this_frame = 1;
            } else if (ev.type == SDL_MOUSEMOTION) {
                if (!pressed_this_frame) {
                    update_touch_from_mouse(env, ev.motion.x, ev.motion.y, ev.motion.state);
                }
            } else if (ev.type == SDL_MOUSEBUTTONUP && ev.button.button == SDL_BUTTON_LEFT) {
                if (pressed_this_frame) {
                    env->touch_latched = 1;
                } else {
                    env->touch_down = 0;
                }
            }
        }
        const uint8_t *ks = SDL_GetKeyboardState(NULL);
        int in_free_roam = (env->last_fe_gs == 1 && env->last_fe_hud_id <= 0 && !env->single_swap && !g_mac_shop_ui.active);
        if (1) {
            if (in_free_roam) {
                /* Match Action Palette left-to-right [A] [Z] [X] badges: A->Y, Z->B (middle), X->A (right) */
                if (ks[SDL_SCANCODE_X]) keyinput &= ~(1u << 0); /* DS A (Right octagon) */
                if (ks[SDL_SCANCODE_Z]) keyinput &= ~(1u << 1); /* DS B (Middle octagon) */
            } else {
                /* Menus & dialogs: Z = Confirm (DS A), X = Back/Cancel (DS B) */
                if (ks[SDL_SCANCODE_Z]) keyinput &= ~(1u << 0); /* DS A (Confirm) */
                if (ks[SDL_SCANCODE_X]) keyinput &= ~(1u << 1); /* DS B (Cancel) */
            }
            if (ks[SDL_SCANCODE_RSHIFT] || (in_free_roam && (ks[SDL_SCANCODE_M] || ks[SDL_SCANCODE_BACKSPACE]))) {
                keyinput &= ~(1u << 2); /* Select (Live Field Map in gameplay) */
            }
            if (ks[SDL_SCANCODE_RETURN] || ks[SDL_SCANCODE_ESCAPE]) keyinput &= ~(1u << 3); /* Start */
            if (ks[SDL_SCANCODE_W])      keyinput &= ~(1u << 8); /* R (Palette Flip) */
            if (ks[SDL_SCANCODE_Q])      keyinput &= ~(1u << 9); /* L (Lock-On / Camera Recenter) */
            if (ks[SDL_SCANCODE_S])      keyxy    &= ~(1u << 10); /* X */
            if (ks[SDL_SCANCODE_A])      keyxy    &= ~(1u << 11); /* Y */
        }
        if (ks[SDL_SCANCODE_RIGHT])  keyinput &= ~(1u << 4); /* Right */
        if (ks[SDL_SCANCODE_LEFT])   keyinput &= ~(1u << 5); /* Left */
        if (ks[SDL_SCANCODE_UP])     keyinput &= ~(1u << 6); /* Up */
        if (ks[SDL_SCANCODE_DOWN])   keyinput &= ~(1u << 7); /* Down */
        int alx = 0, aly = 0, arx = 0;
        if (env->pad) {
            int btn_south = SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_A);
            int btn_east  = SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_B);
            if (in_free_roam) {
                /* Live gameplay Action Palette is ALWAYS positional diamond:
                 * West -> DS Y, South -> DS B, East -> DS A (Xbox: X, A, B; PS: Sq, X, O; Switch: Y, B, A). */
                if (btn_east)  keyinput &= ~(1u << 0); /* East  -> DS A (Right octagon) */
                if (btn_south) keyinput &= ~(1u << 1); /* South -> DS B (Middle octagon) */
            } else if (env->confirm_south) {
                if (btn_south) keyinput &= ~(1u << 0); /* South (PS X / Xbox A) -> DS A (Confirm) */
                if (btn_east)  keyinput &= ~(1u << 1); /* East  (PS O / Xbox B) -> DS B (Cancel) */
            } else {
                if (btn_east)  keyinput &= ~(1u << 0); /* East  (Nintendo A / JP O) -> DS A (Confirm) */
                if (btn_south) keyinput &= ~(1u << 1); /* South (Nintendo B / JP X) -> DS B (Cancel) */
            }
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_BACK))          keyinput &= ~(1u << 2); /* Select */
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_START))         keyinput &= ~(1u << 3); /* Start */
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT))    keyinput &= ~(1u << 4);
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_DPAD_LEFT))     keyinput &= ~(1u << 5);
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_DPAD_UP))       keyinput &= ~(1u << 6);
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_DPAD_DOWN))     keyinput &= ~(1u << 7);
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER)) keyinput &= ~(1u << 8);
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_LEFTSHOULDER))  keyinput &= ~(1u << 9);
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_Y))             keyxy    &= ~(1u << 10); /* DS X */
            if (SDL_GameControllerGetButton(env->pad, SDL_CONTROLLER_BUTTON_X))             keyxy    &= ~(1u << 11); /* DS Y */
            int lx = (int)SDL_GameControllerGetAxis(env->pad, SDL_CONTROLLER_AXIS_LEFTX) / 258;
            int ly = (int)SDL_GameControllerGetAxis(env->pad, SDL_CONTROLLER_AXIS_LEFTY) / 258;
            int rx = (int)SDL_GameControllerGetAxis(env->pad, SDL_CONTROLLER_AXIS_RIGHTX) / 258;
            int lt_val = (int)SDL_GameControllerGetAxis(env->pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT);
            int rt_val = (int)SDL_GameControllerGetAxis(env->pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT);
            if (lx < -127) lx = -127; else if (lx > 127) lx = 127;
            if (ly < -127) ly = -127; else if (ly > 127) ly = 127;
            if (rx < -127) rx = -127; else if (rx > 127) rx = 127;
            if ((lx * lx + ly * ly) >= 34 * 34 || rx >= 34 || rx <= -34 || lt_val > 12000 || rt_val > 12000) {
                env->last_input_kb = 0;
            }
            /* R2 / RT rising edge toggles Quick Weapon Menu in single-screen free-roam */
            {
                int r2_down = (rt_val > 16000) ? 1 : 0;
                if (r2_down && !env->qm_r2_was_down && env->resume_suppress_frames == 0 &&
                    env->screen_mode == PSZ_LAYOUT_SINGLE && in_free_roam) {
                    if (env->qm_open) host_close_quick_menu(env, 1);
                    else host_open_quick_menu(env);
                }
                env->qm_r2_was_down = r2_down;
            }
            int dpad_held = ((keyinput & 0x00f0u) != 0x00f0u);
            int live_walk_menu = 0;
            if (env->live_menu_walk && !env->single_swap && env->last_fe_gs == 1) {
                int h = env->last_fe_hud_id;
                if (h == 1 || h == 3 || h == 4 || h == 5 || h == 6 ||
                    h == 8 || h == 9 || h == 11 || h == 13 || h == 17) {
                    live_walk_menu = 1;
                }
            }
            if (in_free_roam) {
                if (!dpad_held && (lx * lx + ly * ly) >= 26 * 26) {
                    alx = lx;
                    aly = ly;
                    keyinput &= ~(1u << 6);
                }
                if (rx >= 24 || rx <= -24) arx = rx;
            } else if (live_walk_menu) {
                /* #69 PSO/PSU-style Live Menu Walk: Left Stick walks character, D-Pad navigates menu! */
                if ((lx * lx + ly * ly) >= 26 * 26) {
                    alx = lx;
                    aly = ly;
                }
                if (rx >= 24 || rx <= -24) arx = rx;
            } else if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap && env->last_fe_gs == 10) {
                static uint32_t s_opt_stick_ms = 0;
                uint32_t now_ms = SDL_GetTicks();
                if (now_ms - s_opt_stick_ms > 180) {
                    if (ly < -60) { env->opt_cursor = (env->opt_cursor + 13) % 14; s_opt_stick_ms = now_ms; }
                    else if (ly > 60) { env->opt_cursor = (env->opt_cursor + 1) % 14; s_opt_stick_ms = now_ms; }
                    else if (lx < -60) { trigger_desktop_option_row(env, env->opt_cursor, -1, 0); s_opt_stick_ms = now_ms; }
                    else if (lx > 60) { trigger_desktop_option_row(env, env->opt_cursor, 1, 0); s_opt_stick_ms = now_ms; }
                }
            } else if ((lx * lx + ly * ly) >= 52 * 52) {
                int ax = lx < 0 ? -lx : lx;
                int ay = ly < 0 ? -ly : ly;
                if (ax > ay) {
                    if (lx > 0) keyinput &= ~(1u << 4);
                    else        keyinput &= ~(1u << 5);
                } else {
                    if (ly < 0) keyinput &= ~(1u << 6);
                    else        keyinput &= ~(1u << 7);
                }
            }
        }
        /* Auto-close Quick Weapon Menu if we left free-roam; while open, suppress DS buttons
         * so Confirm/Cancel/D-Pad never swing or dodge, while keeping Live Menu Walk active! */
        if (env->qm_open && (!in_free_roam || env->screen_mode != PSZ_LAYOUT_SINGLE)) {
            env->qm_open = 0;
        }
        if (env->qm_open) {
            keyinput = 0x03ffu;
            keyxy = 0x2c00u;
            if (env->live_menu_walk && (alx * alx + aly * aly) >= 26 * 26) {
                keyinput &= ~(1u << 6); /* Live Menu Walk forward flag with 360-deg analog vector */
            } else {
                alx = 0; aly = 0;
            }
        }
        /* Visual Chat (HUD[2]) clean close pulse via DS START bit */
        if (env->vc_close_frames > 0) {
            env->vc_close_frames--;
            if (env->last_fe_gs == 1 && env->last_fe_hud_id == 2) {
                keyinput &= ~(1u << 3);
            } else {
                env->vc_close_frames = 0;
            }
        }
        /* Custom Desktop Options (GS 10): isolate DS buttons except clean B exit pulse */
        if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap && env->last_fe_gs == 10) {
            keyinput = 0x03ffu;
            keyxy = 0x2c00u;
            if (env->opt_exit_frames > 0) {
                env->opt_exit_frames--;
                keyinput &= ~(1u << 1); /* DS B exits GS 10 back to Select File */
            }
        }
        /* Brief input suppression after returning from modal Port Menu so held A/B/Start never bleeds */
        if (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap &&
            env->last_fe_gs == 4 && (env->last_fe_page_id == 0 || env->friends.panel_open > 0)) {
            /* Host owns GS 4 top-level 3-row Lobby and Friend Roster overlay */
            keyinput = 0x03ffu;
            keyxy = 0x2c00u;
            alx = aly = arx = 0;
            env->touch_down = 0;
            env->touch_latched = 0;
        }
        if (env->resume_suppress_frames > 0) {
            env->resume_suppress_frames--;
            keyinput = 0x03ffu;
            keyxy = 0x2c00u;
            alx = aly = arx = 0;
            env->touch_down = 0;
            env->touch_latched = 0;
        }
        w2c_psz__game_psz_port_set_analog(env->game, (u32)alx, (u32)aly, (u32)arx);
        {
            static int s_last_ctrl_opts = -1;
            int eff_south = (env->verify_mode == 0 && env->confirm_south && env->pad != NULL) ? 1 : 0;
            int eff_lmw   = (env->verify_mode == 0 && env->live_menu_walk) ? 1 : 0;
            int packed = (eff_south << 1) | eff_lmw;
            if (packed != s_last_ctrl_opts) {
                s_last_ctrl_opts = packed;
                w2c_psz__game_psz_port_set_control_opts(env->game, (u32)eff_south, (u32)eff_lmw);
            }
        }
        {
            u32 extra_btns = 0u;
            int free_roam_dodge = (env->resume_suppress_frames == 0 && !env->qm_open && env->last_fe_gs == 1 && env->last_fe_hud_id <= 0 && !env->single_swap && !g_mac_shop_ui.active);
            if (free_roam_dodge) {
                if (ks[SDL_SCANCODE_LSHIFT]) extra_btns |= 1u;
                if (ks[SDL_SCANCODE_E])      extra_btns |= 2u; /* Dedicated PC 'E' Interact / Pickup */
                if (env->pad && SDL_GameControllerGetAxis(env->pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 12000) {
                    extra_btns |= 1u;
                }
            }
            w2c_psz__game_psz_port_set_extra_btns(env->game, extra_btns);
        }
    }

    /* Optional Skip Intro Logos (GS 14 -> Title GS 0) once on startup */
    int fast_skip_intro = 0;
    if (env->skip_intro && !env->skip_intro_done && env->verify_mode == 0) {
        int live_gs = read_live_gamestate(m->data, m->size, env->arm9_arena_ptr);
        if (live_gs == 14) {
            fast_skip_intro = 1;
            env->last_fe_gs = 14;
            if ((env->frame_count % 8u) < 3u) keyinput &= ~((1u << 3) | (1u << 0)); /* Start + A */
        } else if (live_gs >= 0 && env->frame_count > 10u) {
            env->skip_intro_done = 1;
        }
    }

    /* Optional automated headless button presses for testing */
    if (env->auto_start_frame > 0 &&
        env->frame_count >= (uint64_t)env->auto_start_frame &&
        env->frame_count <  (uint64_t)(env->auto_start_frame + 4)) {
        keyinput &= ~(1u << 3); /* Start */
    }
    if (env->auto_a_frame > 0 &&
        env->frame_count >= (uint64_t)env->auto_a_frame &&
        env->frame_count <  (uint64_t)(env->auto_a_frame + 4)) {
        keyinput &= ~(1u << 0); /* A */
    }
    for (int si = 0; si < env->seq_count; si++) {
        int dur = env->seq[si].dur > 0 ? env->seq[si].dur : 4;
        if (env->frame_count >= (uint64_t)env->seq[si].frame &&
            env->frame_count <  (uint64_t)(env->seq[si].frame + dur)) {
            keyinput &= (uint16_t)~(env->seq[si].mask & 0x03ffu);
            keyxy    &= (uint16_t)~(env->seq[si].mask & 0x2c00u);
        }
    }
    if (env->verify_mode != 0 && env->verify_keys != 0) {
        keyinput &= (uint16_t)~(env->verify_keys & 0x03ffu);
        keyxy    &= (uint16_t)~(env->verify_keys & 0x2c00u);
    }

    if (office_input(&g_office, &g_mac_shop_ui,
                     env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap && env->last_fe_gs == 1,
                     ((~keyinput) & 0x03ff) | ((~keyxy) & 0x0c00))) {
        keyinput = 0x03ffu;
        keyxy = 0x2c00u;
        env->touch_down = 0;
    }

    m->data[DS_KEYINPUT_ADDR + 0] = (uint8_t)(keyinput & 0xffu);
    m->data[DS_KEYINPUT_ADDR + 1] = (uint8_t)(keyinput >> 8);
    m->data[DS_KEYXY_ADDR + 0]    = (uint8_t)(keyxy & 0xffu);
    m->data[DS_KEYXY_ADDR + 1]    = (uint8_t)(keyxy >> 8);

    int skip_present = fast_skip_intro || (env->dbg_turbo && ((env->frame_count % 3u) != 0u));
    if (!skip_present && (env->tex_eng0 || (env->save_frame_num > 0 && env->frame_count + 1 == (uint64_t)env->save_frame_num))) {
        uint32_t powcnt = rd32(m->data, DS_IO_BASE + 0x304u);
        int swap_lcd = (powcnt >> 15) & 1;
        int sc = (env->res_scale >= 1 && env->res_scale <= GX_MAX_SCALE) ? env->res_scale : 1;

        if (env->tex_eng0 && env->tex_eng1) {
            PszFrontendUiState fe;
            memset(&fe, 0, sizeof(fe));
            fe.gs = read_live_gamestate(m->data, m->size, env->arm9_arena_ptr);
            fe.page_id = -1;
            {
                u32 fe_ptr = w2c_psz__game_psz_port_query_frontend_ui(env->game);
                if (fe_ptr && (size_t)fe_ptr + sizeof(fe) <= m->size) {
                    memcpy(&fe, m->data + fe_ptr, sizeof(fe));
                }
                memset(&g_mac_shop_ui, 0, sizeof(g_mac_shop_ui));
                if (fe.gs == 1 || fe.gs == 8) {
                    u32 sh_ptr = w2c_psz__game_psz_port_query_shop_ui(env->game);
                    if (sh_ptr && (size_t)sh_ptr + sizeof(g_mac_shop_ui) <= m->size) {
                        memcpy(&g_mac_shop_ui, m->data + sh_ptr, sizeof(g_mac_shop_ui));
                    }
                }
                if (fe.gs == 10 && env->last_fe_gs != 10) {
                    env->opt_cursor = 0;
                    env->opt_exit_frames = 0;
                }
                if (fe.gs != 1 && env->hud_hp_card_ready) {
                    env->hud_hp_card_ready = 0;
                    psz_set_desktop_status_card_tex(NULL);
                }
                /* Friend Roster live presence & party-peer capture */
                if (env->friends.toast_frames > 0) env->friends.toast_frames--;
                if (fe.gs == 4 || fe.gs == 1) {
                    psz_friends_capture_room_peers(&env->friends);
                }
                if (fe.gs == 4) {
                    if (fe.active_slot >= 0 && fe.active_slot < 3 && fe.slots[fe.active_slot].name[0]) {
                        psz_ws_set_identity(env->friends.my_code, fe.slots[fe.active_slot].name);
                    }
                    if (fe.page_id == 0) {
                        if (!env->friends_scan_active && env->friends.count > 0) {
                            psz_ws_scan_friends();
                            env->friends_scan_active = 1;
                        }
                        psz_friends_refresh_online(&env->friends);
                    } else {
                        if (env->friends.panel_open) host_friends_close_roster(env, 0);
                        if (env->friends_scan_active) {
                            psz_ws_stop_friend_scan();
                            env->friends_scan_active = 0;
                        }
                    }
                } else {
                    if (env->friends.panel_open) host_friends_close_roster(env, 0);
                    if (env->friends_scan_active) {
                        psz_ws_stop_friend_scan();
                        env->friends_scan_active = 0;
                    }
                }
                env->last_fe_gs = fe.gs;
                env->last_fe_page_id = fe.page_id;
                env->last_fe_hud_id = fe.hud_id;
                g_mac_cur_gs = fe.gs;
            }
            int bw = env_compute_base_w(env);
            /* Enforce crisp nearest-neighbor scaling on Shops (GS 8), 1x DS text, VN cutscenes (GS 12),
             * and Clean/OCR font mode so 2D bitmap glyphs are razor-sharp for human & MORT readability (#86/#87). */
            int want_crisp = (sc <= 1 || fe.gs == 12 || env->font_mode != 0 ||
                              (env->screen_mode == PSZ_LAYOUT_SINGLE && fe.gs == 8 && !(g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0))) ? 1 : 0;
            int eff_sc = (env->screen_mode == PSZ_LAYOUT_SINGLE && fe.gs == 8 && !(g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0) && sc < 2) ? 2 : sc;
            if (bw != env->active_base_w || g_gx.base_w != bw || g_gx.scale != sc) {
                gx_set_viewport_mode(sc, bw);
                g_gpu.front_dirty = 1;
                g_gpu.vp_cache_valid = 0;
            }
            if (bw != env->active_base_w || eff_sc != env->active_eng0_scale || want_crisp != env->active_eng0_crisp) {
                recreate_eng0_texture_ex(env, eff_sc, want_crisp);
            }
            int scene_mode = psz_select_single_scene_mode(env->screen_mode == PSZ_LAYOUT_SINGLE,
                                                          env->single_swap, fe.gs, fe.page_id);
            gx_set_scene_shift_x(psz_scene_3d_shift_x(scene_mode, fe.gs));
            gx_set_vn_wide_bg(scene_mode == PSZ_SCENE_VN ? 1 : 0);

            int eng0_w = bw * eff_sc;
            int eng0_h = DS_H * eff_sc;
            psz_gpu_present_if_dirty();
            if (scene_mode == PSZ_SCENE_TITLE) {
                psz_ensure_title_logo_texture(env);
            }
            render_ds_eng0_hd(m->data, env->fb_eng0_hd, env->fb_top, env->fb_2d_front, eff_sc, bw, scene_mode,
                              (env->tex_title_logo != NULL) ? 1 : 0);
            render_ds_screen(m->data, 1, env->fb_bot);
            int ww = 0, wh = 0;
            SDL_GetRendererOutputSize(env->ren, &ww, &wh);
            SDL_UpdateTexture(env->tex_eng0, NULL, env->fb_eng0_hd, eng0_w * (int)sizeof(uint32_t));
            int need_eng1_tex = (env->screen_mode != PSZ_LAYOUT_SINGLE) || env->single_swap ||
                                (fe.gs == 8 && !(g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0)) ||
                                fe.gs == 15 || (fe.gs == 1 && (fe.hud_id == 14 || fe.hud_id == 2));
            if (need_eng1_tex) {
                SDL_UpdateTexture(env->tex_eng1, NULL, env->fb_bot, DS_W * (int)sizeof(uint32_t));
            }
            /* Query SELECT Field Map state once per VBlank (reused for corner radar & map overlay, #100) */
            PszFieldMapState fm_live;
            int fm_valid = 0;
            memset(&fm_live, 0, sizeof(fm_live));
            if (env->game && !env->single_swap && fe.gs == 1) {
                u32 fm_p = w2c_psz__game_psz_port_query_field_map(env->game);
                if (fm_p && (size_t)fm_p + sizeof(PszFieldMapState) <= m->size) {
                    memcpy(&fm_live, m->data + fm_p, sizeof(fm_live));
                    fm_valid = 1;
                }
            }
            SDL_SetRenderDrawColor(env->ren, 0, 0, 0, 255);
            SDL_RenderClear(env->ren);

            SDL_Texture *top_tex = swap_lcd ? env->tex_eng0 : env->tex_eng1;
            SDL_Texture *bot_tex = swap_lcd ? env->tex_eng1 : env->tex_eng0;
            int top_sw = swap_lcd ? eng0_w : DS_W;
            int top_sh = swap_lcd ? eng0_h : DS_H;
            int bot_sw = swap_lcd ? DS_W : eng0_w;
            int bot_sh = swap_lcd ? DS_H : eng0_h;

            if (env->screen_mode == PSZ_LAYOUT_SINGLE) {
                /* Single-Screen Mode: ONE clean controlled viewport — ZERO Picture-in-Picture! */
                int cur_gs = fe.gs;
                int plat = psz_resolve_prompt_platform_live(env->controller_style, env->pad, env->last_input_kb);
                SDL_Rect r_main = fit_aspect_rect(ww, wh, eng0_w, eng0_h);
                env->rect_top = r_main;
                SDL_RenderCopy(env->ren, env->tex_eng0, NULL, &r_main);

                if (env->single_swap || cur_gs == 15 || (cur_gs == 1 && fe.hud_id == 14)) {
                    /* Explicit Tab/R3 full sub-screen view, Save Error (GS 15), or Online Assembly Gate (HUD[14]) */
                    SDL_Rect r_sub = fit_aspect_rect(ww, wh, DS_W, DS_H);
                    env->rect_bot = r_sub;
                    SDL_SetRenderDrawBlendMode(env->ren, SDL_BLENDMODE_BLEND);
                    SDL_SetRenderDrawColor(env->ren, 4, 8, 18, 175);
                    SDL_Rect full = { 0, 0, ww, wh };
                    SDL_RenderFillRect(env->ren, &full);
                    SDL_RenderCopy(env->ren, env->tex_eng1, NULL, &r_sub);
                } else if (cur_gs == 1 && fe.hud_id == 2) {
                    /* Single-Screen PSZ Visual Chat Overlay: live 3D world & speech bubbles stay unobstructed! */
                    SDL_Rect vc_touch = r_main;
                    psz_draw_desktop_visual_chat(env->ren, r_main, env->tex_eng1, env->tex_prompts,
                                                 plat, env->confirm_south, &fe, &vc_touch);
                    env->rect_bot = vc_touch;
                } else if (cur_gs == 1 && (fe.hud_id == 15 || fe.hud_id == 16)) {
                    /* Native Single-Screen Message Pack / Quest Notice Dialog (HUD[15/16], #83) */
                    env->rect_bot = r_main;
                    psz_draw_desktop_msg_dialog(env->ren, r_main, env->tex_prompts, plat, env->confirm_south, &fe);
                } else if (cur_gs == 1 && fe.hud_id == 7) {
                    /* Native Single-Screen Death / Revive Dialog (HUD[7]) */
                    env->rect_bot = r_main;
                    psz_draw_desktop_death_dialog(env->ren, r_main, env->tex_prompts, plat, env->confirm_south, &fe);
                } else if (cur_gs == 1 && g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0) {
                    /* Seamless Live-3D In-Game Shop (Weapon/Armor/Item/Photon Collector) */
                    env->rect_bot = r_main;
                    office_guild(&g_office, env->ren, r_main, env->tex_prompts, plat, env->confirm_south, &fe, &g_mac_shop_ui);
                } else if (cur_gs == 1 && fe.hud_id == 20) {
                    /* Live In-Engine 3D Town NPC Dialog: ov004 3D world keeps running at 60 FPS! */
                    env->rect_bot = r_main;
                    story_render_inline_npc(&g_office, env->ren, r_main, &fe);
                    {
                        int eff_south = (plat == PSZ_PROMPT_PLAT_KB) ? 1 : env->confirm_south;
                        int ok_btn = eff_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
                        PszHintItem hi = { ok_btn, fe.item_count > 0 ? "CONFIRM" : "NEXT" };
                        fe_draw_hint_bar(env->ren, r_main, env->tex_prompts, plat, &hi, 1);
                    }
                } else if (cur_gs == 1 && (fe.hud_id == 3 || fe.hud_id == 4 || fe.hud_id == 5 || fe.hud_id == 6 || fe.hud_id == 11 || fe.hud_id == 12) && env->game) {
                    /* Native Mock 2 Single-Screen UI for Action Palette (3), Items (4), Equip (5), Mags (6), Techniques (11), and Save (12) */
                    if (fe.hud_id == 3 || fe.hud_id == 11) {
                        psz_ensure_act_icon_textures(env);
                    } else if (fe.hud_id == 4 || fe.hud_id == 5 || fe.hud_id == 6) {
                        psz_ensure_menu_icon_texture(env);
                    }
                    PszSubmenuUiState sub_ui;
                    memset(&sub_ui, 0, sizeof(sub_ui));
                    u32 sp = w2c_psz__game_psz_port_query_submenu_ui(env->game);
                    if (sp && (size_t)sp + sizeof(sub_ui) <= m->size) {
                        memcpy(&sub_ui, m->data + sp, sizeof(sub_ui));
                    }
                    if (sub_ui.active) {
                        psz_draw_desktop_native_submenu(env->ren, r_main, env->tex_prompts, env->tex_act_icons,
                                                        env->tex_menu_icons, plat,
                                                        env->confirm_south, &fe, &sub_ui, env->pso_info_page,
                                                        env->res_scale, env->fps_mode, psz_gpu_active_tag());
                    } else {
                        /* Brief 1-2 frame submenu init transition: keep Status Card & Bottom Tab clean */
                        psz_draw_desktop_status_card(env->ren, r_main, &fe);
                        psz_draw_start_close_tab(env->ren, r_main);
                    }
                    env->rect_bot = r_main;
                } else if (cur_gs == 1 && fe.hud_id >= 2 && fe.hud_id != 19 && env->tex_eng1_alpha) {
                    /* PSO L-Shaped Start Menu submenus (Items/Equip/Palette/Mags/Techs/Quest/Save):
                     * Draw seamless translucent PSO L-frame + Status Card + Submenu Header +
                     * compact Info Panel + extracted wallpaper-free DS cards! */
                    static uint32_t sub_masked[DS_W * DS_H];
                    psz_extract_eng1_start_submenu(env->fb_bot, sub_masked, 0);
                    SDL_UpdateTexture(env->tex_eng1_alpha, NULL, sub_masked, DS_W * (int)sizeof(uint32_t));
                    psz_draw_desktop_start_submenu_chrome(env->ren, r_main, env->tex_prompts, plat,
                                                          env->confirm_south, &fe, env->pso_info_page,
                                                          env->res_scale, env->fps_mode, psz_gpu_active_tag());
                    /* Blit extracted wallpaper-free cards using exact 960x544 PSO L-menu slots */
                    int blits[3][8];
                    int nblits = 0;
                    if (fe.hud_id == 4 || fe.hud_id == 5 || fe.hud_id == 6) {
                        int b0[8] = { 0, 37, 166, 130,  234, 276, 286, 224 };
                        int b1[8] = { 166, 37, 90, 154, 532, 260, 155, 265 };
                        memcpy(blits[0], b0, sizeof(b0)); memcpy(blits[1], b1, sizeof(b1)); nblits = 2;
                    } else if (fe.hud_id == 3) {
                        int b0[8] = { 0, 37, 121, 134,   12, 156, 200, 222 };
                        int b1[8] = { 121, 37, 135, 86, 240, 290, 338, 215 };
                        int b2[8] = { 121, 123, 135, 68, 596, 312, 344, 173 };
                        memcpy(blits[0], b0, sizeof(b0)); memcpy(blits[1], b1, sizeof(b1)); memcpy(blits[2], b2, sizeof(b2)); nblits = 3;
                    } else if (fe.hud_id == 11) {
                        int b0[8] = { 0, 37, 85, 114,   236, 282, 162, 217 };
                        int b1[8] = { 85, 37, 171, 154, 410, 262, 280, 252 };
                        memcpy(blits[0], b0, sizeof(b0)); memcpy(blits[1], b1, sizeof(b1)); nblits = 2;
                    } else {
                        int b0[8] = { 0, 37, 256, 154,  238, 262, 444, 267 };
                        memcpy(blits[0], b0, sizeof(b0)); nblits = 1;
                    }
                    for (int bi = 0; bi < nblits; bi++) {
                        SDL_Rect s = { blits[bi][0], blits[bi][1], blits[bi][2], blits[bi][3] };
                        SDL_Rect d = {
                            r_main.x + (r_main.w * blits[bi][4]) / 960,
                            r_main.y + (r_main.h * blits[bi][5]) / 544,
                            (r_main.w * blits[bi][6]) / 960,
                            (r_main.h * blits[bi][7]) / 544
                        };
                        SDL_RenderCopy(env->ren, env->tex_eng1_alpha, &s, &d);
                    }
                    int lh = (r_main.h * 256) / 544;
                    env->rect_bot = (SDL_Rect){ r_main.x, r_main.y + lh, r_main.w, r_main.h - lh };
                } else if (cur_gs == 1 && fe.hud_id == 1) {
                    /* Custom PSO L-Shaped Start Menu (matches Vita / Android / Web!) */
                    psz_draw_desktop_start_menu(env->ren, r_main, env->tex_prompts, plat,
                                                env->confirm_south, &fe, env->pso_info_page,
                                                env->res_scale, env->fps_mode, psz_gpu_active_tag());
                    env->rect_bot = r_main;
                } else if (cur_gs == 10) {
                    /* Custom Desktop Single-Screen Options Menu (GS 10) */
                    psz_draw_desktop_options(env->ren, r_main, env->tex_prompts, plat,
                                             env->confirm_south, env->live_menu_walk, env->opt_cursor,
                                             env->screen_mode, env->aspect_mode, env->controller_style,
                                             env->res_scale, env->fps_mode, env->show_fps, env->gpu_backend,
                                             env->font_mode, env->skip_intro, env->cam_auto_follow,
                                             env->cam_rstick_sens, psz_gpu_active_tag());
                    env->rect_bot = r_main;
                } else if (cur_gs == 8) {
                    if (g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0) {
                        /* Adapted psz-godot ShopScreen (GS 8): Left Menu Panel + Right-Top DetailPanel + Right-Bottom Portrait */
                        int mx, my, mw, mh;
                        psz_shop_menu_rect_in(r_main.x, r_main.y, r_main.w, r_main.h, &mx, &my, &mw, &mh);
                        env->rect_bot = (SDL_Rect){ mx, my, mw, mh };
                        psz_draw_desktop_shop_chrome(env->ren, r_main, env->tex_prompts, plat, env->confirm_south, &fe, &g_mac_shop_ui);
                    } else {
                        /* Retail DS touch-driven GS 8 facilities (Password/Vending Machine, Title Collector, etc., #101):
                         * show full interactive DS sub-screen centered over dimmed backdrop so touch/d-pad work directly! */
                        SDL_Rect r_sub = fit_aspect_rect(ww, wh, DS_W, DS_H);
                        env->rect_bot = r_sub;
                        SDL_SetRenderDrawBlendMode(env->ren, SDL_BLENDMODE_BLEND);
                        SDL_SetRenderDrawColor(env->ren, 4, 8, 18, 175);
                        SDL_Rect full = { 0, 0, ww, wh };
                        SDL_RenderFillRect(env->ren, &full);
                        SDL_RenderCopy(env->ren, env->tex_eng1, NULL, &r_sub);
                    }
                } else if (cur_gs == 12) {
                    /* Story Visual Novel Cutscenes: Top screen ONLY + sleek CC0 Skip/Log corner prompts */
                    env->rect_bot = r_main;
                    story_render(&g_office, env->ren, r_main, &fe);
                    draw_single_screen_vn_prompts(env, r_main);
                    story_boss_close(&g_office, env->ren, r_main, &fe, rd16(m->data, DS_IO_BASE + 0x6c));
                } else {
                    if (fe.gs == 9 && fe.page_id == 0) {
                        if (fe.sub_cursor == 0) {
                            psz_ensure_race_art_textures(env);
                        } else {
                            /* Extract clean cropped official Class artwork (y=26..135) with smooth alpha feather at bottom! */
                            static uint32_t class_art_buf[DS_W * 110];
                            if (!env->tex_class_art) {
                                SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
                                env->tex_class_art = SDL_CreateTexture(env->ren, SDL_PIXELFORMAT_ARGB8888,
                                                                       SDL_TEXTUREACCESS_STREAMING, DS_W, 110);
                                if (env->tex_class_art) SDL_SetTextureBlendMode(env->tex_class_art, SDL_BLENDMODE_BLEND);
                                SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
                            }
                            if (env->tex_class_art) {
                                for (int y = 0; y < 110; y++) {
                                    const uint32_t *src = env->fb_top + (26 + y) * DS_W;
                                    uint32_t *dst = class_art_buf + y * DS_W;
                                    uint32_t alpha = (y >= 94) ? (uint32_t)(((110 - y) * 255) / 16) : 255u;
                                    for (int x = 0; x < DS_W; x++) {
                                        uint32_t p = src[x];
                                        if (psz_is_ds_magenta_key(p)) {
                                            dst[x] = 0x00f2f8feu;
                                        } else {
                                            dst[x] = (alpha << 24) | (p & 0x00ffffffu);
                                        }
                                    }
                                }
                                SDL_UpdateTexture(env->tex_class_art, NULL, class_art_buf, DS_W * (int)sizeof(uint32_t));
                            }
                        }
                    }
                    if (fe.gs == 0 && env->tex_title_logo && env->title_logo_w > 0 && env->title_logo_h > 0) {
                        int is_wide_text = (env->title_logo_w > env->title_logo_h * 3);
                        int max_lw = (r_main.w * (is_wide_text ? 62 : 54)) / 100;
                        int max_lh = (r_main.h * (is_wide_text ? 28 : 45)) / 100;
                        int lw = max_lw;
                        int lh = (lw * env->title_logo_h) / env->title_logo_w;
                        if (lh > max_lh) {
                            lh = max_lh;
                            lw = (lh * env->title_logo_w) / env->title_logo_h;
                        }
                        SDL_Rect ldst = {
                            r_main.x + (r_main.w - lw) / 2,
                            r_main.y + (r_main.h * (is_wide_text ? 20 : 6)) / 100,
                            lw, lh
                        };
                        SDL_RenderCopy(env->ren, env->tex_title_logo, NULL, &ldst);
                    }
                    int fe_mode = psz_draw_single_screen_frontend(env->ren, r_main, env->tex_eng1_alpha,
                                                                  env->tex_race_art, env->tex_class_art,
                                                                  env->tex_prompts, plat, env->confirm_south, &fe,
                                                                  &env->friends);
                    if (fe_mode == 2 && env->tex_eng1_alpha) {
                        /* Hybrid frontend screen (e.g. Name Entry keyboard):
                         * On GS 9 Page 2, crop out DS top/bottom grey bars (y=12..165) and frame the keyboard
                         * cleanly inside a Mock 1 chamfered PSZ window while keeping mouse-touch 1:1! */
                        render_ds_sub_transparent(m->data, env->fb_bot);
                        SDL_UpdateTexture(env->tex_eng1_alpha, NULL, env->fb_bot, DS_W * (int)sizeof(uint32_t));
                        if (cur_gs == 9 && fe.page_id == 2) {
                            const int ky0 = 8, kh = 158;
                            int avail_top = r_main.y + fe_spx(r_main, 68);
                            int avail_bot = r_main.y + r_main.h - fe_spx(r_main, 58);
                            int avail_h = avail_bot - avail_top;
                            int avail_w = (r_main.w * 78) / 100;
                            if (avail_h < 180) avail_h = 180;
                            int pad_x = fe_spx(r_main, 18), pad_top = fe_spx(r_main, 46), pad_bot = fe_spx(r_main, 14);
                            int max_kw = avail_w - pad_x * 2;
                            int max_kh = avail_h - pad_top - pad_bot;
                            int kw = max_kw;
                            int kdh = (kw * kh) / DS_W;
                            if (kdh > max_kh) {
                                kdh = max_kh;
                                kw = (kdh * DS_W) / kh;
                            }
                            int win_w = kw + pad_x * 2;
                            int win_h = kdh + pad_top + pad_bot;
                            int win_x = r_main.x + (r_main.w - win_w) / 2;
                            int win_y = avail_top + (avail_h - win_h) / 2;
                            int ktsc = (r_main.h >= 620) ? 2 : 1;
                            fe_draw_psz_window(env->ren, win_x, win_y, win_w, win_h, ktsc, "ENTER CHARACTER NAME");
                            SDL_Rect src_kb = { 0, ky0, DS_W, kh };
                            SDL_Rect dst_kb = { win_x + pad_x, win_y + pad_top, kw, kdh };
                            SDL_RenderCopy(env->ren, env->tex_eng1_alpha, &src_kb, &dst_kb);
                            /* Map virtual 256x192 touch bounds so mouse clicks hit exact DS keyboard keys */
                            env->rect_bot = (SDL_Rect){
                                dst_kb.x,
                                dst_kb.y - (ky0 * dst_kb.h) / kh,
                                dst_kb.w,
                                (DS_H * dst_kb.h) / kh
                            };
                        } else {
                            SDL_Rect r_sub = fit_aspect_rect(ww, wh, DS_W, DS_H);
                            env->rect_bot = r_sub;
                            SDL_RenderCopy(env->ren, env->tex_eng1_alpha, NULL, &r_sub);
                        }
                    } else if (fe_mode == 1) {
                        env->rect_bot = r_main;
                    } else if (cur_gs >= 0 && cur_gs != 1 && cur_gs != 8 && cur_gs != 12 && cur_gs != 14 && swap_lcd && env->tex_eng1_alpha) {
                        /* Facilities / Multi-Play lobby: transparent centered DS sub-screen */
                        SDL_Rect r_sub = fit_aspect_rect(ww, wh, DS_W, DS_H);
                        env->rect_bot = r_sub;
                        render_ds_sub_transparent(m->data, env->fb_bot);
                        SDL_UpdateTexture(env->tex_eng1_alpha, NULL, env->fb_bot, DS_W * (int)sizeof(uint32_t));
                        SDL_RenderCopy(env->ren, env->tex_eng1_alpha, NULL, &r_sub);
                    } else {
                        env->rect_bot = r_main;
                        if (cur_gs == 1 && env->tex_eng1_alpha) {
                            /* Single-Screen Gameplay HUD:
                             * Authentic DS pixel-art Top-Left HP/PP Card & Top-Right Minimap,
                             * Stepped PSZ Party Member HP Cards (with HP values) directly below,
                             * Bottom-Left Target/Enemy/Item Info Card,
                             * Bottom-Right 4-Button Hexagonal Diamond Action Palette (Visual Chat top hex
                             * + Xbox/DualShock/Super Famicom/KB ring colors + slanted [R] tab). */
                            static uint32_t hud_masked[DS_W * DS_H];
                            psz_extract_eng1_hud_widgets(env->fb_bot, hud_masked);
                            SDL_UpdateTexture(env->tex_eng1_alpha, NULL, hud_masked, DS_W * (int)sizeof(uint32_t));
                            psz_ensure_act_icon_textures(env);
                            int pad = (r_main.w * 10) / 960;
                            if (pad < 6) pad = 6;
                            int bw_w = (r_main.w * 224) / 960;
                            int bw_h = (bw_w * 58) / 128;
                            SDL_Rect src_hp  = { 0, 2, 128, 58 };
                            SDL_Rect dst_hp  = { r_main.x + pad, r_main.y + pad, bw_w, bw_h };
                            int rw = (r_main.w * 136) / 960;
                            int rh = (rw * 96) / 98;
                            SDL_Rect src_rad = { 128, 96, 98, 96 };
                            SDL_Rect dst_rad = { r_main.x + r_main.w - rw - pad, r_main.y + pad, rw, rh };

                            /* Capture crisp nearest-neighbor 128x58 authentic DS pixel-art Status Card (HP/PP/PB).
                             * Guard against Engine 1 fade-to-white/black transition frames when opening the Start Menu! */
                            if ((rd16(m->data, DS_IO_BASE + 0x106cu) & 0x1fu) == 0u) {
                                static uint32_t hp_card_buf[128 * 58];
                                int bright_px = 0, dark_px = 0;
                                for (int cy = 0; cy < 58; cy++) {
                                    const uint32_t *srow = hud_masked + (2 + cy) * DS_W;
                                    uint32_t *drow = hp_card_buf + cy * 128;
                                    for (int cx = 0; cx < 128; cx++) {
                                        uint32_t p = srow[cx];
                                        drow[cx] = p;
                                        if ((p >> 24) > 200u) {
                                            uint32_t lum = ((p >> 16) & 0xffu) + ((p >> 8) & 0xffu) + (p & 0xffu);
                                            if (lum > 460u) bright_px++;
                                            else if (lum < 160u) dark_px++;
                                        }
                                    }
                                }
                                if (bright_px > 400 && dark_px > 350) {
                                    if (!env->tex_hud_hp_card) {
                                        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
                                        env->tex_hud_hp_card = SDL_CreateTexture(env->ren, SDL_PIXELFORMAT_ARGB8888,
                                                                                 SDL_TEXTUREACCESS_STREAMING, 128, 58);
                                        if (env->tex_hud_hp_card) {
                                            SDL_SetTextureBlendMode(env->tex_hud_hp_card, SDL_BLENDMODE_BLEND);
                                        }
                                    }
                                    if (env->tex_hud_hp_card) {
                                        SDL_UpdateTexture(env->tex_hud_hp_card, NULL, hp_card_buf, 128 * (int)sizeof(uint32_t));
                                        env->hud_hp_card_ready = 1;
                                        psz_set_desktop_status_card_tex(env->tex_hud_hp_card);
                                    }
                                }
                            }
                            /* Top-left authentic DS pixel-art HP/PP Status Card */
                            if (env->hud_hp_card_ready || fe.play_max_hp > 0) {
                                psz_draw_desktop_status_card(env->ren, r_main, &fe);
                            } else {
                                SDL_RenderCopy(env->ren, env->tex_eng1_alpha, &src_hp, &dst_hp);
                            }
                            /* Top-right authentic DS Room Radar */
                            if (!fm_live.visible) {
                                SDL_RenderCopy(env->ren, env->tex_eng1_alpha, &src_rad, &dst_rad);
                                if (env->hud_prompts) {
                                    psz_draw_desktop_radar_badge(env->ren, dst_rad, env->tex_prompts, plat);
                                }
                            }
                            /* Stepped PSZ Party Member / NPC HP Cards (with HP values) */
                            psz_draw_desktop_party_hud(env->ren, r_main, &fe);
                            /* Bottom-Left: PSZ Quick Weapon Menu when open, else Target / Enemy / Item / NPC Info Card */
                            if (env->qm_open) {
                                host_refresh_quick_weapons(env);
                                psz_ensure_menu_icon_texture(env);
                                psz_draw_desktop_quick_menu(env->ren, r_main, env->tex_menu_icons,
                                                            env->tex_prompts, plat, env->confirm_south,
                                                            &env->qm_state, env->qm_cursor);
                            } else {
                                psz_draw_desktop_target_hud(env->ren, r_main, &fe);
                            }
                            /* Bottom-right 4-Button Hexagonal Diamond Action Palette */
                            psz_draw_desktop_4btn_palette(env->ren, r_main, env->tex_act_icons,
                                                          env->tex_prompts, plat, &fe, env->hud_prompts);
                        }
                    }
                }
                if (g_office.handoff && !env->single_swap) {
                    uint16_t bright = rd16(m->data, DS_IO_BASE + 0x6c);
                    int ready = g_gx.has_front && g_gx.tri_drawn_last && fe.hud_id == 0 &&
                                ((bright >> 14) != 1 || !(bright & 31));
                    story_handoff(&g_office, env->ren, r_main, &fe, ready);
                }
            } else if (env->screen_mode == PSZ_LAYOUT_DUAL_HORIZ) {
                SDL_Rect total = fit_aspect_rect(ww, wh, DS_W * 2, DS_H);
                int half = total.w / 2;
                env->rect_top = (SDL_Rect){ total.x, total.y, half, total.h };
                env->rect_bot = (SDL_Rect){ total.x + half, total.y, total.w - half, total.h };
                SDL_RenderCopy(env->ren, top_tex, NULL, &env->rect_top);
                SDL_RenderCopy(env->ren, bot_tex, NULL, &env->rect_bot);
                if (fe.gs == 1 && g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0) {
                    int plat = psz_resolve_prompt_platform(env->controller_style, env->pad);
                    psz_draw_desktop_shop_chrome(env->ren, total, env->tex_prompts, plat, env->confirm_south, &fe, &g_mac_shop_ui);
                }
            } else {
                SDL_Rect total = fit_aspect_rect(ww, wh, DS_W, DS_H * 2);
                int half = total.h / 2;
                env->rect_top = (SDL_Rect){ total.x, total.y, total.w, half };
                env->rect_bot = (SDL_Rect){ total.x, total.y + half, total.w, total.h - half };
                SDL_RenderCopy(env->ren, top_tex, NULL, &env->rect_top);
                SDL_RenderCopy(env->ren, bot_tex, NULL, &env->rect_bot);
                if (fe.gs == 1 && g_mac_shop_ui.active && g_mac_shop_ui.view_mode > 0) {
                    int plat = psz_resolve_prompt_platform(env->controller_style, env->pad);
                    psz_draw_desktop_shop_chrome(env->ren, total, env->tex_prompts, plat, env->confirm_south, &fe, &g_mac_shop_ui);
                }
            }
            /* Live non-blocking PSO Field Map overlay (toggled via SELECT during gameplay) */
            if (fm_valid && fm_live.visible && !g_office.active) {
                SDL_Rect area = env->rect_top;
                int is_single = (env->screen_mode == PSZ_LAYOUT_SINGLE && !env->single_swap);
                psz_draw_desktop_field_map(env->ren, area, &fm_live,
                                           is_single ? env->tex_eng1_alpha : NULL, is_single);
            }
            /* Optional live FPS counter overlay (#106) */
            {
                uint64_t now_pc = SDL_GetPerformanceCounter();
                uint64_t freq = SDL_GetPerformanceFrequency();
                env->fps_win_frames++;
                if (env->fps_win_t0 == 0) {
                    env->fps_win_t0 = now_pc;
                } else if (freq > 0 && (now_pc - env->fps_win_t0) >= (freq / 4u)) {
                    uint64_t span = now_pc - env->fps_win_t0;
                    env->fps_tenths = (uint32_t)(((uint64_t)env->fps_win_frames * 10ULL * freq) / span);
                    env->fps_win_t0 = now_pc;
                    env->fps_win_frames = 0;
                }
                if (env->show_fps) {
                    char ftxt[64];
                    snprintf(ftxt, sizeof(ftxt), "%u.%u FPS  [%s %dX]",
                             env->fps_tenths / 10u, env->fps_tenths % 10u,
                             psz_gpu_active_tag(), env->res_scale);
                    int ts = (wh >= 900) ? 2 : 1;
                    int tw = psz_ui_text_width(ftxt, ts);
                    int pad_x = 8 * ts;
                    int pw = tw + pad_x * 2;
                    int ph = 7 * ts + 8 * ts;
                    int px = 10;
                    int py = wh - ph - 10;
                    if (py < 6) py = 6;
                    SDL_SetRenderDrawBlendMode(env->ren, SDL_BLENDMODE_BLEND);
                    SDL_Rect fbg = { px, py, pw, ph };
                    SDL_SetRenderDrawColor(env->ren, 12, 22, 42, 215);
                    SDL_RenderFillRect(env->ren, &fbg);
                    SDL_SetRenderDrawColor(env->ren, 96, 178, 240, 215);
                    SDL_RenderDrawRect(env->ren, &fbg);
                    psz_ui_draw_text(env->ren, px + pad_x, py + (ph - 7 * ts) / 2, ts,
                                     168, 232, 255, 255, ftxt);
                }
            }
            if (env->save_frame_num > 0 && env->frame_count + 1 == (uint64_t)env->save_frame_num && env->ren) {
                uint8_t *rgb = (uint8_t *)malloc((size_t)ww * (size_t)wh * 3u);
                if (rgb && SDL_RenderReadPixels(env->ren, NULL, SDL_PIXELFORMAT_RGB24, rgb, ww * 3) == 0) {
                    FILE *pf = fopen(env->save_frame_path, "wb");
                    if (pf) {
                        fprintf(pf, "P6\n%d %d\n255\n", ww, wh);
                        fwrite(rgb, 1, (size_t)ww * (size_t)wh * 3u, pf);
                        fclose(pf);
                        fprintf(stderr, "[host] Saved composited SDL frame %llu (%dx%d) -> %s\n",
                                (unsigned long long)(env->frame_count + 1), ww, wh, env->save_frame_path);
                    }
                }
                free(rgb);
            }
            SDL_RenderPresent(env->ren);
        }
        if (!env->ren && env->save_frame_num > 0 && env->frame_count + 1 == (uint64_t)env->save_frame_num) {
            FILE *pf = fopen(env->save_frame_path, "wb");
            if (pf) {
                int bw = env_compute_base_w(env);
                if (env->screen_mode == PSZ_LAYOUT_SINGLE && bw > DS_W) {
                    int sw = bw * sc;
                    int sh = DS_H * sc;
                    int sm = psz_select_single_scene_mode(1, env->single_swap, env->last_fe_gs, -1);
                    if (env->game) {
                        u32 fep = w2c_psz__game_psz_port_query_frontend_ui(env->game);
                        if (fep && (size_t)fep + sizeof(PszFrontendUiState) <= m->size) {
                            PszFrontendUiState sfe;
                            memcpy(&sfe, m->data + fep, sizeof(sfe));
                            sm = psz_select_single_scene_mode(1, env->single_swap, sfe.gs, sfe.page_id);
                        }
                    }
                    gx_set_vn_wide_bg(sm == PSZ_SCENE_VN ? 1 : 0);
                    psz_gpu_present_if_dirty();
                    render_ds_eng0_hd(m->data, env->fb_eng0_hd, env->fb_top, env->fb_2d_front, sc, bw, sm, 0);
                    fprintf(pf, "P6\n%d %d\n255\n", sw, sh);
                    for (int i = 0; i < sw * sh; i++) {
                        uint32_t p = env->fb_eng0_hd[i];
                        uint8_t rgb[3] = { (uint8_t)(p >> 16), (uint8_t)(p >> 8), (uint8_t)p };
                        fwrite(rgb, 1, 3, pf);
                    }
                } else {
                    gx_set_vn_wide_bg(0);
                    psz_gpu_present_if_dirty();
                    render_ds_screen(m->data, 0, swap_lcd ? env->fb_top : env->fb_bot);
                    render_ds_screen(m->data, 1, swap_lcd ? env->fb_bot : env->fb_top);
                    fprintf(pf, "P6\n%d %d\n255\n", DS_W, DS_H * 2);
                    for (int i = 0; i < DS_W * DS_H; i++) {
                        uint32_t p = env->fb_top[i];
                        uint8_t rgb[3] = { (uint8_t)(p >> 16), (uint8_t)(p >> 8), (uint8_t)p };
                        fwrite(rgb, 1, 3, pf);
                    }
                    for (int i = 0; i < DS_W * DS_H; i++) {
                        uint32_t p = env->fb_bot[i];
                        uint8_t rgb[3] = { (uint8_t)(p >> 16), (uint8_t)(p >> 8), (uint8_t)p };
                        fwrite(rgb, 1, 3, pf);
                    }
                }
                fclose(pf);
                fprintf(stderr, "[host] Saved frame %llu screenshot -> %s\n",
                        (unsigned long long)(env->frame_count + 1), env->save_frame_path);
            }
        }
    }

    env->frame_count++;
    if (env->verify_mode == 0 && (env->debug_hotkeys || !env->win) &&
        (env->frame_count == 1 || (env->frame_count % 30) == 0)) {
        uint32_t dc_a = rd32(m->data, DS_IO_BASE + 0x0000);
        uint32_t dc_b = rd32(m->data, DS_IO_BASE + 0x1000);
        uint32_t pal_nz = 0, vram_a_nz = 0, vram_b_nz = 0, ext_nz = 0;
        for (uint32_t i = 0; i < 0x800; i += 4) if (rd32(m->data, DS_PAL_BASE + i)) pal_nz++;
        for (uint32_t i = 0; i < 0x40000; i += 4) if (rd32(m->data, 0x06000000u + i)) vram_a_nz++;
        for (uint32_t i = 0; i < 0x20000; i += 4) if (rd32(m->data, 0x06200000u + i)) vram_b_nz++;
        for (uint32_t i = 0; i < 0x20000; i += 4) if (rd32(m->data, 0x06880000u + i)) ext_nz++;
        fprintf(stderr, "[FRAME %llu] DC_A=0x%08x DC_B=0x%08x pal=%u vA=%u vB=%u ext=%u mbA=0x%04x mbB=0x%04x bgA=%04x/%04x/%04x/%04x bgB=%04x/%04x/%04x/%04x\n",
                (unsigned long long)env->frame_count, dc_a, dc_b, pal_nz, vram_a_nz, vram_b_nz, ext_nz,
                rd16(m->data, DS_IO_BASE + 0x6c), rd16(m->data, DS_IO_BASE + 0x106c),
                rd16(m->data, DS_IO_BASE + 0x08), rd16(m->data, DS_IO_BASE + 0x0a),
                rd16(m->data, DS_IO_BASE + 0x0c), rd16(m->data, DS_IO_BASE + 0x0e),
                rd16(m->data, DS_IO_BASE + 0x1008), rd16(m->data, DS_IO_BASE + 0x100a),
                rd16(m->data, DS_IO_BASE + 0x100c), rd16(m->data, DS_IO_BASE + 0x100e));
    }
    if (env->headless_frames > 0 && env->frame_count >= (uint64_t)env->headless_frames) {
        env->running = 0;
    }
}

/* ---- DS 3D GX Engine MMIO + FIFO Hook (implemented natively in host_mac.c) ---- */
static uint64_t g_gx_mmio_writes = 0;
static uint64_t g_gx_fifo_words = 0;

void psz_gx_mmio_write32(uint8_t *ram, uint32_t addr, uint32_t val) {
    g_gx_mmio_writes++;
    gx_process_mmio_write32(ram, addr, val);
}

void w2c_env_psz_host_gx_fifo(struct w2c_env *env, u32 src_ptr, u32 byte_len) {
    if (!env || !env->game || !src_ptr || byte_len < 4) return;
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    uint32_t words = byte_len >> 2;
    if ((uint64_t)src_ptr + (uint64_t)words * 4u > m->size) return;
    g_gx_fifo_words += words;
    for (uint32_t i = 0; i < words; i++) {
        uint32_t w = rd32(m->data, src_ptr + i * 4u);
        psz_gx_mmio_write32(m->data, 0x04000400u, w);
    }
}

/* ---- wasm2c Host Import Implementations (env module) ---- */
void w2c_env_psz_host_log(struct w2c_env *env, u32 msg_ptr) {
    const char *s = (const char *)mem_ptr(env, msg_ptr);
    if (s) fprintf(stderr, "%s\n", s);
}

void w2c_env_psz_host_log_hex(struct w2c_env *env, u32 tag_ptr, u32 a, u32 b) {
    const char *s = (const char *)mem_ptr(env, tag_ptr);
    fprintf(stderr, "%s: 0x%08x 0x%08x\n", s ? s : "?", a, b);
}

void w2c_env_psz_host_stub_hit(struct w2c_env *env, u32 name_ptr) {
    const char *s = (const char *)mem_ptr(env, name_ptr);
    if (!s) return;
    for (int i = 0; i < env->logged_stub_count; i++) {
        if (strcmp(env->logged_stubs[i], s) == 0) return;
    }
    if (env->logged_stub_count < 256) {
        snprintf(env->logged_stubs[env->logged_stub_count++], 48, "%s", s);
    }
    fprintf(stderr, "[STUB HIT] %s\n", s);
}

void w2c_env_psz_host_vblank_wait(struct w2c_env *env) {
    wasm_rt_memory_t *em = w2c_psz__game_memory(env->game);
    if (!env->verify_mode) {
        psz_ds_update_entropy(em->data, (uint64_t)time(NULL), (uint64_t)SDL_GetPerformanceCounter(),
                              (uint32_t)env->frame_count, 0);
    } else if (em && em->data) {
        /* In verify mode, keep host localtime RTC (0x027ffd40..47) fresh without altering RNG entropy */
        time_t tt = time(NULL);
        struct tm ltm_buf;
        struct tm *ltm = NULL;
#ifdef _WIN32
        if (localtime_s(&ltm_buf, &tt) == 0) ltm = &ltm_buf;
#else
        ltm = localtime_r(&tt, &ltm_buf);
#endif
        if (ltm) {
            int yr = ltm->tm_year - 100;
            if (yr < 0) yr = 0; if (yr > 99) yr = 99;
            em->data[0x027ffd40u] = (uint8_t)yr;
            em->data[0x027ffd41u] = (uint8_t)(ltm->tm_mon + 1);
            em->data[0x027ffd42u] = (uint8_t)ltm->tm_mday;
            em->data[0x027ffd43u] = (uint8_t)(ltm->tm_wday & 7);
            em->data[0x027ffd44u] = (uint8_t)ltm->tm_hour;
            em->data[0x027ffd45u] = (uint8_t)ltm->tm_min;
            em->data[0x027ffd46u] = (uint8_t)ltm->tm_sec;
            em->data[0x027ffd47u] = 0x5Au;
        }
    }
    if (em && em->data) {
        em->data[0x027ffd48u] = env->font_mode ? 1u : 0u;
    }
    uint64_t t_pump_start = env->win ? now_ns(env) : 0ULL;
    pump_input_and_render(env);
    env->vblank_pumped_this_frame = 1;
    if (env->win && env->fps_mode == 60) {
        uint64_t render_ns = now_ns(env) - t_pump_start;
        if (env->fps60_backoff_frames > 0) {
            env->fps60_backoff_frames--;
        } else if (render_ns > 15500000ULL) {
            /* Adaptive 60 FPS backoff (#100): if a slow iGPU misses the 16.67ms budget
             * 4 VBlanks in a row, temporarily drop 60 FPS midpoint synthesis so it holds
             * smooth full-speed 30 FPS instead of double-missing VSync down to ~10 FPS. */
            if (++env->fps60_slow_streak >= 4) {
                env->fps60_backoff_frames = 180;
                env->fps60_slow_streak = 0;
            }
        } else if (render_ns < 11000000ULL) {
            env->fps60_slow_streak = 0;
        }
    } else {
        env->fps60_slow_streak = 0;
        env->fps60_backoff_frames = 0;
    }

    /* In headless/verify mode (no SDL audio thread), pump 1 DS VBlank (~735 samples)
     * through the real SDAT sequencer & 64-voice stereo mixer so automated tests
     * exercise full audio decoding/mixing identically to live play. */
    if (!env->win && g_audio.inited) {
        int16_t headless_pcm[735 * 2];
        psz_audio_mix_s16(headless_pcm, 735);
    }

    if (env->win) {
        if (env->skip_intro && !env->skip_intro_done && env->last_fe_gs == 14) {
            env->last_vblank_ns = 0;
            return;
        }
        /* Drift-free 60 Hz DS VBlank pacing (~16.667ms per VBlank), so PSZ's
         * 2-VBlank loop (FUN_0200d024(2)) runs at authentic 30.0 Hz / 1.0x speed
         * on 60 Hz, 120 Hz ProMotion, and 144 Hz monitors alike. */
        const uint64_t vblank_ns = 16666667ULL;
        uint64_t now = now_ns(env);
        if (env->last_vblank_ns == 0) {
            env->last_vblank_ns = now + vblank_ns;
        } else {
            if (now < env->last_vblank_ns) {
                uint64_t rem_ns = env->last_vblank_ns - now;
                if (rem_ns > 1500000ULL) {
                    SDL_Delay((uint32_t)((rem_ns - 1000000ULL) / 1000000ULL));
                }
                while (now_ns(env) < env->last_vblank_ns) { /* sub-ms precision wait */ }
                now = now_ns(env);
            }
            env->last_vblank_ns += vblank_ns;
            if (now > env->last_vblank_ns + vblank_ns * 4ULL) {
                env->last_vblank_ns = now + vblank_ns;
            }
        }
    } else if (env->verify_mode == 8 || env->verify_mode == 9) {
        /* Headless 2-player netplay verification: gentle 2ms yield per VBlank so
         * background WebSocket threads & local relay stay smoothly synchronized. */
#ifndef _WIN32
        usleep(2000);
#endif
    }
}

u32 w2c_env_psz_host_get_ticks_lo(struct w2c_env *env) {
    return (u32)(ds_ticks(env) & 0xffffffffu);
}

u32 w2c_env_psz_host_get_ticks_hi(struct w2c_env *env) {
    return (u32)(ds_ticks(env) >> 32);
}

static int rom_fid_bounds(struct w2c_env *env, uint32_t fid, uint32_t *out_start, uint32_t *out_size) {
    if (!env->rom_buf || (fid + 1u) * 8u > env->fat_sz) return 0;
    uint32_t fstart = rd32(env->rom_buf, env->fat_off + fid * 8u);
    uint32_t fend   = rd32(env->rom_buf, env->fat_off + fid * 8u + 4u);
    if (fend < fstart || fend > env->rom_size) return 0;
    *out_start = fstart;
    *out_size = fend - fstart;
    return 1;
}

#include "../office/rom/cache.h"

static u32 open_rom_file_id(struct w2c_env *env, uint32_t fid, const char *label) {
    uint32_t fstart = 0, fsize = 0;
    if (!rom_fid_bounds(env, fid, &fstart, &fsize)) return (u32)-1;
    fprintf(stderr, "[FS/NDS] open OK: %s (id=%u, %u bytes)\n", label, fid, fsize);
    /* Return stateless handle (0x40000000 | fid): DS NitroSDK shallow-copies FSFile
     * structs into async read tasks and closes the copy while the parent .zarc stays open. */
    return 0x40000000u | fid;
}

u32 w2c_env_psz_host_fs_open(struct w2c_env *env, u32 path_ptr) {
    const char *rel = (const char *)mem_ptr(env, path_ptr);
    if (!rel) return (u32)-1;
    while (*rel == '/') rel++;
    story_location(&g_office,rel);
    /* Drop-in custom NFTR font override: if {data}/font.nftr exists, serve it in place of ROM .NFTR (#87) */
    {
        size_t rlen = strlen(rel);
        if (rlen >= 5 && strcasecmp(rel + rlen - 5, ".nftr") == 0 && env->data_dir[0]) {
            char ovr[1088];
            snprintf(ovr, sizeof(ovr), "%s/font.nftr", env->data_dir);
            FILE *cf = fopen(ovr, "rb");
            if (cf) {
                for (int i = 1; i < 64; i++) {
                    if (!env->files[i].in_use) {
                        fseek(cf, 0, SEEK_END);
                        long sz = ftell(cf);
                        fseek(cf, 0, SEEK_SET);
                        env->files[i].in_use = 1;
                        env->files[i].fp = cf;
                        env->files[i].rom_start = 0;
                        env->files[i].size = (uint32_t)(sz > 0 ? sz : 0);
                        env->files[i].pos = 0;
                        fprintf(stderr, "[FS/FONT] Custom NFTR override loaded: %s (%u bytes)\n", ovr, env->files[i].size);
                        return (u32)i;
                    }
                }
                fclose(cf);
            }
        }
    }
    if (env->rom_buf) {
        int fid = nds_fnt_find_file_id(env, rel);
        if (fid < 0) {
            fprintf(stderr, "[FS/NDS] open FAILED: %s\n", rel);
            return (u32)-1;
        }
        return open_rom_file_id(env, (uint32_t)fid, rel);
    }
    char full[1024];
    snprintf(full, sizeof(full), "%s/files/%s", env->extracted_dir, rel);
    FILE *f = fopen(full, "rb");
    if (!f) {
        fprintf(stderr, "[FS] open FAILED: %s\n", full);
        return (u32)-1;
    }
    for (int i = 1; i < 64; i++) {
        if (!env->files[i].in_use) {
            fseek(f, 0, SEEK_END);
            long sz = ftell(f);
            fseek(f, 0, SEEK_SET);
            env->files[i].in_use = 1;
            env->files[i].fp = f;
            env->files[i].rom_start = 0;
            env->files[i].size = (uint32_t)(sz > 0 ? sz : 0);
            env->files[i].pos = 0;
            fprintf(stderr, "[FS] open OK: %s (%u bytes)\n", rel, env->files[i].size);
            return (u32)i;
        }
    }
    fclose(f);
    return (u32)-1;
}

u32 w2c_env_psz_host_fs_open_by_id(struct w2c_env *env, u32 file_id) {
    if (env->rom_buf) {
        return open_rom_file_id(env, file_id, "<by_id>");
    }
    fprintf(stderr, "[FS] open_by_id %u (requires --rom .nds)\n", file_id);
    return (u32)-1;
}

u32 w2c_env_psz_host_fs_close(struct w2c_env *env, u32 handle) {
    if (handle & 0x40000000u) return 1;
    if (handle >= 1 && handle < 64 && env->files[handle].in_use) {
        if (env->files[handle].fp) fclose(env->files[handle].fp);
        memset(&env->files[handle], 0, sizeof(env->files[handle]));
        return 1;
    }
    return 0;
}

u32 w2c_env_psz_host_fs_read(struct w2c_env *env, u32 handle, u32 dst_ptr, u32 len) {
    uint8_t *dst = mem_ptr(env, dst_ptr);
    if (!dst) return (u32)-1;
    if (handle & 0x40000000u) {
        uint32_t fstart = 0, fsize = 0;
        if (!rom_fid_bounds(env, handle & 0x3fffffffu, &fstart, &fsize)) return (u32)-1;
        if (env->rom_seek_pos >= fsize) return 0;
        uint32_t avail = fsize - env->rom_seek_pos;
        uint32_t to_read = (len < avail) ? len : avail;
        memcpy(dst, env->rom_buf + fstart + env->rom_seek_pos, to_read);
        env->rom_seek_pos += to_read;
        return to_read;
    }
    if (handle < 1 || handle >= 64 || !env->files[handle].in_use) return (u32)-1;
    struct HostFile *hf = &env->files[handle];
    if (hf->fp) {
        size_t n = fread(dst, 1, len, hf->fp);
        hf->pos += (uint32_t)n;
        return (u32)n;
    }
    if (hf->pos >= hf->size) return 0;
    uint32_t avail = hf->size - hf->pos;
    uint32_t to_read = (len < avail) ? len : avail;
    memcpy(dst, env->rom_buf + hf->rom_start + hf->pos, to_read);
    hf->pos += to_read;
    return to_read;
}

u32 w2c_env_psz_host_fs_seek(struct w2c_env *env, u32 handle, u32 off, u32 mode) {
    int32_t soff = (int32_t)off;
    if (handle & 0x40000000u) {
        uint32_t fstart = 0, fsize = 0;
        if (!rom_fid_bounds(env, handle & 0x3fffffffu, &fstart, &fsize)) return 0;
        int64_t np = (mode == 0) ? soff : (mode == 1 ? (int64_t)env->rom_seek_pos + soff : (int64_t)fsize + soff);
        if (np < 0) np = 0;
        if ((uint64_t)np > fsize) np = (int64_t)fsize;
        env->rom_seek_pos = (uint32_t)np;
        return 1u;
    }
    if (handle < 1 || handle >= 64 || !env->files[handle].in_use) return 0;
    struct HostFile *hf = &env->files[handle];
    if (hf->fp) {
        int whence = (mode == 0) ? SEEK_SET : (mode == 1 ? SEEK_CUR : SEEK_END);
        if (fseek(hf->fp, (long)soff, whence) != 0) return 0;
        long p = ftell(hf->fp);
        hf->pos = p > 0 ? (uint32_t)p : 0u;
        return 1u;
    }
    int64_t np = (mode == 0) ? soff : (mode == 1 ? (int64_t)hf->pos + soff : (int64_t)hf->size + soff);
    if (np < 0) np = 0;
    if ((uint64_t)np > hf->size) np = (int64_t)hf->size;
    hf->pos = (uint32_t)np;
    return 1u;
}

u32 w2c_env_psz_host_fs_size(struct w2c_env *env, u32 handle) {
    if (handle & 0x40000000u) {
        uint32_t fstart = 0, fsize = 0;
        return rom_fid_bounds(env, handle & 0x3fffffffu, &fstart, &fsize) ? fsize : 0u;
    }
    if (handle < 1 || handle >= 64 || !env->files[handle].in_use) return 0;
    return env->files[handle].size;
}

u32 w2c_env_psz_host_fs_tell(struct w2c_env *env, u32 handle) {
    if (handle & 0x40000000u) return env->rom_seek_pos;
    if (handle < 1 || handle >= 64 || !env->files[handle].in_use) return 0;
    return env->files[handle].pos;
}

u32 w2c_env_psz_host_debug_flags(struct w2c_env *env) {
    u32 flags = 0u;
    if (env->dbg_one_hit) flags |= 1u;
    if (env->dbg_kill_wave) flags |= 2u;
    if (env->dbg_play_credits) flags |= 4u;
    return flags;
}

/* RecompAchievements Nintendo DS main RAM reader (0x000000..0x3fffff or 0x02000000..0x023fffff).
 * Maps DS ARM9 static RAM (0x02000000..0x0211e640) to g_arm9_mem and active Slot-0 overlay
 * (0x0211e640..0x02197f80) to the active overlay arena so rcheevos memory rules see real DS RAM. */
static uint32_t psz_ach_read_ds_ram(uint32_t address, uint8_t *buffer, uint32_t num_bytes, void *ud) {
    struct w2c_env *env = (struct w2c_env *)ud;
    if (!env || !env->game || !buffer || num_bytes == 0) return 0;
    uint32_t off = address;
    if (address >= 0x02000000u && address < 0x02400000u) {
        off = address - 0x02000000u;
    } else if (address >= 0x00400000u) {
        return 0;
    }
    if (off + num_bytes > 0x00400000u) return 0;
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    if (!m) return 0;
    const uint32_t arm9_cap = 0x0011e640u;
    const uint32_t ov0_cap  = 0x00079940u;
    if (off + num_bytes <= arm9_cap && env->arm9_arena_ptr != 0) {
        if ((uint64_t)env->arm9_arena_ptr + off + num_bytes > m->size) return 0;
        memcpy(buffer, m->data + env->arm9_arena_ptr + off, num_bytes);
        return num_bytes;
    }
    if (off >= arm9_cap && (off - arm9_cap) + num_bytes <= ov0_cap && env->active_ov0_ptr != 0) {
        uint32_t o = off - arm9_cap;
        if ((uint64_t)env->active_ov0_ptr + o + num_bytes > m->size) return 0;
        memcpy(buffer, m->data + env->active_ov0_ptr + o, num_bytes);
        return num_bytes;
    }
    memset(buffer, 0, num_bytes);
    return num_bytes;
}

u32 w2c_env_psz_host_overlay_load(struct w2c_env *env, u32 ov_id) {
    fprintf(stderr, "[OVERLAY] Activated statically-linked ov%03u\n", ov_id);
    if (env && env->game && ov_id <= 18u) {
        env->active_ov0_ptr = w2c_psz__game_psz_port_arena_ptr(env->game, ov_id + 1u);
    }
    switch (ov_id) {
    case 0:  rl_ach_presence("Title Screen"); break;
    case 4:  rl_ach_presence("Dairon City / Field"); rl_ach_event("entered_gameplay"); break;
    case 6:  rl_ach_presence("Ending & Credits"); rl_ach_event("beat_game"); break;
    case 11: rl_ach_presence("Character Creation"); break;
    case 12: rl_ach_presence("Dairon City Facility"); break;
    case 13: rl_ach_presence("Multi-Play Lobby"); break;
    case 14: rl_ach_presence("Main Menu"); break;
    case 17: rl_ach_presence("Story Cutscene"); break;
    case 19: rl_ach_presence("Boss: Dark Falz"); rl_ach_event("encounter_dark_falz"); break;
    case 20: rl_ach_presence("Boss: Reyburn"); rl_ach_event("encounter_reyburn"); break;
    case 21: rl_ach_presence("Boss: Octo Diablo"); rl_ach_event("encounter_octo_diablo"); break;
    case 22: rl_ach_presence("Boss: Chaos & Mobius"); rl_ach_event("encounter_chaos_mobius"); break;
    case 31: rl_ach_presence("Boss: Mother Trinity"); rl_ach_event("encounter_mother_trinity"); break;
    default: break;
    }
    return 1;
}

static void host_build_ext_save_path(const struct w2c_env *env, char *out, size_t cap) {
    const char *base = (env && env->save_path[0]) ? env->save_path : "psz_save.sav";
    const char *dot = strrchr(base, '.');
    const char *sl1 = strrchr(base, '/');
    const char *sl2 = strrchr(base, '\\');
    const char *sl = (sl1 && (!sl2 || sl1 > sl2)) ? sl1 : sl2;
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

static FILE *host_fopen_retry(const char *path, const char *mode) {
    FILE *f = NULL;
    for (int attempt = 0; attempt < 4; attempt++) {
        f = fopen(path, mode);
        if (f) return f;
        if (errno != EACCES && errno != EBUSY && errno != EAGAIN) break;
        SDL_Delay(15);
    }
    return NULL;
}

static void host_ensure_save_cache(struct w2c_env *env, int is_ext, const char *spath) {
    int *loaded = is_ext ? &env->save_ext_loaded : &env->save_pri_loaded;
    uint8_t *buf = is_ext ? env->save_ext_buf : env->save_pri_buf;
    size_t cap = is_ext ? sizeof(env->save_ext_buf) : sizeof(env->save_pri_buf);
    if (*loaded) return;
    memset(buf, 0xff, cap);
    FILE *f = host_fopen_retry(spath, "rb");
    if (f) {
        size_t n = fread(buf, 1, cap, f);
        fclose(f);
        if (!is_ext && n > 0 && !env->save_loaded_reported) {
            env->save_loaded_reported = 1;
            rl_ach_save_loaded();
        }
    }
    *loaded = 1;
}

u32 w2c_env_psz_host_save_read(struct w2c_env *env, u32 off, u32 dst_ptr, u32 len) {
    uint8_t *dst = mem_ptr(env, dst_ptr);
    if (!dst) return 0;
    char ext_path[1024];
    const char *spath;
    u32 foff;
    int is_ext = (off >= 0x10000u) ? 1 : 0;
    if (is_ext) {
        host_build_ext_save_path(env, ext_path, sizeof(ext_path));
        spath = ext_path;
        foff = off - 0x10000u;
    } else {
        spath = env->save_path[0] ? env->save_path : "psz_save.sav";
        foff = off;
    }
    /* Serve from RAM-cached save image (#100) so rapid 8-byte header/block reads never
     * suffer transient Windows Defender / OneDrive fopen() sharing lock failures. */
    host_ensure_save_cache(env, is_ext, spath);
    const uint8_t *buf = is_ext ? env->save_ext_buf : env->save_pri_buf;
    size_t cap = is_ext ? sizeof(env->save_ext_buf) : sizeof(env->save_pri_buf);
    if ((size_t)foff < cap) {
        size_t avail = cap - (size_t)foff;
        size_t cp = ((size_t)len <= avail) ? (size_t)len : avail;
        memcpy(dst, buf + foff, cp);
        if (cp < (size_t)len) memset(dst + cp, 0xff, (size_t)len - cp);
    } else {
        memset(dst, 0xff, len);
    }
    return len;
}

static void host_report_save_error_once(struct w2c_env *env, const char *spath, const char *reason) {
    static int s_warned = 0;
    HOST_LOG("[host] ERROR: Save write failed for '%s': %s\n", spath ? spath : "(null)", reason ? reason : "I/O error");
    /* Never block fullscreen windows on a modal message box (can hide behind fullscreen and freeze, #100). */
    if (!s_warned && env && env->win && !env->fullscreen && !env->verify_mode) {
        s_warned = 1;
        char msg[512];
        snprintf(msg, sizeof(msg),
                 "Unable to save your progress to:\n%s\n\nReason: %s\n\nCheck folder permissions or launch with --data <writable-dir>.",
                 spath ? spath : "psz_save.sav", reason ? reason : "read-only or inaccessible directory");
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Phantasy Star Zero - Save Error", msg, NULL);
    }
}

u32 w2c_env_psz_host_save_write(struct w2c_env *env, u32 off, u32 src_ptr, u32 len) {
    const uint8_t *src = mem_ptr(env, src_ptr);
    if (!src) return 0;
    char ext_path[1024];
    const char *spath;
    u32 foff;
    int init_pages;
    int is_ext = (off >= 0x10000u) ? 1 : 0;
    if (is_ext) {
        host_build_ext_save_path(env, ext_path, sizeof(ext_path));
        spath = ext_path;
        foff = off - 0x10000u;
        init_pages = 32; /* 128 KiB sidecar for Slots 4..15 */
    } else {
        spath = env->save_path[0] ? env->save_path : "psz_save.sav";
        foff = off;
        init_pages = 16; /* 64 KiB retail-compatible primary save */
    }
    host_ensure_save_cache(env, is_ext, spath);
    {
        uint8_t *buf = is_ext ? env->save_ext_buf : env->save_pri_buf;
        size_t cap = is_ext ? sizeof(env->save_ext_buf) : sizeof(env->save_pri_buf);
        if ((size_t)foff < cap) {
            size_t avail = cap - (size_t)foff;
            size_t cp = ((size_t)len <= avail) ? (size_t)len : avail;
            memcpy(buf + foff, src, cp);
        }
    }
    FILE *f = host_fopen_retry(spath, "r+b");
    if (!f) {
        f = host_fopen_retry(spath, "w+b");
        if (!f) {
            host_report_save_error_once(env, spath, strerror(errno));
            return 0;
        }
        uint8_t blank[4096];
        memset(blank, 0xff, sizeof(blank));
        for (int i = 0; i < init_pages; i++) {
            if (fwrite(blank, 1, sizeof(blank), f) != sizeof(blank)) {
                int e = errno;
                fclose(f);
                host_report_save_error_once(env, spath, strerror(e));
                return 0;
            }
        }
        if (fflush(f) != 0) {
            int e = errno;
            fclose(f);
            host_report_save_error_once(env, spath, strerror(e));
            return 0;
        }
    }
    if (fseek(f, (long)foff, SEEK_SET) != 0) {
        int e = errno;
        fclose(f);
        host_report_save_error_once(env, spath, strerror(e));
        return 0;
    }
    size_t n = fwrite(src, 1, len, f);
    int fl_err = (n != len || fflush(f) != 0);
    int e = errno;
    if (fclose(f) != 0) { fl_err = 1; e = errno; }
    if (fl_err) {
        host_report_save_error_once(env, spath, strerror(e));
        return 0;
    }
    return (u32)n;
}

u32 w2c_env_psz_host_touch_read(struct w2c_env *env, u32 out_ptr) {
    uint8_t *p = mem_ptr(env, out_ptr);
    if (!p) return 0;
    /* NitroSDK TPData: {x, y, touch, validity} where validity==0 is TP_VALIDITY_VALID */
    uint16_t vals[4] = { env->touch_x, env->touch_y, env->touch_down, 0 };
    memcpy(p, vals, sizeof(vals));
    return env->touch_down;
}

/* ---- Online Multi-Play (Mode 2 WM -> WebSocket relay) ---- */
u32 w2c_env_psz_host_net_host(struct w2c_env *env, u32 beacon_ptr, u32 beacon_len) {
    const uint8_t *b = beacon_ptr ? mem_ptr(env, beacon_ptr) : NULL;
    return (u32)psz_ws_host(b, beacon_len);
}

u32 w2c_env_psz_host_net_scan(struct w2c_env *env) {
    (void)env;
    return (u32)psz_ws_scan();
}

u32 w2c_env_psz_host_net_join(struct w2c_env *env, u32 room_idx) {
    (void)env;
    return (u32)psz_ws_join(room_idx);
}

void w2c_env_psz_host_net_disconnect(struct w2c_env *env) {
    (void)env;
    psz_ws_disconnect();
}

void w2c_env_psz_host_net_set_entry(struct w2c_env *env, u32 allow) {
    (void)env;
    psz_ws_set_entry(allow != 0u);
}

u32 w2c_env_psz_host_net_send(struct w2c_env *env, u32 buf_ptr, u32 len) {
    const uint8_t *p = mem_ptr(env, buf_ptr);
    if (!p || len == 0) return (u32)-1;
    return (u32)psz_ws_send_binary(p, len);
}

u32 w2c_env_psz_host_net_poll(struct w2c_env *env, u32 out_ptr, u32 max_len) {
    uint8_t *p = mem_ptr(env, out_ptr);
    if (!p || max_len == 0) return 0;
    return (u32)psz_ws_poll_event(p, max_len);
}

/* ---- DS Audio Engine (NitroSDK NNS_Snd -> SDL2 Audio + psz_audio.h) ---- */
static void psz_sdl_audio_cb(void *userdata, Uint8 *stream, int len) {
    (void)userdata;
    int num_frames = len / 4; /* stereo S16 = 4 bytes/frame */
    if (num_frames > 0) {
        psz_audio_mix_s16((int16_t *)stream, num_frames);
    }
}

static void host_audio_lock(struct w2c_env *env) {
    if (env && env->audio_dev) SDL_LockAudioDevice(env->audio_dev);
}
static void host_audio_unlock(struct w2c_env *env) {
    if (env && env->audio_dev) SDL_UnlockAudioDevice(env->audio_dev);
}

static void host_audio_open_sdl(struct w2c_env *env) {
    if (!env || env->audio_dev) return;
    SDL_AudioSpec want, have;
    memset(&want, 0, sizeof(want));
    want.freq     = PSZ_AUDIO_RATE;
    want.format   = AUDIO_S16SYS;
    want.channels = 2;
    want.samples  = 1024;
    want.callback = psz_sdl_audio_cb;
    want.userdata = env;
    SDL_AudioDeviceID dev = SDL_OpenAudioDevice(NULL, 0, &want, &have, 0);
    if (dev) {
        env->audio_dev = dev;
        SDL_PauseAudioDevice(dev, 0);
        HOST_LOG("[audio] SDL2 Audio opened: %d Hz, %d ch, %d samples/buf\n",
                 have.freq, have.channels, have.samples);
    } else {
        HOST_LOG("[audio] SDL_OpenAudioDevice unavailable (%s); continuing silent.\n", SDL_GetError());
    }
}

void w2c_env_psz_host_snd_init(struct w2c_env *env) {
    host_audio_lock(env);
    psz_audio_init_state();
    g_audio.user_muted = env->audio_muted;
    g_audio.user_vol = (float)env->audio_vol_pct / 100.0f;
    host_audio_unlock(env);
}

u32 w2c_env_psz_host_snd_open_sdat(struct w2c_env *env, u32 slot, u32 path_ptr) {
    const char *raw = (const char *)mem_ptr(env, path_ptr);
    if (!raw) return 0;
    const char *rel = raw;
    if (strncmp(rel, "rom:", 4) == 0) rel += 4;
    while (*rel == '/') rel++;

    int ok = 0;
    if (env->rom_buf) {
        int fid = nds_fnt_find_file_id(env, rel);
        uint32_t fstart = 0, fsize = 0;
        if (fid >= 0 && rom_fid_bounds(env, (uint32_t)fid, &fstart, &fsize)) {
            host_audio_lock(env);
            ok = psz_audio_load_sdat_mem((int)slot, rel, env->rom_buf + fstart, fsize, 0);
            host_audio_unlock(env);
        }
    } else {
        char full[1088];
        snprintf(full, sizeof(full), "%s/files/%s", env->extracted_dir, rel);
        FILE *f = fopen(full, "rb");
        if (f) {
            fseek(f, 0, SEEK_END);
            long sz = ftell(f);
            fseek(f, 0, SEEK_SET);
            if (sz > 0x40) {
                uint8_t *buf = (uint8_t *)malloc((size_t)sz);
                if (buf && fread(buf, 1, (size_t)sz, f) == (size_t)sz) {
                    host_audio_lock(env);
                    ok = psz_audio_load_sdat_mem((int)slot, rel, buf, (uint32_t)sz, 1);
                    host_audio_unlock(env);
                    if (!ok) free(buf);
                } else {
                    free(buf);
                }
            }
            fclose(f);
        }
    }
    if (ok) {
        HOST_LOG("[audio] SDAT slot %u loaded: %s\n", slot, rel);
    } else {
        HOST_LOG("[audio] SDAT slot %u FAILED: %s\n", slot, rel);
    }
    return (u32)ok;
}

void w2c_env_psz_host_snd_select_sdat(struct w2c_env *env, u32 slot) {
    if (slot < PSZ_AUDIO_MAX_SDATS) {
        host_audio_lock(env);
        g_audio.cur_sdat = (int)slot;
        host_audio_unlock(env);
    }
}

u32 w2c_env_psz_host_snd_play_seq(struct w2c_env *env, u32 handle, u32 seq_no) {
    host_audio_lock(env);
    int ok = psz_audio_start_seq(handle, seq_no);
    char sdat_name[128];
    snprintf(sdat_name, sizeof(sdat_name), "%s", g_audio.last_bgm_sdat);
    host_audio_unlock(env);
    if (ok) {
        HOST_LOG("[audio] BGM start: sdat=%s seq=%u\n", sdat_name, seq_no);
    } else {
        HOST_LOG("[audio] BGM FAILED: slot=%d seq=%u\n", g_audio.cur_sdat, seq_no);
    }
    return (u32)ok;
}

u32 w2c_env_psz_host_snd_play_seqarc(struct w2c_env *env, u32 handle, u32 arc_no, u32 idx) {
    host_audio_lock(env);
    int ok = psz_audio_start_seqarc(handle, arc_no, idx);
    host_audio_unlock(env);
    return (u32)ok;
}

u32 w2c_env_psz_host_snd_play_strm(struct w2c_env *env, u32 handle, u32 strm_no, u32 start_pos) {
    host_audio_lock(env);
    int ok = psz_audio_start_strm(handle, strm_no, start_pos);
    host_audio_unlock(env);
    if (ok) {
        HOST_LOG("[audio] STRM start: strm=%u\n", strm_no);
    }
    return (u32)ok;
}

void w2c_env_psz_host_snd_stop(struct w2c_env *env, u32 handle, u32 fade_frames) {
    host_audio_lock(env);
    psz_audio_stop_handle(handle, (int)fade_frames);
    host_audio_unlock(env);
}

void w2c_env_psz_host_snd_stop_all(struct w2c_env *env, u32 fade_frames) {
    host_audio_lock(env);
    psz_audio_stop_all((int)fade_frames);
    host_audio_unlock(env);
}

void w2c_env_psz_host_snd_set_vol(struct w2c_env *env, u32 handle, u32 vol, u32 fade_frames) {
    host_audio_lock(env);
    if ((int)fade_frames > 0) psz_audio_move_vol(handle, (int)vol, (int)fade_frames);
    else                      psz_audio_set_vol(handle, (int)vol);
    host_audio_unlock(env);
}

void w2c_env_psz_host_snd_set_pan(struct w2c_env *env, u32 handle, u32 track_mask, u32 pan) {
    host_audio_lock(env);
    psz_audio_set_pan(handle, track_mask, (int)pan);
    host_audio_unlock(env);
}

void w2c_env_psz_host_snd_set_master_vol(struct w2c_env *env, u32 vol) {
    int v = (int)vol;
    if (v < 0) v = 0;
    if (v > 127) v = 127;
    host_audio_lock(env);
    g_audio.master_vol = (float)v / 127.0f;
    host_audio_unlock(env);
}

u32 w2c_env_psz_host_snd_is_active(struct w2c_env *env, u32 handle) {
    host_audio_lock(env);
    int act = psz_audio_is_active(handle);
    host_audio_unlock(env);
    return (u32)act;
}

u32 w2c_env_psz_host_snd_var(struct w2c_env *env, u32 handle, u32 var_no, u32 write_flag, u32 val) {
    int16_t res = 0;
    host_audio_lock(env);
    if (write_flag) psz_audio_write_var(handle, (int)var_no, (int16_t)val);
    else            res = psz_audio_read_var(handle, (int)var_no);
    host_audio_unlock(env);
    return (u32)(int32_t)res;
}

u32 w2c_env_psz_host_fps_mode(struct w2c_env *env) {
    if (env->verify_mode && !env->verify_fps60) return 30u;
    if (env->fps_mode == 60 && env->fps60_backoff_frames > 0) return 30u;
    return (env->fps_mode == 60) ? 60u : 30u;
}

/* ---- Data directory, settings.ini, and First-Boot Easy Install helpers ---- */
static void ensure_dir_recursive(const char *path) {
    if (!path || !path[0]) return;
    char tmp[1024];
    snprintf(tmp, sizeof(tmp), "%s", path);
    size_t len = strlen(tmp);
    while (len > 1 && (tmp[len - 1] == '/' || tmp[len - 1] == '\\')) tmp[--len] = '\0';
    for (char *p = tmp + 1; *p; p++) {
        if (*p == '/' || *p == '\\') {
#ifdef _WIN32
            if (p == tmp + 2 && tmp[1] == ':') continue;
#endif
            char saved = *p;
            *p = '\0';
            psz_mkdir(tmp);
            *p = saved;
        }
    }
    psz_mkdir(tmp);
}

static void resolve_data_dir(const char *cli_data, char *out, size_t cap) {
    if (cli_data && cli_data[0]) {
        snprintf(out, cap, "%s", cli_data);
    } else {
        const char *rl_data = getenv("RECOMPLAUNCHER_DATA");
        if (rl_data && rl_data[0]) {
            snprintf(out, cap, "%s", rl_data);
        } else {
#ifdef _WIN32
            const char *la = getenv("LOCALAPPDATA");
            if (la && la[0]) {
                snprintf(out, cap, "%s\\DashGL\\PhantasyStarZero", la);
            } else {
                snprintf(out, cap, ".");
            }
#elif defined(__APPLE__)
            const char *home = getenv("HOME");
            if (home && home[0]) {
                snprintf(out, cap, "%s/Library/Application Support/DashGL/PhantasyStarZero", home);
            } else {
                snprintf(out, cap, ".");
            }
#else
            const char *xdg = getenv("XDG_DATA_HOME");
            const char *home = getenv("HOME");
            if (xdg && xdg[0]) {
                snprintf(out, cap, "%s/DashGL/PhantasyStarZero", xdg);
            } else if (home && home[0]) {
                snprintf(out, cap, "%s/.local/share/DashGL/PhantasyStarZero", home);
            } else {
                snprintf(out, cap, ".");
            }
#endif
        }
    }
    size_t len = strlen(out);
    while (len > 1 && (out[len - 1] == '/' || out[len - 1] == '\\')) out[--len] = '\0';
    ensure_dir_recursive(out);
    char sub[1024];
    snprintf(sub, sizeof(sub), "%s/saves", out);
    ensure_dir_recursive(sub);
    snprintf(sub, sizeof(sub), "%s/logs", out);
    ensure_dir_recursive(sub);
}

static void trim_ws(char *s) {
    char *p = s;
    while (*p && isspace((unsigned char)*p)) p++;
    if (p != s) memmove(s, p, strlen(p) + 1);
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
}

static void load_settings_ini(struct w2c_env *env) {
    if (!env->settings_path[0]) return;
    FILE *f = fopen(env->settings_path, "r");
    if (!f) return;
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        trim_ws(line);
        if (!line[0] || line[0] == '#' || line[0] == ';' || line[0] == '[') continue;
        char *eq = strchr(line, '=');
        if (!eq) continue;
        *eq = '\0';
        char *k = line;
        char *v = eq + 1;
        trim_ws(k);
        trim_ws(v);
        if (strcasecmp(k, "layout") == 0) {
            if (strcasecmp(v, "single") == 0) env->screen_mode = PSZ_LAYOUT_SINGLE;
            else if (strcasecmp(v, "horizontal") == 0 || strcasecmp(v, "side") == 0) env->screen_mode = PSZ_LAYOUT_DUAL_HORIZ;
            else if (strcasecmp(v, "vertical") == 0) env->screen_mode = PSZ_LAYOUT_DUAL_VERT;
        } else if (strcasecmp(k, "aspect") == 0) {
            if (strcasecmp(v, "4:3") == 0 || strcasecmp(v, "4_3") == 0) env->aspect_mode = PSZ_ASPECT_4_3;
            else if (strcasecmp(v, "16:10") == 0 || strcasecmp(v, "16_10") == 0) env->aspect_mode = PSZ_ASPECT_16_10;
            else if (strcasecmp(v, "16:9") == 0 || strcasecmp(v, "16_9") == 0) env->aspect_mode = PSZ_ASPECT_16_9;
            else if (strcasecmp(v, "21:9") == 0 || strcasecmp(v, "21_9") == 0) env->aspect_mode = PSZ_ASPECT_21_9;
            else env->aspect_mode = PSZ_ASPECT_FIT;
        } else if (strcasecmp(k, "widescreen") == 0) {
            int ws = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
            env->aspect_mode = ws ? PSZ_ASPECT_FIT : PSZ_ASPECT_4_3;
        } else if (strcasecmp(k, "hud_prompts") == 0) {
            env->hud_prompts = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "controller_style") == 0) {
            if (strcasecmp(v, "playstation") == 0 || strcasecmp(v, "ps") == 0) env->controller_style = PSZ_CTRL_PLAYSTATION;
            else if (strcasecmp(v, "xbox") == 0) env->controller_style = PSZ_CTRL_XBOX;
            else if (strcasecmp(v, "switch") == 0 || strcasecmp(v, "nintendo") == 0) env->controller_style = PSZ_CTRL_SWITCH;
            else if (strcasecmp(v, "positional") == 0 || strcasecmp(v, "nsew") == 0) env->controller_style = PSZ_CTRL_POSITIONAL;
            else if (strcasecmp(v, "keyboard") == 0) env->controller_style = PSZ_CTRL_KEYBOARD;
            else env->controller_style = PSZ_CTRL_AUTO;
        } else if (strcasecmp(k, "confirm_south") == 0) {
            env->confirm_south = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
            env->confirm_south_set = 1;
        } else if (strcasecmp(k, "live_menu_walk") == 0) {
            env->live_menu_walk = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "cam_auto_follow") == 0) {
            env->cam_auto_follow = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "cam_rstick_sens") == 0) {
            int cs = atoi(v);
            if (cs >= 50 && cs <= 200) env->cam_rstick_sens = cs;
        } else if (strcasecmp(k, "skip_intro") == 0) {
            env->skip_intro = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "setup_complete") == 0) {
            env->setup_complete = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "fullscreen") == 0) {
            env->fullscreen = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "res_scale") == 0) {
            int s = atoi(v);
            if (s >= 1 && s <= GX_MAX_SCALE) env->res_scale = s;
        } else if (strcasecmp(k, "fps") == 0) {
            int f = atoi(v);
            env->fps_mode = (f >= 60) ? 60 : 30;
        } else if (strcasecmp(k, "show_fps") == 0) {
            env->show_fps = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "renderer") == 0 || strcasecmp(k, "graphics_api") == 0) {
            env->gpu_backend = psz_gpu_id_from_str(v);
        } else if (strcasecmp(k, "font_mode") == 0 || strcasecmp(k, "font") == 0) {
            env->font_mode = (strcasecmp(v, "clean") == 0 || strcasecmp(v, "ocr") == 0 || strcmp(v, "1") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "volume") == 0) {
            int vol = atoi(v);
            if (vol < 0) vol = 0;
            if (vol > 100) vol = 100;
            env->audio_vol_pct = vol;
        } else if (strcasecmp(k, "mute") == 0) {
            env->audio_muted = (strcasecmp(v, "true") == 0 || strcmp(v, "1") == 0 || strcasecmp(v, "yes") == 0) ? 1 : 0;
        } else if (strcasecmp(k, "net_server") == 0 && v[0]) {
            psz_ws_set_server(v);
        }
    }
    fclose(f);
}

static void save_settings_ini(const struct w2c_env *env) {
    if (!env->settings_path[0]) return;
    FILE *f = fopen(env->settings_path, "w");
    if (!f) return;
    const char *layout_str = (env->screen_mode == PSZ_LAYOUT_SINGLE) ? "single"
                           : (env->screen_mode == PSZ_LAYOUT_DUAL_HORIZ ? "horizontal" : "vertical");
    const char *ctrl_str = (env->controller_style == PSZ_CTRL_PLAYSTATION) ? "playstation"
                         : (env->controller_style == PSZ_CTRL_XBOX ? "xbox"
                         : (env->controller_style == PSZ_CTRL_SWITCH ? "switch"
                         : (env->controller_style == PSZ_CTRL_POSITIONAL ? "positional"
                         : (env->controller_style == PSZ_CTRL_KEYBOARD ? "keyboard" : "auto"))));
    const char *aspect_str = (env->aspect_mode == PSZ_ASPECT_4_3) ? "4:3"
                           : (env->aspect_mode == PSZ_ASPECT_16_10 ? "16:10"
                           : (env->aspect_mode == PSZ_ASPECT_16_9 ? "16:9"
                           : (env->aspect_mode == PSZ_ASPECT_21_9 ? "21:9" : "fit")));
    fprintf(f, "# Phantasy Star Zero Settings\n");
    fprintf(f, "layout = %s\n", layout_str);
    fprintf(f, "aspect = %s\n", aspect_str);
    fprintf(f, "hud_prompts = %s\n", env->hud_prompts ? "true" : "false");
    fprintf(f, "controller_style = %s\n", ctrl_str);
    fprintf(f, "confirm_south = %s\n", env->confirm_south ? "true" : "false");
    fprintf(f, "live_menu_walk = %s\n", env->live_menu_walk ? "true" : "false");
    fprintf(f, "cam_auto_follow = %s\n", env->cam_auto_follow ? "true" : "false");
    fprintf(f, "cam_rstick_sens = %d\n", (env->cam_rstick_sens >= 50 && env->cam_rstick_sens <= 200) ? env->cam_rstick_sens : 100);
    fprintf(f, "skip_intro = %s\n", env->skip_intro ? "true" : "false");
    fprintf(f, "setup_complete = %s\n", env->setup_complete ? "true" : "false");
    fprintf(f, "fullscreen = %s\n", env->fullscreen ? "true" : "false");
    fprintf(f, "res_scale = %d\n", (env->res_scale >= 1 && env->res_scale <= GX_MAX_SCALE) ? env->res_scale : 2);
    fprintf(f, "fps = %d\n", (env->fps_mode == 60) ? 60 : 30);
    fprintf(f, "show_fps = %s\n", env->show_fps ? "true" : "false");
    fprintf(f, "renderer = %s\n", psz_gpu_id_to_ini(env->gpu_backend));
    fprintf(f, "font_mode = %s\n", env->font_mode ? "clean" : "classic");
    fprintf(f, "volume = %d\n", (env->audio_vol_pct >= 0 && env->audio_vol_pct <= 100) ? env->audio_vol_pct : 100);
    fprintf(f, "mute = %s\n", env->audio_muted ? "true" : "false");
    fprintf(f, "net_server = %s\n", psz_ws_get_server());
    fclose(f);
}

/* Validate a .nds file as Phantasy Star 0 (USA) [C24E].
 * Returns 0 on success, PSZ_EXIT_NO_ROM / PSZ_EXIT_WRONG_ROM / PSZ_EXIT_BAD_ROM on error.
 */
static int validate_nds_rom(const char *path, char *err_buf, size_t err_cap) {
    struct stat st;
    if (!path || !path[0] || stat(path, &st) != 0) {
        snprintf(err_buf, err_cap, "ROM file not found: %s", path ? path : "(none)");
        return PSZ_EXIT_NO_ROM;
    }
    if (st.st_size < 0x100000) {
        snprintf(err_buf, err_cap, "File is too small to be a Phantasy Star 0 Nintendo DS ROM (%lld bytes).",
                 (long long)st.st_size);
        return PSZ_EXIT_WRONG_ROM;
    }
    FILE *f = fopen(path, "rb");
    if (!f) {
        snprintf(err_buf, err_cap, "Cannot open ROM file: %s (%s)", path, strerror(errno));
        return PSZ_EXIT_NO_ROM;
    }
    uint8_t hdr[0x170];
    size_t nr = fread(hdr, 1, sizeof(hdr), f);
    fclose(f);
    if (nr != sizeof(hdr)) {
        snprintf(err_buf, err_cap, "Failed to read Nintendo DS ROM header from %s.", path);
        return PSZ_EXIT_BAD_ROM;
    }

    char code[5];
    for (int i = 0; i < 4; i++) {
        uint8_t c = hdr[0x0c + i];
        code[i] = (c >= 0x20 && c < 0x7f) ? (char)c : '?';
    }
    code[4] = '\0';

    if (memcmp(hdr + 0x0c, "C24E", 4) != 0) {
        if (memcmp(hdr + 0x0c, "C24P", 4) == 0) {
            snprintf(err_buf, err_cap,
                     "This is the European version (game code C24P). "
                     "This port requires the USA release (game code C24E — Phantasy Star 0 (USA).nds).");
        } else if (memcmp(hdr + 0x0c, "C24J", 4) == 0) {
            snprintf(err_buf, err_cap,
                     "This is the Japanese version (game code C24J). "
                     "This port requires the USA release (game code C24E — Phantasy Star 0 (USA).nds).");
        } else {
            snprintf(err_buf, err_cap,
                     "Unsupported ROM (detected game code '%s'). "
                     "This port requires Phantasy Star 0 (USA) (game code C24E).", code);
        }
        return PSZ_EXIT_WRONG_ROM;
    }

    uint32_t arm9_off  = rd32(hdr, 0x20);
    uint32_t arm9_size = rd32(hdr, 0x2c);
    uint32_t ov9_off   = rd32(hdr, 0x50);
    uint32_t ov9_sz    = rd32(hdr, 0x54);
    if (arm9_size == 0 || (uint64_t)arm9_off + arm9_size > (uint64_t)st.st_size ||
        ov9_sz < 32u * 32u || (uint64_t)ov9_off + ov9_sz > (uint64_t)st.st_size) {
        snprintf(err_buf, err_cap,
                 "ROM header tables are out of bounds (corrupt or truncated .nds dump).");
        return PSZ_EXIT_BAD_ROM;
    }
    return 0;
}

static int install_rom_to_data_dir(const char *src_path, const char *dst_path) {
    char tmp_path[1088];
    snprintf(tmp_path, sizeof(tmp_path), "%s.tmp", dst_path);
    psz_unlink(tmp_path);
#ifdef _WIN32
    if (!CopyFileA(src_path, tmp_path, FALSE)) {
        psz_unlink(tmp_path);
        return -1;
    }
    if (!MoveFileExA(tmp_path, dst_path, MOVEFILE_REPLACE_EXISTING)) {
        psz_unlink(tmp_path);
        return -1;
    }
    return 0;
#elif defined(__APPLE__)
    int rc = copyfile(src_path, tmp_path, NULL, COPYFILE_CLONE | COPYFILE_DATA | COPYFILE_UNLINK);
    if (rc != 0) {
        psz_unlink(tmp_path);
        return -1;
    }
    if (rename(tmp_path, dst_path) != 0) {
        psz_unlink(tmp_path);
        return -1;
    }
    return 0;
#else
    FILE *in = fopen(src_path, "rb");
    if (!in) return -1;
    FILE *out_f = fopen(tmp_path, "wb");
    if (!out_f) { fclose(in); return -1; }
    uint8_t buf[65536];
    size_t n;
    int ok = 1;
    while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
        if (fwrite(buf, 1, n, out_f) != n) { ok = 0; break; }
    }
    if (ferror(in)) ok = 0;
    fclose(in);
    if (fclose(out_f) != 0) ok = 0;
    if (!ok || rename(tmp_path, dst_path) != 0) {
        psz_unlink(tmp_path);
        return -1;
    }
    return 0;
#endif
}

static void get_exe_dir(char *out, size_t cap) {
#ifdef _WIN32
    DWORD n = GetModuleFileNameA(NULL, out, (DWORD)cap);
    if (n > 0 && n < cap) {
        char *s1 = strrchr(out, '\\');
        char *s2 = strrchr(out, '/');
        char *slash = (s1 > s2) ? s1 : s2;
        if (slash) *slash = '\0';
        else snprintf(out, cap, ".");
    } else {
        snprintf(out, cap, ".");
    }
#elif defined(__APPLE__)
    uint32_t sz = (uint32_t)cap;
    if (_NSGetExecutablePath(out, &sz) == 0) {
        char realp[PATH_MAX];
        if (realpath(out, realp)) {
            snprintf(out, cap, "%s", realp);
        }
        char *slash = strrchr(out, '/');
        if (slash) *slash = '\0';
        else snprintf(out, cap, ".");
    } else {
        snprintf(out, cap, ".");
    }
#else
    ssize_t n = readlink("/proc/self/exe", out, cap - 1);
    if (n > 0) {
        out[n] = '\0';
        char *slash = strrchr(out, '/');
        if (slash) *slash = '\0';
        else snprintf(out, cap, ".");
    } else {
        snprintf(out, cap, ".");
    }
#endif
}

static int try_autodetect_rom(const struct w2c_env *env, char *out_path, size_t cap) {
    char exe_dir[1024];
    get_exe_dir(exe_dir, sizeof(exe_dir));

    char cands[8][1088];
    int n = 0;
    /* 1. Previously installed ROM in user data folder */
    snprintf(cands[n++], sizeof(cands[0]), "%s/Phantasy Star 0 (USA).nds", env->data_dir);
    /* 2. Current working directory */
    snprintf(cands[n++], sizeof(cands[0]), "Phantasy Star 0 (USA).nds");
    snprintf(cands[n++], sizeof(cands[0]), "psz-us.nds");
    snprintf(cands[n++], sizeof(cands[0]), "assets/psz-us.nds");
    /* 3. Beside executable (and beside .app bundle if running from *.app/Contents/MacOS/) */
    snprintf(cands[n++], sizeof(cands[0]), "%s/Phantasy Star 0 (USA).nds", exe_dir);
    snprintf(cands[n++], sizeof(cands[0]), "%s/psz-us.nds", exe_dir);
    snprintf(cands[n++], sizeof(cands[0]), "%s/../../../Phantasy Star 0 (USA).nds", exe_dir);
    snprintf(cands[n++], sizeof(cands[0]), "%s/../../../psz-us.nds", exe_dir);

    char err[256];
    for (int i = 0; i < n; i++) {
        if (validate_nds_rom(cands[i], err, sizeof(err)) == 0) {
            snprintf(out_path, cap, "%s", cands[i]);
            return 1;
        }
    }
    return 0;
}

/* Load directly from a raw .nds ROM (zero BIOS, zero pre-extraction!) */
static int load_from_nds_rom(struct w2c_env *env) {
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    FILE *f = fopen(env->rom_path, "rb");
    if (!f) {
        HOST_LOG("[host] ERROR: cannot open ROM %s\n", env->rom_path);
        return PSZ_EXIT_NO_ROM;
    }
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0x4000) { fclose(f); return PSZ_EXIT_BAD_ROM; }
    env->rom_buf = (uint8_t *)malloc((size_t)sz);
    if (!env->rom_buf) { fclose(f); return PSZ_EXIT_BAD_ROM; }
    if (fread(env->rom_buf, 1, (size_t)sz, f) != (size_t)sz) { fclose(f); return PSZ_EXIT_BAD_ROM; }
    fclose(f);
    env->rom_size = (size_t)sz;

    uint32_t arm9_off  = rd32(env->rom_buf, 0x20);
    uint32_t arm9_ram  = rd32(env->rom_buf, 0x28);
    uint32_t arm9_size = rd32(env->rom_buf, 0x2c);
    env->fnt_off       = rd32(env->rom_buf, 0x40);
    env->fnt_sz        = rd32(env->rom_buf, 0x44);
    env->fat_off       = rd32(env->rom_buf, 0x48);
    env->fat_sz        = rd32(env->rom_buf, 0x4c);
    uint32_t ov9_off   = rd32(env->rom_buf, 0x50);
    uint32_t ov9_sz    = rd32(env->rom_buf, 0x54);
    uint32_t num_ov    = ov9_sz / 32u;

    HOST_LOG("[host] Direct .nds ROM mode: %s (%.1f MiB, %u overlays, zero BIOS)\n",
             env->rom_path, (double)env->rom_size / (1024.0 * 1024.0), num_ov);

    /* 1. Copy DS ROM header -> 0x027ffe00 */
    memcpy(m->data + DS_HEADER_BASE, env->rom_buf, 0x170);

    /* 2. BLZ-decompress ARM9 binary into arena 0 (clamp to static ROM size 0x101880 so
     *    appended ITCM/DTCM autoload bytes never spill into ARM9 .bss at 0x02101880!) */
    u32 a0_ptr = w2c_psz__game_psz_port_arena_ptr(env->game, 0);
    u32 a0_rsz = w2c_psz__game_psz_port_arena_rom_size(env->game, 0);
    u32 a0_tsz = w2c_psz__game_psz_port_arena_total_size(env->game, 0);
    memset(m->data + a0_ptr, 0, a0_tsz);
    const uint8_t *raw_arm9 = env->rom_buf + arm9_off;
    size_t dec_arm9_len = arm9_size;
    uint8_t *dec_arm9 = NULL;
    /* Locate NitroSDK moduleParams magic 0xdec00621 for compressedStaticEnd */
    uint32_t comp_end = 0;
    for (uint32_t k = 0x20; k + 0x20 < arm9_size && k < 0x4000; k += 4) {
        if (rd32(raw_arm9, k) == 0xdec00621u) {
            comp_end = rd32(raw_arm9, k - 0x10);
            break;
        }
    }
    if (comp_end > arm9_ram) {
        size_t clen = ((comp_end - arm9_ram) <= arm9_size) ? (size_t)(comp_end - arm9_ram) : (size_t)arm9_size;
        dec_arm9 = blz_decompress(raw_arm9, clen, &dec_arm9_len);
    } else {
        dec_arm9 = (uint8_t *)malloc(arm9_size);
        if (dec_arm9) memcpy(dec_arm9, raw_arm9, arm9_size);
    }
    if (!dec_arm9 || dec_arm9_len < a0_rsz || a0_rsz > a0_tsz) {
        HOST_LOG("[host] ERROR: ARM9 BLZ decompress failed (got %zu, need %u)\n", dec_arm9_len, a0_rsz);
        free(dec_arm9);
        return PSZ_EXIT_BAD_ROM;
    }
    memcpy(m->data + a0_ptr, dec_arm9, a0_rsz);
    free(dec_arm9);
    w2c_psz__game_psz_port_set_arena_meta(env->game, 0u, a0_rsz, a0_tsz - a0_rsz, 0u, 0u);

    /* 3. BLZ-decompress all 32 overlays -> arenas 1..32 and record exact ROM metadata */
    u32 count = w2c_psz__game_psz_port_arena_count(env->game);
    for (uint32_t i = 0; i < num_ov && (i + 1u) < count; i++) {
        uint32_t oid    = rd32(env->rom_buf, ov9_off + i * 32u + 0);
        uint32_t rsz    = rd32(env->rom_buf, ov9_off + i * 32u + 8);
        uint32_t bsz    = rd32(env->rom_buf, ov9_off + i * 32u + 12);
        uint32_t ctor_s = rd32(env->rom_buf, ov9_off + i * 32u + 16);
        uint32_t ctor_e = rd32(env->rom_buf, ov9_off + i * 32u + 20);
        uint32_t fid    = rd32(env->rom_buf, ov9_off + i * 32u + 24);
        uint32_t flags  = rd32(env->rom_buf, ov9_off + i * 32u + 28);
        if (oid + 1u >= count) continue;
        u32 ptr = w2c_psz__game_psz_port_arena_ptr(env->game, oid + 1u);
        u32 tsz = w2c_psz__game_psz_port_arena_total_size(env->game, oid + 1u);
        if ((uint64_t)rsz + bsz > tsz) {
            HOST_LOG("[host] ERROR: ov%03u exceeds arena capacity (%u + %u > %u)\n", oid, rsz, bsz, tsz);
            return PSZ_EXIT_BAD_ROM;
        }
        memset(m->data + ptr, 0, tsz);
        if ((uint64_t)env->fat_off + (uint64_t)(fid + 1u) * 8u > env->rom_size) {
            return PSZ_EXIT_BAD_ROM;
        }
        uint32_t fo = rd32(env->rom_buf, env->fat_off + fid * 8u);
        uint32_t fe = rd32(env->rom_buf, env->fat_off + fid * 8u + 4u);
        if (fo > fe || fe > env->rom_size) {
            return PSZ_EXIT_BAD_ROM;
        }
        const uint8_t *raw_ov = env->rom_buf + fo;
        size_t raw_len = fe - fo;
        if (flags & 0x01000000u) {
            uint32_t csz = flags & 0x00ffffffu;
            size_t dlen = 0;
            uint8_t *dec = blz_decompress(raw_ov, csz <= raw_len ? csz : raw_len, &dlen);
            if (!dec || dlen < rsz) {
                HOST_LOG("[host] ERROR: ov%03u BLZ decompress failed (%zu < %u)\n", oid, dlen, rsz);
                free(dec);
                return PSZ_EXIT_BAD_ROM;
            }
            memcpy(m->data + ptr, dec, rsz);
            free(dec);
        } else {
            memcpy(m->data + ptr, raw_ov, rsz <= raw_len ? rsz : raw_len);
        }
        w2c_psz__game_psz_port_set_arena_meta(env->game, oid + 1u, rsz, bsz, ctor_s, ctor_e);
    }
    return 0;
}

/* Load extracted ROM arenas + header directly into linear memory (--rom-dir fallback) */
static int load_rom_arenas(struct w2c_env *env) {
    wasm_rt_memory_t *m = w2c_psz__game_memory(env->game);
    int rc = 0;
    if (env->rom_path[0] != '\0') {
        rc = load_from_nds_rom(env);
    } else {
        u32 count = w2c_psz__game_psz_port_arena_count(env->game);
        HOST_LOG("[host] Loading %u ROM arenas from %s (linear mem = %llu MiB)...\n",
                 count, env->extracted_dir, (unsigned long long)(m->size >> 20));
        /* Optional overlays.yaml parse for exact bss_size / ctor_start / ctor_end */
        u32 ov_bss[32], ov_cs[32], ov_ce[32];
        memset(ov_bss, 0, sizeof(ov_bss));
        memset(ov_cs, 0, sizeof(ov_cs));
        memset(ov_ce, 0, sizeof(ov_ce));
        {
            char ypath[1088];
            snprintf(ypath, sizeof(ypath), "%s/arm9_overlays/overlays.yaml", env->extracted_dir);
            FILE *yf = fopen(ypath, "r");
            if (yf) {
                char line[256];
                int cur_id = -1;
                while (fgets(line, sizeof(line), yf)) {
                    trim_ws(line);
                    if (strncmp(line, "- id:", 5) == 0) {
                        cur_id = atoi(line + 5);
                    } else if (cur_id >= 0 && cur_id < 32) {
                        if (strncmp(line, "bss_size:", 9) == 0) ov_bss[cur_id] = (u32)strtoul(line + 9, NULL, 0);
                        else if (strncmp(line, "ctor_start:", 11) == 0) ov_cs[cur_id] = (u32)strtoul(line + 11, NULL, 0);
                        else if (strncmp(line, "ctor_end:", 9) == 0) ov_ce[cur_id] = (u32)strtoul(line + 9, NULL, 0);
                    }
                }
                fclose(yf);
            }
        }
        for (u32 i = 0; i < count && i < 33; i++) {
            u32 ptr = w2c_psz__game_psz_port_arena_ptr(env->game, i);
            u32 tsz = w2c_psz__game_psz_port_arena_total_size(env->game, i);
            if ((uint64_t)ptr + tsz > m->size) return PSZ_EXIT_BAD_ROM;
            memset(m->data + ptr, 0, tsz);
            char path[1088];
            snprintf(path, sizeof(path), "%s/%s", env->extracted_dir, k_arena_files[i]);
            FILE *f = fopen(path, "rb");
            if (!f) { HOST_LOG("[host] ERROR: cannot open %s\n", path); return PSZ_EXIT_NO_ROM; }
            fseek(f, 0, SEEK_END);
            long fsz = ftell(f);
            fseek(f, 0, SEEK_SET);
            if (fsz <= 0 || (u32)fsz > tsz) { fclose(f); return PSZ_EXIT_BAD_ROM; }
            size_t nr = fread(m->data + ptr, 1, (size_t)fsz, f);
            fclose(f);
            if (nr != (size_t)fsz) return PSZ_EXIT_BAD_ROM;
            if (i == 0) {
                w2c_psz__game_psz_port_set_arena_meta(env->game, 0u, (u32)fsz, tsz - (u32)fsz, 0u, 0u);
            } else {
                u32 oid = i - 1u;
                u32 bsz = ov_bss[oid] ? ov_bss[oid] : (tsz - (u32)fsz);
                w2c_psz__game_psz_port_set_arena_meta(env->game, i, (u32)fsz, bsz, ov_cs[oid], ov_ce[oid]);
            }
        }
        char hpath[1088];
        snprintf(hpath, sizeof(hpath), "%s/header.bin", env->extracted_dir);
        FILE *hf = fopen(hpath, "rb");
        if (hf) {
            size_t nr = fread(m->data + DS_HEADER_BASE, 1, 0x170, hf);
            fclose(hf);
            HOST_LOG("[host] Loaded DS header.bin (%zu bytes) -> 0x%08x\n", nr, DS_HEADER_BASE);
        }
    }
    if (rc != 0) return rc;

    /* Default DS I/O register states */
    m->data[DS_IO_BASE + 0x304 + 0] = 0x0f; /* POWCNT1 = LCD+2D+3D on */
    m->data[DS_IO_BASE + 0x304 + 1] = 0x82; /* Swap LCD = Main Top */
    m->data[DS_KEYINPUT_ADDR + 0] = 0xff;
    m->data[DS_KEYINPUT_ADDR + 1] = 0x03;
    m->data[DS_KEYXY_ADDR + 0] = 0x00;
    m->data[DS_KEYXY_ADDR + 1] = 0x2c;
    return 0;
}

static void print_usage(const char *prog) {
#ifdef _WIN32
    printf("Phantasy Star Zero — Native Windows x64 Port\n"
#elif defined(__APPLE__)
    printf("Phantasy Star Zero — Native Apple Silicon (macOS arm64) Port\n"
#else
    printf("Phantasy Star Zero — Native Linux x64 Port\n"
#endif
           "Usage: %s [options]\n\n"
           "Options:\n"
           "  --rom <path>, --game <path>   Path to your legal Phantasy Star 0 (USA).nds ROM\n"
           "  --data <dir>                  Data directory for saves, settings, logs, and installed ROM\n"
#ifdef _WIN32
           "                                (defaults to %%RECOMPLAUNCHER_DATA%% or %%LOCALAPPDATA%%\\DashGL\\PhantasyStarZero)\n"
#elif defined(__APPLE__)
           "                                (defaults to $RECOMPLAUNCHER_DATA or ~/Library/Application Support/DashGL/PhantasyStarZero)\n"
#else
           "                                (defaults to $RECOMPLAUNCHER_DATA or ~/.local/share/DashGL/PhantasyStarZero)\n"
#endif
           "  --layout single|vertical|horizontal  Screen mode (default: single; cycle live with F2)\n"
           "  --aspect fit|4:3|16:10|16:9|21:9     Single-screen aspect ratio (default: fit; cycle live with F8)\n"
           "  --setup                       Open the Setup & Settings screen on startup (or press F1 in-game)\n"
           "  --scale <1..6>                Internal 3D resolution scale: 1x..6x (cycle live with F6)\n"
           "  --fps 30|60                   Frame rate mode: 60 FPS interpolated or 30 FPS classic (toggle F7)\n"
           "  --renderer <api>              3D graphics backend: auto|d3d11|d3d12|vulkan|opengl|metal|software\n"
           "  --font classic|clean          In-game text font: classic DS or clean sans-serif (OCR/MORT)\n"
           "  --volume <0..100>             Master audio volume percentage (default: 100)\n"
           "  --mute                        Start with audio muted (toggle live with M)\n"
           "  --server <ws/wss url>         Online Multi-Play relay server URL\n"
           "  --fullscreen | --windowed     Start fullscreen or windowed (toggle live with F11 / Cmd+F)\n"
           "  --save-path <file>            Override save file path\n"
           "  --rom-dir <dir>               Load from dsd-extracted folder instead of raw .nds\n"
           "  --debug                       Enable developer debug hotkeys (3:1-Hit 4:3x 5:KillAll 9:Credits)\n"
           "  --self-test                   Verify SDL2, 3D renderer, and WASM runtime startup without a ROM\n"
           "  --headless <frames>           Run headless for N frames\n"
           "  --verify <suite>              Run automated suite (charcreate|bootcheck|facilities|npcs|events|story|side|tower|netplay_host|netplay_guest)\n"
           "  -h, --help                    Show this help message\n",
           prog);
}

#ifdef _WIN32
static LONG WINAPI psz_win_exception_filter(EXCEPTION_POINTERS *ep) {
    DWORD code = ep && ep->ExceptionRecord ? ep->ExceptionRecord->ExceptionCode : 0;
    void *addr = ep && ep->ExceptionRecord ? ep->ExceptionRecord->ExceptionAddress : NULL;
    HOST_LOG("[host] FATAL Windows exception 0x%08lX at %p\n", (unsigned long)code, addr);
    host_log_close();
    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

static int setup_on_rom_candidate(void *userdata, const char *picked, char *err_out, size_t err_cap) {
    struct w2c_env *env = (struct w2c_env *)userdata;
    int vrc = validate_nds_rom(picked, err_out, err_cap);
    if (vrc != 0) return vrc;
    char installed_rom[1088];
    snprintf(installed_rom, sizeof(installed_rom), "%s/Phantasy Star 0 (USA).nds", env->data_dir);
    if (install_rom_to_data_dir(picked, installed_rom) == 0) {
        snprintf(env->rom_path, sizeof(env->rom_path), "%s", installed_rom);
        HOST_LOG("[host] Setup: installed verified USA ROM -> %s\n", installed_rom);
    } else {
        snprintf(env->rom_path, sizeof(env->rom_path), "%s", picked);
        HOST_LOG("[host] Setup: using ROM in place -> %s\n", picked);
    }
    return 0;
}

static int setup_on_browse(void *userdata, char *out_path, size_t out_cap) {
    (void)userdata;
    return psz_mac_pick_rom_dialog(out_path, out_cap);
}

int psz_app_main(int argc, char **argv) {
    /* Keep the ~4 MiB w2c_env off the stack (Windows default stack is 2 MiB!) */
    static struct w2c_env env;
    memset(&env, 0, sizeof(env));
#ifdef _WIN32
    SetUnhandledExceptionFilter(psz_win_exception_filter);
#else
    /* Ignore SIGPIPE so closing/resetting a wss:// Multi-Play TLS socket never terminates the process (exit 141) */
    signal(SIGPIPE, SIG_IGN);
#endif
    snprintf(env.extracted_dir, sizeof(env.extracted_dir), "assets/extracted");
    env.running = 1;
    int headless = 0;
    int self_test = 0;
    int explicit_rom_dir = 0;
    int explicit_rom = 0;
    int cli_layout = -1;
    int cli_aspect = -1;
    int cli_setup = 0;
    int cli_fullscreen = -1;
    int cli_scale = -1;
    int cli_fps = -1;
    int cli_gpu = -1;
    int cli_font = -1;
    int cli_vol = -1;
    int cli_mute = -1;
    int cli_skip_intro = -1;
    const char *cli_server = NULL;
    env.screen_mode = PSZ_LAYOUT_SINGLE; /* Default Single-Screen on Desktop (F2 cycles Dual) */
    env.aspect_mode = PSZ_ASPECT_FIT;    /* Default Fit to Device (4:3, 16:10, 16:9, 21:9, Auto) */
    env.cam_auto_follow = 1;             /* Classic auto-follow ON by default (toggle OFF in Start -> System -> Port Options) */
    env.cam_rstick_sens = 100;           /* 100% right-stick camera orbit speed */
    env.active_base_w = GX_WIDE_W;
    env.last_fe_gs = -1;
    env.last_fe_hud_id = -1;
    env.hud_prompts = 1;                 /* Show CC0 PlayStation/Xbox/Switch/KB HUD prompts */
    env.controller_style = PSZ_CTRL_AUTO;
    env.confirm_south = 1;
    env.live_menu_walk = 1; /* PSO/PSU-style analog walk while navigating open menus with D-Pad */
    env.setup_complete = 0;
    env.res_scale = 2;    /* Default 2x HD 3D resolution on desktop (F6 cycles 1x..4x) */
    env.fps_mode = 60;    /* Default 60 FPS interpolated at 1.0x speed */
    env.gpu_backend = PSZ_GPU_AUTO;
    env.audio_vol_pct = 100;
    env.audio_muted = 0;
    char cli_data_dir[1024];
    cli_data_dir[0] = '\0';

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "--headless") == 0 && i + 1 < argc) {
            headless = 1;
            env.headless_frames = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--max-frames") == 0 && i + 1 < argc) {
            env.headless_frames = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--data") == 0 && i + 1 < argc) {
            snprintf(cli_data_dir, sizeof(cli_data_dir), "%s", argv[++i]);
        } else if (strcmp(argv[i], "--save-path") == 0 && i + 1 < argc) {
            snprintf(env.save_path, sizeof(env.save_path), "%s", argv[++i]);
        } else if (strcmp(argv[i], "--verify") == 0 && i + 1 < argc) {
            const char *vm = argv[++i];
            headless = 1;
            if (strcmp(vm, "facilities") == 0) env.verify_mode = 1;
            else if (strcmp(vm, "events") == 0) env.verify_mode = 2;
            else if (strcmp(vm, "story") == 0) env.verify_mode = 3;
            else if (strcmp(vm, "side") == 0) env.verify_mode = 4;
            else if (strcmp(vm, "tower") == 0) env.verify_mode = 5;
            else if (strcmp(vm, "charcreate") == 0) env.verify_mode = 6;
            else if (strcmp(vm, "npcs") == 0) env.verify_mode = 7;
            else if (strcmp(vm, "netplay_host") == 0) env.verify_mode = 8;
            else if (strcmp(vm, "netplay_guest") == 0) env.verify_mode = 9;
            else if (strcmp(vm, "bootcheck") == 0) env.verify_mode = 10;
            else if (strcmp(vm, "charcreate_all") == 0) env.verify_mode = 11;
            else if (strcmp(vm, "charcreate_race1") == 0) env.verify_mode = 12;
            else if (strcmp(vm, "charcreate_race2") == 0) env.verify_mode = 13;
            else if (strcmp(vm, "inlineshop") == 0) env.verify_mode = 14;
            else if (strcmp(vm, "bossmagic") == 0) env.verify_mode = 15;
            else if (strcmp(vm, "v093") == 0) env.verify_mode = 16;
            else if (strcmp(vm, "interactions") == 0) env.verify_mode = 17;
            else if (strcmp(vm, "chaos") == 0) env.verify_mode = 18;
            else if (strcmp(vm, "soak") == 0) env.verify_mode = 19;
            else { fprintf(stderr, "[host] Unknown --verify suite: %s\n", vm); return 2; }
        } else if (strcmp(argv[i], "--chaos-seed") == 0 && i + 1 < argc) {
            env.chaos_seed = (uint32_t)strtoul(argv[++i], NULL, 0);
        } else if (strcmp(argv[i], "--chaos-frames") == 0 && i + 1 < argc) {
            env.chaos_frames = (uint32_t)strtoul(argv[++i], NULL, 0);
        } else if (strcmp(argv[i], "--timeout") == 0 && i + 1 < argc) {
#ifndef _WIN32
            signal(SIGALRM, psz_sigalrm_handler);
            alarm((unsigned int)atoi(argv[++i]));
#else
            ++i;
#endif
        } else if (strcmp(argv[i], "--save-frame") == 0 && i + 2 < argc) {
            env.save_frame_num = atoi(argv[++i]);
            snprintf(env.save_frame_path, sizeof(env.save_frame_path), "%s", argv[++i]);
        } else if ((strcmp(argv[i], "--rom") == 0 || strcmp(argv[i], "--game") == 0) && i + 1 < argc) {
            snprintf(env.rom_path, sizeof(env.rom_path), "%s", argv[++i]);
            explicit_rom = 1;
        } else if (strcmp(argv[i], "--rom-dir") == 0 && i + 1 < argc) {
            snprintf(env.extracted_dir, sizeof(env.extracted_dir), "%s", argv[++i]);
            explicit_rom_dir = 1;
        } else if (strcmp(argv[i], "--layout") == 0 && i + 1 < argc) {
            const char *l = argv[++i];
            if (strcmp(l, "single") == 0) cli_layout = PSZ_LAYOUT_SINGLE;
            else if (strcmp(l, "horizontal") == 0 || strcmp(l, "side") == 0) cli_layout = PSZ_LAYOUT_DUAL_HORIZ;
            else cli_layout = PSZ_LAYOUT_DUAL_VERT;
        } else if (strcmp(argv[i], "--aspect") == 0 && i + 1 < argc) {
            const char *a = argv[++i];
            if (strcmp(a, "4:3") == 0 || strcmp(a, "4_3") == 0) cli_aspect = PSZ_ASPECT_4_3;
            else if (strcmp(a, "16:10") == 0 || strcmp(a, "16_10") == 0) cli_aspect = PSZ_ASPECT_16_10;
            else if (strcmp(a, "16:9") == 0 || strcmp(a, "16_9") == 0) cli_aspect = PSZ_ASPECT_16_9;
            else if (strcmp(a, "21:9") == 0 || strcmp(a, "21_9") == 0) cli_aspect = PSZ_ASPECT_21_9;
            else cli_aspect = PSZ_ASPECT_FIT;
        } else if (strcmp(argv[i], "--widescreen") == 0 && i + 1 < argc) {
            cli_aspect = atoi(argv[++i]) ? PSZ_ASPECT_16_9 : PSZ_ASPECT_4_3;
        } else if (strcmp(argv[i], "--setup") == 0) {
            cli_setup = 1;
        } else if (strcmp(argv[i], "--scale") == 0 && i + 1 < argc) {
            int s = atoi(argv[++i]);
            if (s >= 1 && s <= GX_MAX_SCALE) cli_scale = s;
        } else if (strcmp(argv[i], "--fps") == 0 && i + 1 < argc) {
            int f = atoi(argv[++i]);
            cli_fps = (f >= 60) ? 60 : 30;
            if (cli_fps == 60) env.verify_fps60 = 1;
        } else if ((strcmp(argv[i], "--renderer") == 0 || strcmp(argv[i], "--gpu") == 0) && i + 1 < argc) {
            cli_gpu = psz_gpu_id_from_str(argv[++i]);
        } else if (strcmp(argv[i], "--font") == 0 && i + 1 < argc) {
            const char *fm = argv[++i];
            cli_font = (strcasecmp(fm, "clean") == 0 || strcasecmp(fm, "ocr") == 0 || strcmp(fm, "1") == 0) ? 1 : 0;
        } else if (strcmp(argv[i], "--volume") == 0 && i + 1 < argc) {
            int v = atoi(argv[++i]);
            if (v < 0) v = 0;
            if (v > 100) v = 100;
            cli_vol = v;
        } else if (strcmp(argv[i], "--mute") == 0) {
            cli_mute = 1;
        } else if (strcmp(argv[i], "--server") == 0 && i + 1 < argc) {
            cli_server = argv[++i];
        } else if (strcmp(argv[i], "--fullscreen") == 0) {
            cli_fullscreen = 1;
        } else if (strcmp(argv[i], "--windowed") == 0) {
            cli_fullscreen = 0;
        } else if (strcmp(argv[i], "--skip-intro") == 0) {
            cli_skip_intro = 1;
        } else if (strcmp(argv[i], "--debug") == 0) {
            env.debug_hotkeys = 1;
        } else if (strcmp(argv[i], "--self-test") == 0) {
            self_test = 1;
        } else if (strcmp(argv[i], "--press-start") == 0 && i + 1 < argc) {
            env.auto_start_frame = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--press-a") == 0 && i + 1 < argc) {
            env.auto_a_frame = atoi(argv[++i]);
        } else if (strcmp(argv[i], "--press-seq") == 0 && i + 1 < argc) {
            char buf[8192];
            snprintf(buf, sizeof(buf), "%s", argv[++i]);
            for (char *tok = strtok(buf, ","); tok && env.seq_count < 512; tok = strtok(NULL, ",")) {
                char *col = strchr(tok, ':');
                if (!col) continue;
                *col = '\0';
                int fr = atoi(tok);
                char *bn = col + 1;
                int dur = 4;
                char *col2 = strchr(bn, ':');
                if (col2) { *col2 = '\0'; dur = atoi(col2 + 1); }
                uint16_t mk = 0;
                if (strcmp(bn, "a") == 0) mk = 1u << 0;
                else if (strcmp(bn, "b") == 0) mk = 1u << 1;
                else if (strcmp(bn, "select") == 0) mk = 1u << 2;
                else if (strcmp(bn, "start") == 0) mk = 1u << 3;
                else if (strcmp(bn, "right") == 0) mk = 1u << 4;
                else if (strcmp(bn, "left") == 0) mk = 1u << 5;
                else if (strcmp(bn, "up") == 0) mk = 1u << 6;
                else if (strcmp(bn, "down") == 0) mk = 1u << 7;
                else if (strcmp(bn, "r") == 0) mk = 1u << 8;
                else if (strcmp(bn, "l") == 0) mk = 1u << 9;
                else if (strcmp(bn, "x") == 0) mk = 1u << 10;
                else if (strcmp(bn, "y") == 0) mk = 1u << 11;
                if (mk) { env.seq[env.seq_count].frame = fr; env.seq[env.seq_count].mask = mk; env.seq[env.seq_count].dur = dur; env.seq_count++; }
            }
        }
    }

    int under_recomp = (getenv("RECOMPLAUNCHER") != NULL && getenv("RECOMPLAUNCHER")[0] != '\0');
    resolve_data_dir(cli_data_dir, env.data_dir, sizeof(env.data_dir));
    snprintf(env.settings_path, sizeof(env.settings_path), "%s/settings.ini", env.data_dir);

    if (!headless) {
        char log_path[1088];
        snprintf(log_path, sizeof(log_path), "%s/logs/psz.log", env.data_dir);
        host_log_open(log_path);
    }

    /* Load persisted settings.ini, then apply RecompLauncher Big Picture & CLI overrides */
    load_settings_ini(&env);
    psz_friends_load(&env.friends, env.data_dir);
    psz_ws_set_identity(env.friends.my_code, "");
    psz_ws_set_host_privacy(env.friends.host_friends_only);
    {
        const char *rl_mode = getenv("RECOMPLAUNCHER_MODE");
        if (rl_mode && strcmp(rl_mode, "bigpicture") == 0) {
            env.fullscreen = 1;
        }
    }
    if (cli_layout >= 0) env.screen_mode = cli_layout;
    if (cli_aspect >= 0) env.aspect_mode = cli_aspect;
    if (cli_fullscreen >= 0) env.fullscreen = cli_fullscreen;
    if (cli_scale >= 1) env.res_scale = cli_scale;
    else if (headless) env.res_scale = 1;
    if (cli_fps > 0) env.fps_mode = cli_fps;
    if (cli_gpu >= 0) env.gpu_backend = cli_gpu;
    if (cli_vol >= 0) env.audio_vol_pct = cli_vol;
    if (cli_mute >= 0) env.audio_muted = cli_mute;
    if (cli_skip_intro >= 0) env.skip_intro = cli_skip_intro;
    if (cli_font >= 0) env.font_mode = cli_font;
    if (cli_server && cli_server[0]) psz_ws_set_server(cli_server);

    /* Default save file inside unified data directory unless --save-path was passed */
    if (!env.save_path[0]) {
        snprintf(env.save_path, sizeof(env.save_path), "%s/saves/psz_save.sav", env.data_dir);
    }

    /* Resolve & validate ROM availability */
    int rom_ready = 0;
    if (self_test) {
        HOST_LOG("[self-test] Running startup self-test (no ROM required)...\n");
    } else if (explicit_rom) {
        char err[512];
        int vrc = validate_nds_rom(env.rom_path, err, sizeof(err));
        if (vrc != 0) {
            HOST_LOG("[host] ERROR: %s\n", err);
            if (!headless && !under_recomp) {
                psz_mac_alert_error("Invalid Phantasy Star Zero ROM", err);
            }
            host_log_close();
            return vrc;
        }
        rom_ready = 1;
    } else if (explicit_rom_dir) {
        rom_ready = 1;
    } else {
        if (try_autodetect_rom(&env, env.rom_path, sizeof(env.rom_path))) {
            rom_ready = 1;
        } else {
            char ext_arm9[1088];
            struct stat st;
            snprintf(ext_arm9, sizeof(ext_arm9), "%s/arm9/arm9.bin", env.extracted_dir);
            if (stat(ext_arm9, &st) == 0) {
                rom_ready = 1;
            }
        }
        if (!rom_ready && (headless || under_recomp)) {
            HOST_LOG("[host] ERROR: No Phantasy Star 0 (USA).nds ROM found. Pass --rom <path> or select your ROM in RecompLauncher.\n");
            host_log_close();
            return PSZ_EXIT_NO_ROM;
        }
    }

#ifdef _WIN32
    QueryPerformanceFrequency(&env.qpc_freq);
    if (!headless) timeBeginPeriod(1);
#elif defined(__APPLE__)
    mach_timebase_info(&env.tb);
#endif
    env.t0_ns = now_ns(&env);

    if (!headless) {
#ifdef _WIN32
        SDL_SetMainReady();
#endif
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER | SDL_INIT_AUDIO) != 0) {
            HOST_LOG("[host] SDL_Init with audio failed (%s); retrying without audio...\n", SDL_GetError());
            if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) != 0) {
                HOST_LOG("[host] SDL_Init failed: %s\n", SDL_GetError());
                host_log_close();
                return 1;
            }
        } else {
            psz_audio_init_state();
            g_audio.user_muted = env.audio_muted;
            g_audio.user_vol = (float)env.audio_vol_pct / 100.0f;
            host_audio_open_sdl(&env);
        }
        int init_w = (env.screen_mode == PSZ_LAYOUT_SINGLE)
                     ? (env.aspect_mode == PSZ_ASPECT_4_3 ? (DS_W * 3)
                       : env.aspect_mode == PSZ_ASPECT_16_10 ? 924
                       : env.aspect_mode == PSZ_ASPECT_21_9 ? 1260 : 960)
                     : (env.screen_mode == PSZ_LAYOUT_DUAL_HORIZ ? (DS_W * 2 * WIN_SCALE) : (DS_W * WIN_SCALE));
        int init_h = (env.screen_mode == PSZ_LAYOUT_SINGLE)
                     ? (env.aspect_mode == PSZ_ASPECT_4_3 ? (DS_H * 3)
                       : env.aspect_mode == PSZ_ASPECT_16_10 ? 576
                       : env.aspect_mode == PSZ_ASPECT_21_9 ? 540 : 544)
                     : (env.screen_mode == PSZ_LAYOUT_DUAL_HORIZ ? (DS_H * WIN_SCALE) : (DS_H * 2 * WIN_SCALE));
        uint32_t win_flags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
        if (env.fullscreen) win_flags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
        env.win = SDL_CreateWindow(
            "Phantasy Star Zero",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            init_w, init_h,
            win_flags
        );
        if (!env.win) {
            HOST_LOG("[host] SDL_CreateWindow failed: %s\n", SDL_GetError());
            if (!under_recomp) psz_mac_alert_error("Graphics Initialization Failed", SDL_GetError());
            host_log_close();
            return 1;
        }
        {
            const char *pref_drv = psz_gpu_preferred_sdl_driver(env.gpu_backend);
            if (pref_drv) SDL_SetHint(SDL_HINT_RENDER_DRIVER, pref_drv);
#ifdef SDL_HINT_RENDER_BATCHING
            /* Selecting a driver explicitly disables SDL's default render batching.
             * The UI draws bitmap glyphs and chamfered panels as many small primitives.
             * Only SDL touches the 2D presenter, so keep batching enabled on all platforms. */
            SDL_SetHint(SDL_HINT_RENDER_BATCHING, "1");
#endif
        }
        env.ren = SDL_CreateRenderer(env.win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (!env.ren) {
            /* Clear driver hint in case the preferred 2D driver isn't supported on this system */
            SDL_SetHint(SDL_HINT_RENDER_DRIVER, "");
            HOST_LOG("[host] Preferred VSync renderer failed (%s); retrying default accelerated VSync...\n", SDL_GetError());
            env.ren = SDL_CreateRenderer(env.win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        }
        if (!env.ren) {
            HOST_LOG("[host] Accelerated VSync renderer failed (%s); retrying accelerated without VSync...\n", SDL_GetError());
            env.ren = SDL_CreateRenderer(env.win, -1, SDL_RENDERER_ACCELERATED);
        }
        if (!env.ren) {
            HOST_LOG("[host] Accelerated renderer failed (%s); falling back to software renderer...\n", SDL_GetError());
            env.ren = SDL_CreateRenderer(env.win, -1, SDL_RENDERER_SOFTWARE);
        }
        if (!env.ren) {
            HOST_LOG("[host] SDL_CreateRenderer failed: %s\n", SDL_GetError());
            if (!under_recomp) psz_mac_alert_error("Graphics Initialization Failed", SDL_GetError());
            SDL_DestroyWindow(env.win);
            host_log_close();
            return 1;
        }
        for (int j = 0; j < SDL_NumJoysticks(); j++) {
            if (SDL_IsGameController(j)) {
                env.pad = SDL_GameControllerOpen(j);
                if (env.pad) break;
            }
        }
        env_apply_controller_auto_default(&env);

        /* First-Boot Setup Screen (drag-and-drop .nds ROM + Single-Screen / Dual-Screen + Controls) */
        int show_setup = (!self_test && !under_recomp && (!rom_ready || !env.setup_complete || cli_setup));
        if (show_setup) {
            PszSetupState st;
            memset(&st, 0, sizeof(st));
            st.screen_mode = env.screen_mode;
            st.aspect_mode = env.aspect_mode;
            st.hud_prompts = env.hud_prompts;
            st.controller_style = env.controller_style;
            st.confirm_south = env.confirm_south;
            st.live_menu_walk = env.live_menu_walk;
            st.cam_auto_follow = env.cam_auto_follow;
            st.cam_rstick_sens = env.cam_rstick_sens;
            st.res_scale = env.res_scale;
            st.fps_mode = env.fps_mode;
            st.show_fps = env.show_fps;
            st.gpu_backend = env.gpu_backend;
            st.font_mode = env.font_mode;
            st.skip_intro = env.skip_intro;
            st.rom_ready = rom_ready;
            st.in_game_overlay = 0;
            if (rom_ready) {
                const char *bn = strrchr(env.rom_path, '/');
                if (!bn) bn = strrchr(env.rom_path, '\\');
                snprintf(st.rom_display, sizeof(st.rom_display), "%s [VERIFIED C24E]",
                         (bn && bn[1]) ? (bn + 1) : (env.rom_path[0] ? env.rom_path : "EXTRACTED ROM"));
                snprintf(st.status_msg, sizeof(st.status_msg), "ROM READY! CHOOSE SCREEN MODE & LAUNCH.");
            } else {
                snprintf(st.status_msg, sizeof(st.status_msg), "DROP YOUR PHANTASY STAR 0 (USA).NDS ROM HERE OR BROWSE.");
            }
            int rc = psz_run_setup_screen(env.win, env.ren, env.pad, &st, GX_MAX_SCALE,
                                          setup_on_rom_candidate, setup_on_browse, &env);
            if (rc == 0) {
                HOST_LOG("[host] First-time setup cancelled by user.\n");
                if (env.audio_dev) { SDL_CloseAudioDevice(env.audio_dev); env.audio_dev = 0; }
                psz_audio_shutdown_state();
                if (env.pad) SDL_GameControllerClose(env.pad);
                if (env.ren) SDL_DestroyRenderer(env.ren);
                if (env.win) SDL_DestroyWindow(env.win);
                SDL_Quit();
#ifdef _WIN32
                timeEndPeriod(1);
#endif
                host_log_close();
                return PSZ_EXIT_NO_ROM;
            }
            env.screen_mode = st.screen_mode;
            env.aspect_mode = st.aspect_mode;
            env.hud_prompts = st.hud_prompts;
            env.controller_style = st.controller_style;
            env.confirm_south = st.confirm_south;
            env.confirm_south_set = 1;
            env.live_menu_walk = st.live_menu_walk;
            env.cam_auto_follow = st.cam_auto_follow;
            env.cam_rstick_sens = st.cam_rstick_sens;
            env.res_scale = st.res_scale;
            env.fps_mode = st.fps_mode;
            env.show_fps = st.show_fps;
            env.gpu_backend = st.gpu_backend;
            env.font_mode = st.font_mode;
            env.skip_intro = st.skip_intro;
            env.setup_complete = 1;
            save_settings_ini(&env);
            apply_window_layout(&env);
        } else {
            struct stat sst;
            if (stat(env.settings_path, &sst) != 0) {
                save_settings_ini(&env);
            }
        }

        recreate_eng0_texture(&env);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
        env.tex_eng1 = SDL_CreateTexture(env.ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, DS_W, DS_H);
        env.tex_eng1_alpha = SDL_CreateTexture(env.ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, DS_W, DS_H);
        if (env.tex_eng1_alpha) SDL_SetTextureBlendMode(env.tex_eng1_alpha, SDL_BLENDMODE_BLEND);
        for (int pl = 0; pl < 4; pl++) {
            for (int ic = 0; ic < 8; ic++) {
                env.tex_prompts[pl][ic] = psz_create_prompt_tex(env.ren, pl, ic);
            }
        }
    }

    wasm_rt_init();
    gx_init();
    {
        const char *vdrv = headless ? "dummy" : SDL_GetCurrentVideoDriver();
        int is_dummy = (vdrv && strcmp(vdrv, "dummy") == 0);
        int allow_headless_gpu = (headless && cli_gpu >= 0 && cli_gpu != PSZ_GPU_AUTO &&
                                  cli_gpu != PSZ_GPU_SOFTWARE && cli_gpu != PSZ_GPU_OPENGL);
        psz_gpu_init_backend(env.gpu_backend, allow_headless_gpu ? 0 : (headless || is_dummy));
        if (allow_headless_gpu) {
            fprintf(stderr, "[host] Headless 3D Renderer: requested=%s -> active=%s\n",
                    psz_gpu_id_to_ini(env.gpu_backend), psz_gpu_active_tag());
        }
        if (!headless) {
            SDL_RendererInfo rinfo;
            const char *sdl_name = (env.ren && SDL_GetRendererInfo(env.ren, &rinfo) == 0 && rinfo.name) ? rinfo.name : "unknown";
            HOST_LOG("[host] 3D Renderer: requested=%s -> active=%s (SDL 2D presenter=%s)\n",
                     psz_gpu_id_to_ini(env.gpu_backend), psz_gpu_active_tag(), sdl_name);
            update_window_title(&env);
        }
    }
    gx_set_viewport_mode(env.res_scale, env_compute_base_w(&env));
    w2c_psz__game *game = (w2c_psz__game *)calloc(1, sizeof(w2c_psz__game));
    env.game = game;
    wasm2c_psz__game_instantiate(game, &env);

    if (self_test) {
        wasm_rt_memory_t *m = w2c_psz__game_memory(game);
        u32 arenas = w2c_psz__game_psz_port_arena_count(game);
        int ok_self = (m && m->data && m->size >= (64u * 1024u * 1024u) && arenas == 33u);
        if (!headless) {
            if (!env.win || !env.ren || !env.tex_eng0 || !env.tex_eng1) ok_self = 0;
            else {
                SDL_SetRenderDrawColor(env.ren, 0, 0, 0, 255);
                SDL_RenderClear(env.ren);
                SDL_RenderPresent(env.ren);
            }
        }
        HOST_LOG("[self-test] mem=%llu MiB arenas=%u sdl_win=%d sdl_ren=%d tex0=%d tex1=%d gpu=%s -> %s\n",
                 m ? (unsigned long long)(m->size >> 20) : 0ULL,
                 arenas, env.win != NULL, env.ren != NULL,
                 env.tex_eng0 != NULL, env.tex_eng1 != NULL,
                 psz_gpu_active_tag(),
                 ok_self ? "PASS" : "FAIL");
        psz_gpu_shutdown();
        wasm2c_psz__game_free(game);
        free(game);
        wasm_rt_free();
        if (env.audio_dev) {
            SDL_CloseAudioDevice(env.audio_dev);
            env.audio_dev = 0;
        }
        psz_audio_shutdown_state();
        if (env.pad) SDL_GameControllerClose(env.pad);
        if (env.tex_hud_hp_card) {
        psz_set_desktop_status_card_tex(NULL);
        SDL_DestroyTexture(env.tex_hud_hp_card);
    }
    for (int ri = 0; ri < 3; ri++) {
        if (env.tex_race_art[ri]) SDL_DestroyTexture(env.tex_race_art[ri]);
    }
    for (int ai = 0; ai < 2; ai++) {
        if (env.tex_act_icons[ai]) SDL_DestroyTexture(env.tex_act_icons[ai]);
    }
    if (env.tex_menu_icons) SDL_DestroyTexture(env.tex_menu_icons);
    if (env.tex_title_logo) SDL_DestroyTexture(env.tex_title_logo);
    if (env.tex_class_art) SDL_DestroyTexture(env.tex_class_art);
    if (env.tex_eng0) SDL_DestroyTexture(env.tex_eng0);
        if (env.tex_eng1) SDL_DestroyTexture(env.tex_eng1);
        if (env.ren) SDL_DestroyRenderer(env.ren);
        if (env.win) SDL_DestroyWindow(env.win);
        if (!headless) {
            SDL_Quit();
#ifdef _WIN32
            timeEndPeriod(1);
#endif
        }
        host_log_close();
        return ok_self ? 0 : 1;
    }

    int load_rc = load_rom_arenas(&env);
    if (load_rc != 0) {
        HOST_LOG("[host] Failed to load ROM arenas (code %d)\n", load_rc);
        if (!headless && !under_recomp) {
            psz_mac_alert_error("Failed to Load ROM", "Could not decompress game data from the supplied .nds ROM.");
        }
        host_log_close();
        return load_rc;
    }

    if (!headless) {
        office_init(&g_office, env.data_dir);
        if (!g_office.scene.pack && env.rom_buf) story_cache(&g_office.scene, &env);
    }
    u32 patched = w2c_psz__game_psz_port_apply_relocs(game);
    HOST_LOG("[host] Runtime relocator patched %u internal data/vtable/dispatch pointers.\n", patched);
    env.arm9_arena_ptr = w2c_psz__game_psz_port_arena_ptr(game, 0);

    rl_ach_set_info("psz-decomp", "0.10.0");
    if (rl_ach_init("nds", psz_ach_read_ds_ram, &env)) {
        HOST_LOG("[ach] Connected to RecompLauncher Achievements.\n");
    }

    HOST_LOG("[host] Booting native compiled Phantasy Star Zero (%dx 3D, %d FPS, audio=%s)...\n",
             env.res_scale, env.fps_mode, env.audio_dev ? "ON" : "SILENT");
    if (!env.verify_mode) {
        wasm_rt_memory_t *em = w2c_psz__game_memory(game);
        psz_ds_update_entropy(em->data, (uint64_t)time(NULL), (uint64_t)SDL_GetPerformanceCounter(), 0u, 1);
    }
    w2c_psz__game_psz_port_set_camera_opts(game, (u32)env.cam_auto_follow, (u32)env.cam_rstick_sens);
    {
        /* Headless --verify drives raw DS buttons (DS A = Confirm+Interact);
         * Keyboard-only mode also keeps Z (DS A) = Confirm+Interact (+ dedicated E key).
         * Gamepad mode honors Western Standard (South = Confirm+Interact) vs Japanese (East). */
        int eff_south = (env.verify_mode == 0 && env.confirm_south && env.pad != NULL) ? 1 : 0;
        w2c_psz__game_psz_port_set_control_opts(game, (u32)eff_south, (u32)(env.verify_mode == 0 ? env.live_menu_walk : 0));
    }
#ifdef PSZ_SAMPLE_MARKET
    if (env.verify_mode != 6 || !getenv("PSZ_SAMPLE_MAG")) return 1;
    sample_mag = atoi(getenv("PSZ_SAMPLE_MAG"));
#endif
    u32 ok = w2c_psz__game_psz_boot_init(game);
    if (env.verify_mode == 18 && (env.chaos_seed != 0u || env.chaos_frames != 0u)) {
        w2c_psz__game_psz_verify_set_chaos(game, env.chaos_seed, env.chaos_frames);
    }
    HOST_LOG("[host] psz_boot_init returned %u\n", ok);

    while (env.running && ok == 1) {
        env.vblank_pumped_this_frame = 0;
        u32 cont = w2c_psz__game_psz_boot_frame(game);
        if (!env.vblank_pumped_this_frame) {
            pump_input_and_render(&env);
        }
        if (env.verify_mode == 0 && w2c_psz__game_psz_port_consume_options_request(game) != 0u) {
            open_ingame_setup_overlay(&env);
        }
        rl_ach_frame();
        if (env.verify_mode != 0) {
            u32 vr = w2c_psz__game_psz_verify_tick(game, (u32)env.verify_mode);
            env.verify_keys = (uint16_t)(vr & 0xffffu);
#ifdef PSZ_SAMPLE_MARKET
            env.verify_keys = sample_buttons(game, env.verify_keys);
#endif
            if (vr & (1u << 16)) env.dbg_one_hit = 1;
            if (vr & (1u << 17)) env.dbg_kill_wave = 1;
            if (vr & (1u << 31)) { env.verify_rc = 0; env.running = 0; }
            else if (vr & (1u << 30)) { env.verify_rc = 1; env.running = 0; }
        }
        if (!cont) break;
    }

    psz_ws_disconnect();
    rl_ach_shutdown();
    psz_gpu_shutdown();
    HOST_LOG("[host] Shutting down after %llu frames (audio: seq=%u se=%u strm=%u mix=%llu; stubs=%d, gx_swaps=%u, tris=%u)\n",
             (unsigned long long)env.frame_count,
             g_audio.dbg_seq_starts, g_audio.dbg_se_starts, g_audio.dbg_strm_starts,
             (unsigned long long)g_audio.mix_samples,
             env.logged_stub_count, g_gx.swap_count, g_gx.tri_drawn_last);
    if (env.audio_dev) {
        SDL_CloseAudioDevice(env.audio_dev);
        env.audio_dev = 0;
    }
    psz_audio_shutdown_state();
    wasm2c_psz__game_free(game);
    free(game);
    wasm_rt_free();
    free(env.rom_buf);

    if (env.pad) SDL_GameControllerClose(env.pad);
    for (int pl = 0; pl < 4; pl++) {
        for (int ic = 0; ic < 8; ic++) {
            if (env.tex_prompts[pl][ic]) SDL_DestroyTexture(env.tex_prompts[pl][ic]);
        }
    }
    office_free(&g_office.scene);
    if (env.tex_hud_hp_card) {
        psz_set_desktop_status_card_tex(NULL);
        SDL_DestroyTexture(env.tex_hud_hp_card);
    }
    for (int ri = 0; ri < 3; ri++) {
        if (env.tex_race_art[ri]) SDL_DestroyTexture(env.tex_race_art[ri]);
    }
    for (int ai = 0; ai < 2; ai++) {
        if (env.tex_act_icons[ai]) SDL_DestroyTexture(env.tex_act_icons[ai]);
    }
    if (env.tex_menu_icons) SDL_DestroyTexture(env.tex_menu_icons);
    if (env.tex_title_logo) SDL_DestroyTexture(env.tex_title_logo);
    if (env.tex_class_art) SDL_DestroyTexture(env.tex_class_art);
    if (env.tex_eng0) SDL_DestroyTexture(env.tex_eng0);
    if (env.tex_eng1) SDL_DestroyTexture(env.tex_eng1);
    if (env.tex_eng1_alpha) SDL_DestroyTexture(env.tex_eng1_alpha);
    if (env.ren) SDL_DestroyRenderer(env.ren);
    if (env.win) SDL_DestroyWindow(env.win);
    if (!headless) {
        SDL_Quit();
#ifdef _WIN32
        timeEndPeriod(1);
#endif
    }
    host_log_close();
    return env.verify_rc;
}

#ifndef _WIN32
int main(int argc, char **argv) {
    return psz_app_main(argc, argv);
}
#endif
