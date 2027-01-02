/* Self-contained SDL2 First-Boot Setup & Settings Overlay for Phantasy Star Zero.
 * Zero external font/UI dependencies — shared across macOS, Windows, Linux, and PS Vita.
 * Supports drag-and-drop .nds ROMs (SDL_DROPFILE), file browse, keyboard, gamepad, and mouse/touch.
 */
#ifndef PSZ_SETUP_UI_H
#define PSZ_SETUP_UI_H

#include <SDL.h>
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "psz_prompts.h"
#include "gpu/psz_gpu_types.h"

/* Screen layout modes (persisted in settings.ini) */
#define PSZ_LAYOUT_SINGLE     0
#define PSZ_LAYOUT_DUAL_VERT  1
#define PSZ_LAYOUT_DUAL_HORIZ 2

/* Single-screen aspect ratio presets */
#define PSZ_ASPECT_FIT   0 /* Fit to Device (auto matches window / screen 4:3..21:9) */
#define PSZ_ASPECT_4_3   1 /* 4:3  Classic   (256x192 base) */
#define PSZ_ASPECT_16_10 2 /* 16:10 Widescreen (308x192 base) */
#define PSZ_ASPECT_16_9  3 /* 16:9 Widescreen (342x192 base) */
#define PSZ_ASPECT_21_9  4 /* 21:9 Ultrawide  (448x192 base) */

/* Controller prompt style */
#define PSZ_CTRL_AUTO        0
#define PSZ_CTRL_PLAYSTATION 1
#define PSZ_CTRL_XBOX        2
#define PSZ_CTRL_SWITCH      3
#define PSZ_CTRL_KEYBOARD    4
#define PSZ_CTRL_POSITIONAL  5

#define PSZ_PROMPT_PLAT_POS  4

/* Compact 5x7 uppercase/symbol bitmap font (ASCII 32..95) */
static const uint8_t k_psz_font5x7[64][7] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* ' ' */
    {0x04,0x04,0x04,0x04,0x04,0x00,0x04}, /* '!' */
    {0x0A,0x0A,0x00,0x00,0x00,0x00,0x00}, /* '"' */
    {0x0A,0x1F,0x0A,0x0A,0x1F,0x0A,0x00}, /* '#' */
    {0x04,0x0F,0x14,0x0E,0x05,0x1E,0x04}, /* '$' */
    {0x18,0x19,0x02,0x04,0x08,0x13,0x03}, /* '%' */
    {0x0C,0x12,0x14,0x08,0x15,0x12,0x0D}, /* '&' */
    {0x04,0x04,0x00,0x00,0x00,0x00,0x00}, /* ''' */
    {0x02,0x04,0x08,0x08,0x08,0x04,0x02}, /* '(' */
    {0x08,0x04,0x02,0x02,0x02,0x04,0x08}, /* ')' */
    {0x00,0x0A,0x04,0x1F,0x04,0x0A,0x00}, /* '*' */
    {0x00,0x04,0x04,0x1F,0x04,0x04,0x00}, /* '+' */
    {0x00,0x00,0x00,0x00,0x04,0x04,0x08}, /* ',' */
    {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, /* '-' */
    {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C}, /* '.' */
    {0x01,0x02,0x02,0x04,0x08,0x08,0x10}, /* '/' */
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, /* '0' */
    {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, /* '1' */
    {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}, /* '2' */
    {0x1F,0x02,0x04,0x06,0x01,0x11,0x0E}, /* '3' */
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, /* '4' */
    {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, /* '5' */
    {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, /* '6' */
    {0x1F,0x01,0x02,0x04,0x08,0x08,0x08}, /* '7' */
    {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, /* '8' */
    {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}, /* '9' */
    {0x00,0x0C,0x0C,0x00,0x0C,0x0C,0x00}, /* ':' */
    {0x00,0x0C,0x0C,0x00,0x0C,0x04,0x08}, /* ';' */
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02}, /* '<' */
    {0x00,0x00,0x1F,0x00,0x1F,0x00,0x00}, /* '=' */
    {0x08,0x04,0x02,0x01,0x02,0x04,0x08}, /* '>' */
    {0x0E,0x11,0x01,0x06,0x04,0x00,0x04}, /* '?' */
    {0x0E,0x11,0x17,0x15,0x17,0x10,0x0E}, /* '@' */
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'A' */
    {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, /* 'B' */
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, /* 'C' */
    {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C}, /* 'D' */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, /* 'E' */
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, /* 'F' */
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, /* 'G' */
    {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, /* 'H' */
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, /* 'I' */
    {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, /* 'J' */
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* 'K' */
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, /* 'L' */
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, /* 'M' */
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* 'N' */
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'O' */
    {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, /* 'P' */
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, /* 'Q' */
    {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, /* 'R' */
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, /* 'S' */
    {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, /* 'T' */
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, /* 'U' */
    {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, /* 'V' */
    {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, /* 'W' */
    {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, /* 'X' */
    {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, /* 'Y' */
    {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, /* 'Z' */
    {0x0E,0x08,0x08,0x08,0x08,0x08,0x0E}, /* '[' */
    {0x10,0x08,0x08,0x04,0x02,0x02,0x01}, /* '\' */
    {0x0E,0x02,0x02,0x02,0x02,0x02,0x0E}, /* ']' */
    {0x04,0x0A,0x11,0x00,0x00,0x00,0x00}, /* '^' */
    {0x00,0x00,0x00,0x00,0x00,0x00,0x1F}, /* '_' */
};

static void psz_ui_draw_text(SDL_Renderer *ren, int x, int y, int scale,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *txt) {
    if (!ren || !txt || !txt[0]) return;
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    SDL_Rect batch[256];
    int nb = 0;
    int cx = x;
    for (const char *p = txt; *p; p++) {
        static const uint8_t k_pipe[7] = {0x04,0x04,0x04,0x04,0x04,0x04,0x04};
        int ch = toupper((unsigned char)*p);
        const uint8_t *rows;
        if (*p == '|') {
            rows = k_pipe;
        } else {
            if (ch < 32 || ch > 95) ch = '?';
            rows = k_psz_font5x7[ch - 32];
        }
        for (int ry = 0; ry < 7; ry++) {
            uint8_t bits = rows[ry];
            if (!bits) continue;
            int rx = 0;
            while (rx < 5) {
                if (!(bits & (1u << (4 - rx)))) { rx++; continue; }
                int start = rx;
                while (rx < 5 && (bits & (1u << (4 - rx)))) rx++;
                batch[nb].x = cx + start * scale;
                batch[nb].y = y + ry * scale;
                batch[nb].w = (rx - start) * scale;
                batch[nb].h = scale;
                if (++nb == 256) {
                    SDL_RenderFillRects(ren, batch, nb);
                    nb = 0;
                }
            }
        }
        cx += 6 * scale;
    }
    if (nb > 0) SDL_RenderFillRects(ren, batch, nb);
}

static int psz_ui_text_width(const char *txt, int scale) {
    if (!txt) return 0;
    size_t n = strlen(txt);
    return n > 0 ? (int)(n * 6 - 1) * scale : 0;
}

typedef struct {
    int screen_mode;       /* PSZ_LAYOUT_SINGLE / DUAL_VERT / DUAL_HORIZ */
    int aspect_mode;       /* PSZ_ASPECT_FIT / 4_3 / 16_10 / 16_9 / 21_9 */
    int hud_prompts;       /* 1 = show Single-Screen native CC0 button prompt HUD, 0 = hide */
    int controller_style;  /* PSZ_CTRL_AUTO / PLAYSTATION / XBOX / SWITCH / KEYBOARD / POSITIONAL */
    int confirm_south;     /* 1 = Western Standard (South = Confirm & Interact), 0 = Japanese/Nintendo (East) */
    int live_menu_walk;    /* 1 = PSO/PSU-style analog walk while navigating open menus with D-Pad */
    int cam_auto_follow;   /* 1 = classic auto-follow behind movement, 0 = manual/free camera */
    int cam_rstick_sens;   /* right-stick camera orbit sensitivity % (50..200, default 100) */
    int res_scale;         /* 1..GX_MAX_SCALE */
    int fps_mode;          /* 60 or 30 */
    int show_fps;          /* 1 = show live FPS counter overlay (#106) */
    int gpu_backend;       /* PSZ_GPU_AUTO / D3D11 / D3D12 / VULKAN / OPENGL / METAL / SOFTWARE */
    int font_mode;         /* 0 = Classic DS NFTR, 1 = Clean Sans-Serif (OCR / MORT) (#87) */
    int skip_intro;        /* 1 = skip boot logos (GS 14) straight to Title Screen */
    int rom_ready;         /* 1 if a valid ROM is already configured */
    int in_game_overlay;   /* 1 if opened via F1 / Start Menu while game is running */
    char rom_display[256]; /* basename or status string */
    char status_msg[256];
    int status_is_err;
} PszSetupState;

typedef int (*PszRomCandidateCb)(void *userdata, const char *path, char *err_out, size_t err_cap);
typedef int (*PszRomBrowseCb)(void *userdata, char *out_path, size_t out_cap);

static const char *psz_res_scale_label(int sc) {
    switch (sc) {
        case 1:  return "1X DS (256X192)";
        case 2:  return "2X HD (512X384)";
        case 3:  return "3X HD (768X576)";
        case 4:  return "4X 720P (1024X768)";
        case 5:  return "5X 1080P (1280X960)";
        case 6:  return "6X 1440P (1536X1152)";
        default: return "2X HD (512X384)";
    }
}

static const char *psz_layout_label(int m) {
    if (m == PSZ_LAYOUT_SINGLE) return "SINGLE SCREEN";
    if (m == PSZ_LAYOUT_DUAL_HORIZ) return "DUAL SCREEN (SIDE-BY-SIDE)";
    return "DUAL SCREEN (VERTICAL)";
}

static const char *psz_aspect_label(int a) {
    if (a == PSZ_ASPECT_4_3)   return "4:3 CLASSIC";
    if (a == PSZ_ASPECT_16_10) return "16:10 WIDESCREEN";
    if (a == PSZ_ASPECT_16_9)  return "16:9 WIDESCREEN";
    if (a == PSZ_ASPECT_21_9)  return "21:9 ULTRAWIDE";
    return "FIT TO DEVICE (AUTO)";
}

static const char *psz_ctrl_label(int c) {
    if (c == PSZ_CTRL_PLAYSTATION) return "DUALSHOCK / PLAYSTATION";
    if (c == PSZ_CTRL_XBOX) return "XBOX";
    if (c == PSZ_CTRL_SWITCH) return "SUPER FAMICOM / NINTENDO";
    if (c == PSZ_CTRL_POSITIONAL) return "POSITIONAL (N/S/E/W)";
    if (c == PSZ_CTRL_KEYBOARD) return "KEYBOARD";
    return "AUTO-DETECT";
}

static const char *psz_gpu_label(int b) {
    if (b == PSZ_GPU_D3D11)    return "DIRECTX 11 (GPU)";
    if (b == PSZ_GPU_D3D12)    return "DIRECTX 12 (GPU)";
    if (b == PSZ_GPU_VULKAN)   return "VULKAN (GPU)";
    if (b == PSZ_GPU_OPENGL)   return "OPENGL (GPU)";
    if (b == PSZ_GPU_METAL)    return "METAL (GPU)";
    if (b == PSZ_GPU_SOFTWARE) return "SOFTWARE (CPU)";
#ifdef _WIN32
    return "AUTO (DIRECTX 11)";
#elif defined(__APPLE__)
    return "AUTO (METAL)";
#else
    return "AUTO (VULKAN)";
#endif
}

static int psz_gpu_cycle_option(int cur, int dir) {
#ifdef _WIN32
    static const int k_opts[] = {
        PSZ_GPU_AUTO, PSZ_GPU_D3D11, PSZ_GPU_D3D12, PSZ_GPU_VULKAN, PSZ_GPU_OPENGL, PSZ_GPU_SOFTWARE
    };
#elif defined(__APPLE__)
    static const int k_opts[] = {
        PSZ_GPU_AUTO, PSZ_GPU_METAL, PSZ_GPU_OPENGL, PSZ_GPU_VULKAN, PSZ_GPU_SOFTWARE
    };
#else
    static const int k_opts[] = {
        PSZ_GPU_AUTO, PSZ_GPU_VULKAN, PSZ_GPU_OPENGL, PSZ_GPU_SOFTWARE
    };
#endif
    int n = (int)(sizeof(k_opts) / sizeof(k_opts[0]));
    int idx = 0;
    for (int i = 0; i < n; i++) {
        if (k_opts[i] == cur) { idx = i; break; }
    }
    return k_opts[(idx + dir + n) % n];
}

static int psz_str_contains_ci(const char *hay, const char *needle) {
    if (!hay || !needle || !needle[0]) return 0;
    size_t nlen = strlen(needle);
    for (const char *p = hay; *p; p++) {
        size_t i = 0;
        while (i < nlen && p[i] && tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i])) {
            i++;
        }
        if (i == nlen) return 1;
    }
    return 0;
}

static int psz_resolve_prompt_platform(int ctrl_style, SDL_GameController *pad) {
    if (ctrl_style == PSZ_CTRL_PLAYSTATION) return PSZ_PROMPT_PLAT_PS;
    if (ctrl_style == PSZ_CTRL_XBOX)        return PSZ_PROMPT_PLAT_XBOX;
    if (ctrl_style == PSZ_CTRL_SWITCH)      return PSZ_PROMPT_PLAT_SWITCH;
    if (ctrl_style == PSZ_CTRL_POSITIONAL)  return PSZ_PROMPT_PLAT_POS;
    if (ctrl_style == PSZ_CTRL_KEYBOARD)    return PSZ_PROMPT_PLAT_KB;
    if (pad) {
#if SDL_VERSION_ATLEAST(2, 0, 12)
        SDL_GameControllerType ct = SDL_GameControllerGetType(pad);
        if (ct == SDL_CONTROLLER_TYPE_PS3 || ct == SDL_CONTROLLER_TYPE_PS4
#if SDL_VERSION_ATLEAST(2, 0, 14)
            || ct == SDL_CONTROLLER_TYPE_PS5
#endif
        ) {
            return PSZ_PROMPT_PLAT_PS;
        }
        if (ct == SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO
#if SDL_VERSION_ATLEAST(2, 24, 0)
            || ct == SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT
            || ct == SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT
            || ct == SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR
#endif
        ) {
            return PSZ_PROMPT_PLAT_SWITCH;
        }
        if (ct == SDL_CONTROLLER_TYPE_XBOX360 || ct == SDL_CONTROLLER_TYPE_XBOXONE) {
            return PSZ_PROMPT_PLAT_XBOX;
        }
#endif
        const char *name = SDL_GameControllerName(pad);
        if (name) {
            if (psz_str_contains_ci(name, "PS4") || psz_str_contains_ci(name, "PS5") ||
                psz_str_contains_ci(name, "PS3") || psz_str_contains_ci(name, "DualShock") ||
                psz_str_contains_ci(name, "DualSense") || psz_str_contains_ci(name, "PlayStation") ||
                psz_str_contains_ci(name, "Vita") || psz_str_contains_ci(name, "Sony")) {
                return PSZ_PROMPT_PLAT_PS;
            }
            if (psz_str_contains_ci(name, "Switch") || psz_str_contains_ci(name, "Nintendo") ||
                psz_str_contains_ci(name, "Joy-Con") || psz_str_contains_ci(name, "Pro Controller") ||
                psz_str_contains_ci(name, "SNES") || psz_str_contains_ci(name, "Super Famicom") ||
                psz_str_contains_ci(name, "SN30") || psz_str_contains_ci(name, "SF30") ||
                psz_str_contains_ci(name, "8BitDo")) {
                return PSZ_PROMPT_PLAT_SWITCH;
            }
        }
        return PSZ_PROMPT_PLAT_XBOX;
    }
    return PSZ_PROMPT_PLAT_KB;
}

static int psz_resolve_prompt_platform_live(int ctrl_style, SDL_GameController *pad, int last_input_kb) {
    if (ctrl_style == PSZ_CTRL_AUTO && last_input_kb) {
        return PSZ_PROMPT_PLAT_KB;
    }
    return psz_resolve_prompt_platform(ctrl_style, pad);
}

static void psz_draw_prompt_icon(SDL_Renderer *ren, SDL_Texture *prompts[4][8],
                                 int plat, int icon, int x, int y, int sz) {
    if (!ren || icon < 0 || icon >= 8) return;
    if (plat >= 0 && plat < 4 && prompts && prompts[plat][icon]) {
        SDL_Rect dst = { x, y, sz, sz };
        SDL_RenderCopy(ren, prompts[plat][icon], NULL, &dst);
        return;
    }
    /* Positional (N/S/E/W) or textureless fallback: crisp compass badge */
    static const char *const k_pos_lbl[8] = { "S", "E", "W", "N", "L", "R", "ST", "SL" };
    static const uint8_t k_pos_col[8][3] = {
        { 72, 212, 128 }, /* South */
        { 244, 108, 108 }, /* East */
        { 86, 178, 255 }, /* West */
        { 248, 204, 72 }, /* North */
        { 156, 176, 206 }, /* L */
        { 156, 176, 206 }, /* R */
        { 186, 214, 246 }, /* Start */
        { 186, 214, 246 }, /* Select */
    };
    SDL_Rect box = { x, y, sz, sz };
    SDL_SetRenderDrawColor(ren, 20, 32, 54, 240);
    SDL_RenderFillRect(ren, &box);
    SDL_SetRenderDrawColor(ren, k_pos_col[icon][0], k_pos_col[icon][1], k_pos_col[icon][2], 255);
    SDL_RenderDrawRect(ren, &box);
    if (sz >= 18) {
        SDL_Rect inner = { x + 1, y + 1, sz - 2, sz - 2 };
        SDL_RenderDrawRect(ren, &inner);
    }
    const char *lbl = k_pos_lbl[icon];
    int sc = (sz >= 26 && strlen(lbl) == 1) ? 2 : 1;
    int tw = psz_ui_text_width(lbl, sc);
    int th = 7 * sc;
    psz_ui_draw_text(ren, x + (sz - tw) / 2, y + (sz - th) / 2, sc,
                     k_pos_col[icon][0], k_pos_col[icon][1], k_pos_col[icon][2], 255, lbl);
}

static SDL_Texture *psz_create_prompt_tex(SDL_Renderer *ren, int plat, int icon) {
    if (!ren || plat < 0 || plat >= 4 || icon < 0 || icon >= 8) return NULL;
    SDL_Texture *t = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC,
                                       PSZ_PROMPT_SIZE, PSZ_PROMPT_SIZE);
    if (!t) return NULL;
    SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    SDL_UpdateTexture(t, NULL, k_psz_prompt_argb[plat][icon], PSZ_PROMPT_SIZE * (int)sizeof(uint32_t));
    return t;
}

/* Modal SDL2 Setup & Config Screen.
 * Returns: 1 = Launch / Resume game, 0 = Quit / Cancelled.
 */
static int psz_run_setup_screen(SDL_Window *win, SDL_Renderer *ren, SDL_GameController *pad,
                                PszSetupState *st, int max_scale,
                                PszRomCandidateCb on_rom_file, PszRomBrowseCb on_browse, void *cb_ctx) {
    if (!win || !ren || !st) return st && st->rom_ready ? 1 : 0;

    enum {
        ROW_ROM = 0,
        ROW_SCREEN_MODE,
        ROW_WIDESCREEN,
        ROW_HUD_PROMPTS,
        ROW_CTRL_STYLE,
        ROW_CONFIRM_BTN,
        ROW_LIVE_MENU_WALK,
        ROW_CTRL_TEST,
        ROW_CAM_AUTO_FOLLOW,
        ROW_CAM_RSTICK_SENS,
        ROW_RES_SCALE,
        ROW_FPS,
        ROW_SHOW_FPS,
        ROW_GRAPHICS_API,
        ROW_TEXT_FONT,
        ROW_SKIP_INTRO,
        ROW_LAUNCH,
        ROW_COUNT
    };

    SDL_Texture *prompt_tex[4][8];
    for (int pl = 0; pl < 4; pl++) {
        for (int ic = 0; ic < 8; ic++) {
            prompt_tex[pl][ic] = psz_create_prompt_tex(ren, pl, ic);
        }
    }

    int first_row = st->in_game_overlay ? ROW_SCREEN_MODE : ROW_ROM;
    int vis_count = ROW_COUNT - first_row;
    int sel = st->in_game_overlay ? ROW_SCREEN_MODE : (st->rom_ready ? ROW_LAUNCH : ROW_ROM);
    SDL_EventState(SDL_DROPFILE, SDL_ENABLE);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    int ret_code = 0;
    int testing_ctrl = 0;
    int test_seen_mask = 0; /* bit0=West(PAL1), bit1=South(PAL2), bit2=East(PAL3), bit3=North */
    char test_last_msg[128] = "PRESS LEFT, BOTTOM, RIGHT, OR TOP ON YOUR CONTROLLER";
    int prev_hold_dy = 0, prev_hold_dx = 0;
    uint32_t next_rep_y_ms = 0, next_rep_x_ms = 0;
    uint32_t last_nav_ms = 0;
    int mouse_primed = 0;
    int last_mouse_x = 0, last_mouse_y = 0;
    for (;;) {
        int ww = 960, wh = 544;
        SDL_GetRendererOutputSize(ren, &ww, &wh);
        int win_w = 960, win_h = 544;
        SDL_GetWindowSize(win, &win_w, &win_h);
        float sx_scale = (win_w > 0) ? ((float)ww / (float)win_w) : 1.0f;
        float sy_scale = (win_h > 0) ? ((float)wh / (float)win_h) : 1.0f;

        /* Responsive layout scaling across 960x544, 1280x800 Steam Deck, 1080p, 1440p, and 4K TVs. */
        int panel_w = (ww * 88) / 100;
        int max_pw = (wh * 165) / 100;
        if (max_pw < 980) max_pw = 980;
        if (panel_w > max_pw) panel_w = max_pw;
        if (panel_w > ww - 20) panel_w = ww - 20;
        if (panel_w < 460 && ww > 480) panel_w = 460;

        int panel_h = (wh * 90) / 100;
        if (panel_h > wh - 20) panel_h = wh - 20;
        if (panel_h < 390 && wh > 410) panel_h = 390;

        int px = (ww - panel_w) / 2;
        int py = (wh - panel_h) / 2;

        int ts = panel_h / 290;
        if (ts < 1) ts = 1;
        if (ts > 6) ts = 6;
        while (ts > 1 && (340 * ts > panel_w - 48 || (7 * ts + 8) * vis_count > (panel_h * 74) / 100)) {
            ts--;
        }
        int sub_ts = (ts >= 4) ? (ts / 2) : (ts >= 3 ? 2 : 1);
        while (sub_ts > 1 && 78 * 6 * sub_ts > panel_w - 48) {
            sub_ts--;
        }

        int pad_x = 14 * ts;
        if (pad_x < 16) pad_x = 16;
        int ic_sz = 14 + 7 * sub_ts;
        int header_h = 12 * ts + 7 * ts + 6 * sub_ts + 7 * sub_ts + 8 * sub_ts;
        int footer_h = ic_sz + 8 * sub_ts + 7 * sub_ts + 6 * sub_ts + 7 * sub_ts + 12 * sub_ts;
        int list_y = py + header_h;
        int list_h = panel_h - header_h - footer_h;
        int row_h = list_h / vis_count;
        if (row_h < 7 * ts + 6) row_h = 7 * ts + 6;

        SDL_Event ev;
        int move_y = 0, move_x = 0, page_y = 0, activate = 0;
        int nav_from_event = 0;
        uint32_t now = SDL_GetTicks();
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                ret_code = 0;
                goto done;
            } else if (ev.type == SDL_DROPFILE) {
                char *dropped = ev.drop.file;
                if (dropped && on_rom_file) {
                    char err[256] = {0};
                    if (on_rom_file(cb_ctx, dropped, err, sizeof(err)) == 0) {
                        st->rom_ready = 1;
                        const char *bn = strrchr(dropped, '/');
                        if (!bn) bn = strrchr(dropped, '\\');
                        snprintf(st->rom_display, sizeof(st->rom_display), "%s [VERIFIED C24E]", bn ? bn + 1 : dropped);
                        snprintf(st->status_msg, sizeof(st->status_msg), "ROM VERIFIED! CHOOSE SCREEN MODE & LAUNCH.");
                        st->status_is_err = 0;
                        sel = ROW_LAUNCH;
                    } else {
                        snprintf(st->status_msg, sizeof(st->status_msg), "%s", err[0] ? err : "UNSUPPORTED ROM FILE");
                        st->status_is_err = 1;
                    }
                }
                SDL_free(dropped);
            } else if (ev.type == SDL_KEYDOWN) {
                SDL_Keycode k = ev.key.keysym.sym;
                if (testing_ctrl) {
                    if (k == SDLK_ESCAPE || k == SDLK_F1 || k == SDLK_RETURN || k == SDLK_SPACE) {
                        testing_ctrl = 0;
                    } else if (k == SDLK_a) {
                        test_seen_mask |= 1;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: LEFT (WEST / KEY A) -> ACTION PALETTE 1");
                    } else if (k == SDLK_x) {
                        test_seen_mask |= 2;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: BOTTOM (SOUTH / KEY X) -> ACTION PALETTE 2 & %s",
                                 st->confirm_south ? "MENU OK" : "MENU BACK");
                    } else if (k == SDLK_z) {
                        test_seen_mask |= 4;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: RIGHT (EAST / KEY Z) -> ACTION PALETTE 3 & %s",
                                 st->confirm_south ? "MENU BACK" : "MENU OK");
                    } else if (k == SDLK_s) {
                        test_seen_mask |= 8;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: TOP (NORTH / KEY S) -> MENU / INFO");
                    }
                } else if (k == SDLK_ESCAPE || k == SDLK_F1) {
                    if (st->in_game_overlay && st->rom_ready) { ret_code = 1; goto done; }
                    if (k == SDLK_ESCAPE && !st->in_game_overlay) { ret_code = 0; goto done; }
                } else if (k == SDLK_UP || k == SDLK_w) { move_y = -1; last_nav_ms = now; }
                else if (k == SDLK_DOWN || k == SDLK_s) { move_y = 1; last_nav_ms = now; }
                else if (k == SDLK_PAGEUP) { page_y = -4; last_nav_ms = now; }
                else if (k == SDLK_PAGEDOWN) { page_y = 4; last_nav_ms = now; }
                else if (k == SDLK_LEFT || k == SDLK_a) { move_x = -1; last_nav_ms = now; }
                else if (k == SDLK_RIGHT || k == SDLK_d) { move_x = 1; last_nav_ms = now; }
                else if (k == SDLK_RETURN || k == SDLK_SPACE || k == SDLK_z) { activate = 1; last_nav_ms = now; }
            } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                int b = ev.cbutton.button;
                last_nav_ms = now;
                if (testing_ctrl) {
                    if (b == SDL_CONTROLLER_BUTTON_START || b == SDL_CONTROLLER_BUTTON_BACK) {
                        testing_ctrl = 0;
                    } else if (b == SDL_CONTROLLER_BUTTON_X) {
                        test_seen_mask |= 1;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: LEFT (WEST) -> ACTION PALETTE 1");
                    } else if (b == SDL_CONTROLLER_BUTTON_A) {
                        test_seen_mask |= 2;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: BOTTOM (SOUTH) -> ACTION PALETTE 2 & %s",
                                 st->confirm_south ? "MENU OK" : "MENU BACK");
                    } else if (b == SDL_CONTROLLER_BUTTON_B) {
                        test_seen_mask |= 4;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: RIGHT (EAST) -> ACTION PALETTE 3 & %s",
                                 st->confirm_south ? "MENU BACK" : "MENU OK");
                    } else if (b == SDL_CONTROLLER_BUTTON_Y) {
                        test_seen_mask |= 8;
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: TOP (NORTH) -> MENU / INFO");
                    } else if (b == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) {
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: R SHOULDER -> FLIP PALETTE (HOLD)");
                    } else if (b == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) {
                        snprintf(test_last_msg, sizeof(test_last_msg), "PRESSED: L SHOULDER -> SNAP CAMERA BEHIND");
                    }
                } else {
                    int ok_btn   = st->confirm_south ? SDL_CONTROLLER_BUTTON_A : SDL_CONTROLLER_BUTTON_B;
                    int back_btn = st->confirm_south ? SDL_CONTROLLER_BUTTON_B : SDL_CONTROLLER_BUTTON_A;
                    if (b == SDL_CONTROLLER_BUTTON_DPAD_UP) { move_y = -1; nav_from_event = 1; }
                    else if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN) { move_y = 1; nav_from_event = 1; }
                    else if (b == SDL_CONTROLLER_BUTTON_DPAD_LEFT) { move_x = -1; nav_from_event = 1; }
                    else if (b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) { move_x = 1; nav_from_event = 1; }
                    else if (b == SDL_CONTROLLER_BUTTON_LEFTSHOULDER) page_y = -4;
                    else if (b == SDL_CONTROLLER_BUTTON_RIGHTSHOULDER) page_y = 4;
                    else if (b == SDL_CONTROLLER_BUTTON_START) {
                        if (st->rom_ready) { ret_code = 1; goto done; }
                        activate = 1;
                    } else if (b == ok_btn) activate = 1;
                    else if ((b == back_btn || b == SDL_CONTROLLER_BUTTON_GUIDE) && st->in_game_overlay && st->rom_ready) {
                        ret_code = 1;
                        goto done;
                    }
                }
            } else if (ev.type == SDL_MOUSEMOTION && !testing_ctrl) {
                int mx = (int)((float)ev.motion.x * sx_scale);
                int my = (int)((float)ev.motion.y * sy_scale);
                int min_delta = (int)(12.0f * sx_scale);
                if (min_delta < 12) min_delta = 12;
                if (!mouse_primed) {
                    mouse_primed = 1;
                    last_mouse_x = mx;
                    last_mouse_y = my;
                } else if (abs(mx - last_mouse_x) + abs(my - last_mouse_y) >= min_delta) {
                    last_mouse_x = mx;
                    last_mouse_y = my;
                    /* Ignore mouse jitter while user is actively navigating via controller/keyboard */
                    if (now - last_nav_ms >= 400 &&
                        mx >= px + pad_x && mx <= px + panel_w - pad_x &&
                        my >= list_y && my < list_y + vis_count * row_h) {
                        sel = first_row + (my - list_y) / row_h;
                    }
                }
            } else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                if (testing_ctrl) {
                    testing_ctrl = 0;
                } else {
                    int mx = (int)((float)ev.button.x * sx_scale);
                    int my = (int)((float)ev.button.y * sy_scale);
                    if (mx >= px + pad_x && mx <= px + panel_w - pad_x &&
                        my >= list_y && my < list_y + vis_count * row_h) {
                        sel = first_row + (my - list_y) / row_h;
                        if (sel == ROW_ROM || sel == ROW_LAUNCH || sel == ROW_CTRL_TEST) activate = 1;
                        else move_x = 1;
                    }
                }
            }
        }

        /* Smooth controller D-Pad & Left Stick hold-to-repeat (260ms initial delay, 90ms repeat) */
        if (pad && !testing_ctrl) {
            int hold_dy = 0, hold_dx = 0;
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_UP)) hold_dy = -1;
            else if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_DOWN)) hold_dy = 1;
            if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_LEFT)) hold_dx = -1;
            else if (SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT)) hold_dx = 1;

            int16_t lx = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX);
            int16_t ly = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY);
            if (hold_dy == 0) {
                if (ly < -16000) hold_dy = -1;
                else if (ly > 16000) hold_dy = 1;
            }
            if (hold_dx == 0) {
                if (lx < -16000) hold_dx = -1;
                else if (lx > 16000) hold_dx = 1;
            }

            if (hold_dy != 0) {
                if (hold_dy != prev_hold_dy) {
                    if (!nav_from_event && move_y == 0) move_y = hold_dy;
                    next_rep_y_ms = now + 260;
                    last_nav_ms = now;
                } else if (now >= next_rep_y_ms) {
                    if (move_y == 0) move_y = hold_dy;
                    next_rep_y_ms = now + 90;
                    last_nav_ms = now;
                }
            }
            if (hold_dx != 0) {
                if (hold_dx != prev_hold_dx) {
                    if (!nav_from_event && move_x == 0) move_x = hold_dx;
                    next_rep_x_ms = now + 260;
                    last_nav_ms = now;
                } else if (now >= next_rep_x_ms) {
                    if (move_x == 0) move_x = hold_dx;
                    next_rep_x_ms = now + 90;
                    last_nav_ms = now;
                }
            }
            prev_hold_dy = hold_dy;
            prev_hold_dx = hold_dx;
        } else {
            prev_hold_dy = 0;
            prev_hold_dx = 0;
        }

        if (!testing_ctrl && page_y != 0) {
            sel += page_y;
            if (sel < first_row) sel = first_row;
            if (sel >= ROW_COUNT) sel = ROW_COUNT - 1;
        } else if (!testing_ctrl && move_y != 0) {
            int idx = (sel - first_row + move_y + vis_count) % vis_count;
            sel = first_row + idx;
        }

        if (!testing_ctrl && (move_x != 0 || (activate && sel != ROW_ROM && sel != ROW_LAUNCH && sel != ROW_CTRL_TEST))) {
            int dir = (move_x < 0) ? -1 : 1;
            switch (sel) {
            case ROW_SCREEN_MODE:
                st->screen_mode = (st->screen_mode + dir + 3) % 3;
                break;
            case ROW_WIDESCREEN:
                st->aspect_mode = (st->aspect_mode + dir + 5) % 5;
                break;
            case ROW_HUD_PROMPTS:
                st->hud_prompts = !st->hud_prompts;
                break;
            case ROW_CTRL_STYLE: {
                static const int k_ctrl_order[6] = {
                    PSZ_CTRL_AUTO, PSZ_CTRL_XBOX, PSZ_CTRL_PLAYSTATION,
                    PSZ_CTRL_SWITCH, PSZ_CTRL_POSITIONAL, PSZ_CTRL_KEYBOARD
                };
                int idx = 0;
                for (int ci = 0; ci < 6; ci++) {
                    if (k_ctrl_order[ci] == st->controller_style) { idx = ci; break; }
                }
                st->controller_style = k_ctrl_order[(idx + dir + 6) % 6];
                if (st->controller_style == PSZ_CTRL_SWITCH) st->confirm_south = 0;
                else if (st->controller_style == PSZ_CTRL_PLAYSTATION || st->controller_style == PSZ_CTRL_XBOX) st->confirm_south = 1;
                break;
            }
            case ROW_CONFIRM_BTN:
                st->confirm_south = !st->confirm_south;
                break;
            case ROW_LIVE_MENU_WALK:
                st->live_menu_walk = !st->live_menu_walk;
                break;
            case ROW_CAM_AUTO_FOLLOW:
                st->cam_auto_follow = !st->cam_auto_follow;
                break;
            case ROW_CAM_RSTICK_SENS: {
                static const int k_sens[6] = { 50, 75, 100, 125, 150, 200 };
                int idx = 2;
                for (int si = 0; si < 6; si++) if (k_sens[si] == st->cam_rstick_sens) { idx = si; break; }
                st->cam_rstick_sens = k_sens[(idx + dir + 6) % 6];
                break;
            }
            case ROW_RES_SCALE:
                st->res_scale = ((st->res_scale - 1 + dir + max_scale) % max_scale) + 1;
                break;
            case ROW_FPS:
                st->fps_mode = (st->fps_mode == 60) ? 30 : 60;
                break;
            case ROW_SHOW_FPS:
                st->show_fps = !st->show_fps;
                break;
            case ROW_GRAPHICS_API:
                st->gpu_backend = psz_gpu_cycle_option(st->gpu_backend, dir);
                break;
            case ROW_TEXT_FONT:
                st->font_mode = !st->font_mode;
                break;
            case ROW_SKIP_INTRO:
                st->skip_intro = !st->skip_intro;
                break;
            default:
                break;
            }
        }

        if (!testing_ctrl && activate && sel == ROW_CTRL_TEST) {
            testing_ctrl = 1;
            test_seen_mask = 0;
            snprintf(test_last_msg, sizeof(test_last_msg),
                     "PRESS LEFT (PAL 1), BOTTOM (PAL 2), RIGHT (PAL 3), OR TOP ON YOUR CONTROLLER");
        } else if (!testing_ctrl && activate && sel == ROW_ROM && on_browse && on_rom_file) {
            char picked[1024] = {0};
            if (on_browse(cb_ctx, picked, sizeof(picked))) {
                char err[256] = {0};
                if (on_rom_file(cb_ctx, picked, err, sizeof(err)) == 0) {
                    st->rom_ready = 1;
                    const char *bn = strrchr(picked, '/');
                    if (!bn) bn = strrchr(picked, '\\');
                    snprintf(st->rom_display, sizeof(st->rom_display), "%s [VERIFIED C24E]", bn ? bn + 1 : picked);
                    snprintf(st->status_msg, sizeof(st->status_msg), "ROM VERIFIED! READY TO LAUNCH.");
                    st->status_is_err = 0;
                    sel = ROW_LAUNCH;
                } else {
                    snprintf(st->status_msg, sizeof(st->status_msg), "%s", err[0] ? err : "UNSUPPORTED ROM");
                    st->status_is_err = 1;
                }
            }
        } else if (activate && sel == ROW_LAUNCH) {
            if (st->rom_ready) {
                ret_code = 1;
                goto done;
            } else {
                snprintf(st->status_msg, sizeof(st->status_msg), "DROP OR BROWSE YOUR PHANTASY STAR 0 (USA).NDS ROM FIRST!");
                st->status_is_err = 1;
                sel = ROW_ROM;
            }
        }

        /* ---- Render Setup Screen ---- */
        SDL_SetRenderDrawColor(ren, 10, 15, 28, 255);
        SDL_RenderClear(ren);

        /* Subtle top accent glow */
        SDL_Rect top_glow = { 0, 0, ww, 3 + ts };
        SDL_SetRenderDrawColor(ren, 56, 189, 248, 255);
        SDL_RenderFillRect(ren, &top_glow);

        /* Main card */
        SDL_Rect card = { px, py, panel_w, panel_h };
        SDL_SetRenderDrawColor(ren, 18, 26, 44, 255);
        SDL_RenderFillRect(ren, &card);
        SDL_SetRenderDrawColor(ren, 45, 72, 118, 255);
        SDL_RenderDrawRect(ren, &card);
        if (ts >= 2) {
            SDL_Rect card2 = { px + 1, py + 1, panel_w - 2, panel_h - 2 };
            SDL_RenderDrawRect(ren, &card2);
        }

        /* Header */
        const char *hdr = st->in_game_overlay ? "PHANTASY STAR ZERO - PORT SETTINGS"
                                              : "PHANTASY STAR ZERO - FIRST-BOOT SETUP";
        const char *sub_hdr = st->in_game_overlay
            ? "CHANGES APPLY IMMEDIATELY ON RESUME  (PRESS START OR BACK TO RESUME)"
            : "DRAG & DROP YOUR .NDS ROM ONTO THIS WINDOW OR SELECT OPTIONS BELOW";
        psz_ui_draw_text(ren, px + pad_x, py + 10 * ts, ts, 56, 189, 248, 255, hdr);
        psz_ui_draw_text(ren, px + pad_x, py + 10 * ts + 7 * ts + 6 * sub_ts, sub_ts,
                         148, 163, 184, 255, sub_hdr);

        /* Rows */
        char val_buf[128];
        int row_gap = (ts >= 3) ? 3 : 2;
        for (int r = first_row; r < ROW_COUNT; r++) {
            int vr_idx = r - first_row;
            int ry = list_y + vr_idx * row_h;
            SDL_Rect rbox = { px + pad_x, ry + row_gap, panel_w - 2 * pad_x, row_h - 2 * row_gap };
            int is_sel = (r == sel);
            int is_launch = (r == ROW_LAUNCH);
            int dimmed = (st->screen_mode != PSZ_LAYOUT_SINGLE && (r == ROW_WIDESCREEN || r == ROW_HUD_PROMPTS));

            if (is_launch) {
                if (st->rom_ready) {
                    SDL_SetRenderDrawColor(ren, is_sel ? 37 : 24, is_sel ? 99 : 66, is_sel ? 235 : 158, 255);
                } else {
                    SDL_SetRenderDrawColor(ren, 40, 48, 66, 255);
                }
                SDL_RenderFillRect(ren, &rbox);
                SDL_SetRenderDrawColor(ren, is_sel ? 125 : 56, is_sel ? 211 : 189, 252, 255);
                SDL_RenderDrawRect(ren, &rbox);
                if (is_sel && ts >= 2) {
                    SDL_Rect rb2 = { rbox.x + 1, rbox.y + 1, rbox.w - 2, rbox.h - 2 };
                    SDL_RenderDrawRect(ren, &rb2);
                }
                const char *ltxt = st->in_game_overlay ? "[ APPLY & RESUME GAME ]"
                                                       : (st->rom_ready ? "[ LAUNCH PHANTASY STAR ZERO ]"
                                                                        : "[ SELECT .NDS ROM TO LAUNCH ]");
                int tw = psz_ui_text_width(ltxt, ts);
                psz_ui_draw_text(ren, rbox.x + (rbox.w - tw) / 2, rbox.y + (rbox.h - 7 * ts) / 2, ts,
                                 255, 255, 255, 255, ltxt);
                continue;
            }

            if (is_sel) {
                SDL_SetRenderDrawColor(ren, 30, 49, 84, 255);
                SDL_RenderFillRect(ren, &rbox);
                SDL_SetRenderDrawColor(ren, 56, 189, 248, 255);
                SDL_RenderDrawRect(ren, &rbox);
                /* Bold left-edge focus indicator bar for clear couch/TV visibility */
                SDL_Rect accent = { rbox.x, rbox.y, 3 + ts * 2, rbox.h };
                SDL_SetRenderDrawColor(ren, 56, 189, 248, 255);
                SDL_RenderFillRect(ren, &accent);
                if (ts >= 2) {
                    SDL_Rect rb2 = { rbox.x + 1, rbox.y + 1, rbox.w - 2, rbox.h - 2 };
                    SDL_RenderDrawRect(ren, &rb2);
                }
            } else {
                SDL_SetRenderDrawColor(ren, 22, 32, 52, 255);
                SDL_RenderFillRect(ren, &rbox);
            }

            const char *lbl = "";
            val_buf[0] = '\0';
            switch (r) {
            case ROW_ROM:
                lbl = "NDS ROM FILE";
                snprintf(val_buf, sizeof(val_buf), "%s",
                         st->rom_ready ? st->rom_display : "DROP .NDS HERE OR PRESS ENTER TO BROWSE");
                break;
            case ROW_SCREEN_MODE:
                lbl = "SCREEN MODE";
                snprintf(val_buf, sizeof(val_buf), "< %s >", psz_layout_label(st->screen_mode));
                break;
            case ROW_WIDESCREEN:
                lbl = "ASPECT RATIO";
                snprintf(val_buf, sizeof(val_buf), "< %s >", psz_aspect_label(st->aspect_mode));
                break;
            case ROW_HUD_PROMPTS:
                lbl = "BUTTON PROMPT BADGES";
                snprintf(val_buf, sizeof(val_buf), "< %s >", st->hud_prompts ? "ON (NATIVE PROMPTS)" : "OFF (CLEAN)");
                break;
            case ROW_CTRL_STYLE:
                lbl = "BUTTON PROMPTS";
                snprintf(val_buf, sizeof(val_buf), "< %s >", psz_ctrl_label(st->controller_style));
                break;
            case ROW_CONFIRM_BTN:
                lbl = "CONFIRM & INTERACT";
                snprintf(val_buf, sizeof(val_buf), "< %s >",
                         st->confirm_south ? "WESTERN (SOUTH = OK/INTERACT)" : "JAPANESE (EAST = OK/INTERACT)");
                break;
            case ROW_LIVE_MENU_WALK:
                lbl = "LIVE MENU WALK";
                snprintf(val_buf, sizeof(val_buf), "< %s >",
                         st->live_menu_walk ? "ON (ANALOG WALK + D-PAD MENU)" : "OFF (CLASSIC)");
                break;
            case ROW_CTRL_TEST:
                lbl = "CONTROLLER CHECK";
                snprintf(val_buf, sizeof(val_buf), "[ TEST ACTION PALETTE & MENU BUTTONS ]");
                break;
            case ROW_CAM_AUTO_FOLLOW:
                lbl = "CAMERA AUTO-FOLLOW";
                snprintf(val_buf, sizeof(val_buf), "< %s >", st->cam_auto_follow ? "ON (CLASSIC)" : "OFF (FREE CAMERA)");
                break;
            case ROW_CAM_RSTICK_SENS:
                lbl = "RIGHT-STICK CAMERA";
                snprintf(val_buf, sizeof(val_buf), "< %d%% SPEED >", st->cam_rstick_sens > 0 ? st->cam_rstick_sens : 100);
                break;
            case ROW_RES_SCALE:
                lbl = "3D RESOLUTION";
                snprintf(val_buf, sizeof(val_buf), "< %s >", psz_res_scale_label(st->res_scale));
                break;
            case ROW_FPS:
                lbl = "FRAME RATE";
                snprintf(val_buf, sizeof(val_buf), "< %d FPS >", st->fps_mode == 60 ? 60 : 30);
                break;
            case ROW_SHOW_FPS:
                lbl = "FPS COUNTER";
                snprintf(val_buf, sizeof(val_buf), "< %s >", st->show_fps ? "ON" : "OFF");
                break;
            case ROW_GRAPHICS_API:
                lbl = "GRAPHICS API";
                snprintf(val_buf, sizeof(val_buf), "< %s >", psz_gpu_label(st->gpu_backend));
                break;
            case ROW_TEXT_FONT:
                lbl = "TEXT FONT";
                snprintf(val_buf, sizeof(val_buf), "< %s >", st->font_mode ? "CLEAN SANS (OCR)" : "CLASSIC DS");
                break;
            case ROW_SKIP_INTRO:
                lbl = "SKIP INTRO LOGOS";
                snprintf(val_buf, sizeof(val_buf), "< %s >", st->skip_intro ? "ON (TITLE SCREEN)" : "OFF");
                break;
            default:
                break;
            }

            int ty = rbox.y + (rbox.h - 7 * ts) / 2;
            uint8_t lr = dimmed ? 100 : (is_sel ? 255 : 203);
            uint8_t lg = dimmed ? 116 : (is_sel ? 255 : 213);
            uint8_t lb = dimmed ? 139 : (is_sel ? 255 : 225);
            int lbl_pad = 10 + ts * 4;
            psz_ui_draw_text(ren, rbox.x + lbl_pad, ty, ts, lr, lg, lb, 255, lbl);

            uint8_t vr = (r == ROW_ROM && st->rom_ready) ? 74 : (dimmed ? 90 : (is_sel ? 125 : 56));
            uint8_t vg = (r == ROW_ROM && st->rom_ready) ? 222 : (dimmed ? 105 : (is_sel ? 211 : 189));
            uint8_t vb = (r == ROW_ROM && st->rom_ready) ? 128 : (dimmed ? 128 : (is_sel ? 252 : 248));
            int vw = psz_ui_text_width(val_buf, ts);
            int vx = rbox.x + rbox.w - vw - lbl_pad;
            int min_vx = rbox.x + lbl_pad + psz_ui_text_width(lbl, ts) + 12 * ts;
            if (vx < min_vx) vx = min_vx;
            psz_ui_draw_text(ren, vx, ty, ts, vr, vg, vb, 255, val_buf);
        }

        /* Interactive Controller Button Diamond Tester Modal (when testing_ctrl == 1) */
        if (testing_ctrl) {
            int pplat_t = psz_resolve_prompt_platform(st->controller_style, pad);
            SDL_Rect mdim = { px + pad_x, list_y - 4, panel_w - 2 * pad_x, list_h + 8 };
            SDL_SetRenderDrawColor(ren, 12, 20, 38, 248);
            SDL_RenderFillRect(ren, &mdim);
            SDL_SetRenderDrawColor(ren, 56, 189, 248, 255);
            SDL_RenderDrawRect(ren, &mdim);

            const char *mtitle = "CONTROLLER ALIGNMENT CHECK (COMBAT PALETTE + MENU)";
            psz_ui_draw_text(ren, mdim.x + (mdim.w - psz_ui_text_width(mtitle, ts)) / 2,
                             mdim.y + 10 * ts, ts, 56, 189, 248, 255, mtitle);

            const uint8_t *ks_t = SDL_GetKeyboardState(NULL);
            int held_w = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_X)) || (ks_t && ks_t[SDL_SCANCODE_A]);
            int held_s = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_A)) || (ks_t && ks_t[SDL_SCANCODE_X]);
            int held_e = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_B)) || (ks_t && ks_t[SDL_SCANCODE_Z]);
            int held_n = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_Y)) || (ks_t && ks_t[SDL_SCANCODE_S]);

            int cx = mdim.x + mdim.w / 2;
            int cy = mdim.y + mdim.h / 2 - 6 * ts;
            int rad = 32 * ts;
            if (rad > mdim.h / 4) rad = mdim.h / 4;
            int bsz = 22 * ts;
            if (bsz < 30) bsz = 30;
            struct { int dx, dy, icon, held, seen; const char *role; const char *sub; } dbtns[4] = {
                { -rad * 2,  0,       PSZ_PROMPT_WEST,  held_w, (test_seen_mask & 1), "LEFT = PALETTE 1", "COMBAT SLOT 1" },
                {  0,        rad,     PSZ_PROMPT_SOUTH, held_s, (test_seen_mask & 2), "BOTTOM = PALETTE 2", st->confirm_south ? "MENU OK + SLOT 2" : "MENU BACK + SLOT 2" },
                {  rad * 2,  0,       PSZ_PROMPT_EAST,  held_e, (test_seen_mask & 4), "RIGHT = PALETTE 3", st->confirm_south ? "MENU BACK + SLOT 3" : "MENU OK + SLOT 3" },
                {  0,       -rad,     PSZ_PROMPT_NORTH, held_n, (test_seen_mask & 8), "TOP = MENU / INFO", "START MENU SHORTCUT" },
            };
            for (int k = 0; k < 4; k++) {
                int bx = cx + dbtns[k].dx;
                int by = cy + dbtns[k].dy;
                int bpad = 3 * sub_ts;
                SDL_Rect box = { bx - bsz / 2 - bpad, by - bsz / 2 - bpad, bsz + 2 * bpad, bsz + 2 * bpad };
                if (dbtns[k].held) {
                    SDL_SetRenderDrawColor(ren, 234, 179, 8, 255);
                } else if (dbtns[k].seen) {
                    SDL_SetRenderDrawColor(ren, 22, 101, 52, 230);
                } else {
                    SDL_SetRenderDrawColor(ren, 26, 40, 68, 240);
                }
                SDL_RenderFillRect(ren, &box);
                SDL_SetRenderDrawColor(ren, dbtns[k].held ? 254 : (dbtns[k].seen ? 74 : 96),
                                       dbtns[k].held ? 240 : (dbtns[k].seen ? 222 : 165),
                                       dbtns[k].held ? 138 : (dbtns[k].seen ? 128 : 250), 255);
                SDL_RenderDrawRect(ren, &box);
                psz_draw_prompt_icon(ren, prompt_tex, pplat_t, dbtns[k].icon, bx - bsz / 2, by - bsz / 2, bsz);

                int rw = psz_ui_text_width(dbtns[k].role, sub_ts);
                int sw2 = psz_ui_text_width(dbtns[k].sub, sub_ts);
                int ly_lbl = (k == 3) ? (box.y - 20 * sub_ts) : (box.y + box.h + 5 * sub_ts);
                psz_ui_draw_text(ren, bx - rw / 2, ly_lbl, sub_ts,
                                 dbtns[k].held ? 254 : (dbtns[k].seen ? 74 : 226),
                                 dbtns[k].held ? 240 : (dbtns[k].seen ? 222 : 232),
                                 dbtns[k].held ? 138 : (dbtns[k].seen ? 128 : 240), 255, dbtns[k].role);
                psz_ui_draw_text(ren, bx - sw2 / 2, ly_lbl + 9 * sub_ts, sub_ts, 148, 163, 184, 255, dbtns[k].sub);
            }

            /* Live readout + exit instruction */
            int lw = psz_ui_text_width(test_last_msg, sub_ts);
            psz_ui_draw_text(ren, mdim.x + (mdim.w - lw) / 2, mdim.y + mdim.h - 28 * sub_ts, sub_ts,
                             250, 204, 21, 255, test_last_msg);
            const char *exit_hint = ((test_seen_mask & 7) == 7)
                ? "ALL 3 ACTION PALETTE BUTTONS VERIFIED! PRESS START / ESC / CLICK TO RETURN"
                : "TIP: SWITCH TO 'POSITIONAL (N/S/E/W)' IF LABELS DIFFER  |  START / ESC: DONE";
            int ew = psz_ui_text_width(exit_hint, sub_ts);
            psz_ui_draw_text(ren, mdim.x + (mdim.w - ew) / 2, mdim.y + mdim.h - 15 * sub_ts, sub_ts,
                             ((test_seen_mask & 7) == 7) ? 74 : 148,
                             ((test_seen_mask & 7) == 7) ? 222 : 163,
                             ((test_seen_mask & 7) == 7) ? 128 : 184, 255, exit_hint);
        }

        /* Live CC0 Button Prompt Preview Strip + Status Footer */
        int fy = py + panel_h - footer_h + 6 * sub_ts;
        int pplat = psz_resolve_prompt_platform(st->controller_style, pad);
        int ix = px + pad_x;
        int live_s = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_A));
        int live_e = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_B));
        int live_w = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_X));
        int live_r = (pad && SDL_GameControllerGetButton(pad, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER));
        const int prev_icons[6] = {
            st->confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST,
            st->confirm_south ? PSZ_PROMPT_EAST : PSZ_PROMPT_SOUTH,
            PSZ_PROMPT_WEST, PSZ_PROMPT_SOUTH, PSZ_PROMPT_EAST, PSZ_PROMPT_R
        };
        const int prev_held[6] = {
            st->confirm_south ? live_s : live_e,
            st->confirm_south ? live_e : live_s,
            live_w, live_s, live_e, live_r
        };
        const char *prev_lbls[6] = { "OK", "BACK", "PAL1", "PAL2", "PAL3", "FLIP" };
        for (int k = 0; k < 6; k++) {
            int lbl_w = psz_ui_text_width(prev_lbls[k], sub_ts);
            if (prev_held[k]) {
                SDL_Rect hl = { ix - 3, fy - 3, ic_sz + lbl_w + 10 * sub_ts, ic_sz + 6 };
                SDL_SetRenderDrawColor(ren, 234, 179, 8, 90);
                SDL_RenderFillRect(ren, &hl);
                SDL_SetRenderDrawColor(ren, 250, 204, 21, 255);
                SDL_RenderDrawRect(ren, &hl);
            }
            psz_draw_prompt_icon(ren, prompt_tex, pplat, prev_icons[k], ix, fy, ic_sz);
            psz_ui_draw_text(ren, ix + ic_sz + 4 * sub_ts, fy + (ic_sz - 7 * sub_ts) / 2, sub_ts,
                             prev_held[k] ? 254 : 203, prev_held[k] ? 240 : 213, prev_held[k] ? 138 : 225,
                             255, prev_lbls[k]);
            ix += ic_sz + lbl_w + 14 * sub_ts;
        }

        int sy_msg = fy + ic_sz + 6 * sub_ts;
        if (st->status_msg[0]) {
            psz_ui_draw_text(ren, px + pad_x, sy_msg, sub_ts,
                             st->status_is_err ? 248 : 74,
                             st->status_is_err ? 113 : 222,
                             st->status_is_err ? 113 : 128, 255, st->status_msg);
        }
        const char *hint_line = pad
            ? (st->in_game_overlay
                ? "D-PAD/STICK: NAV   L/R: PAGE   LEFT/RIGHT: CHANGE   START/BACK: APPLY & RESUME"
                : "D-PAD/STICK: NAV   L/R: PAGE   LEFT/RIGHT: CHANGE   START: LAUNCH")
            : "ARROWS: NAV   LEFT/RIGHT: CHANGE   F1: SETUP   F2: LAYOUT   F6: SCALE   F7: FPS";
        psz_ui_draw_text(ren, px + pad_x, sy_msg + 7 * sub_ts + 5 * sub_ts, sub_ts,
                         148, 163, 184, 255, hint_line);

        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

done:
    for (int pl = 0; pl < 4; pl++) {
        for (int ic = 0; ic < 8; ic++) {
            if (prompt_tex[pl][ic]) SDL_DestroyTexture(prompt_tex[pl][ic]);
        }
    }
    return ret_code;
}

#endif /* PSZ_SETUP_UI_H */
