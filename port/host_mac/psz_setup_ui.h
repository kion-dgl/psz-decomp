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
    if (!ren || !txt) return;
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    int cx = x;
    for (const char *p = txt; *p; p++) {
        int ch = toupper((unsigned char)*p);
        if (ch < 32 || ch > 95) ch = '?';
        const uint8_t *rows = k_psz_font5x7[ch - 32];
        for (int ry = 0; ry < 7; ry++) {
            uint8_t bits = rows[ry];
            if (!bits) continue;
            for (int rx = 0; rx < 5; rx++) {
                if (bits & (1u << (4 - rx))) {
                    SDL_Rect rc = { cx + rx * scale, y + ry * scale, scale, scale };
                    SDL_RenderFillRect(ren, &rc);
                }
            }
        }
        cx += 6 * scale;
    }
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
    int controller_style;  /* PSZ_CTRL_AUTO / PLAYSTATION / XBOX / SWITCH / KEYBOARD */
    int confirm_south;     /* 1 = South (PS X / Xbox A), 0 = East (PS O / Switch A) */
    int res_scale;         /* 1..GX_MAX_SCALE */
    int fps_mode;          /* 60 or 30 */
    int gpu_backend;       /* PSZ_GPU_AUTO / D3D11 / D3D12 / VULKAN / OPENGL / METAL / SOFTWARE */
    int rom_ready;         /* 1 if a valid ROM is already configured */
    int assets_ready;      /* 1 if extracted assets (GLB/PNG/OGG/MPV) manifest is ready */
    int in_game_overlay;   /* 1 if opened via F1 while game is running */
    char rom_display[256]; /* basename or status string */
    char assets_display[128]; /* extracted asset counts or prompt */
    char status_msg[256];
    int status_is_err;
} PszSetupState;

typedef int (*PszRomCandidateCb)(void *userdata, const char *path, char *err_out, size_t err_cap);
typedef int (*PszRomBrowseCb)(void *userdata, char *out_path, size_t out_cap);
typedef int (*PszExtractAssetsCb)(void *userdata, SDL_Window *win, SDL_Renderer *ren,
                                  char *assets_disp_out, size_t disp_cap,
                                  char *status_out, size_t status_cap);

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
    if (c == PSZ_CTRL_PLAYSTATION) return "PLAYSTATION (CC0)";
    if (c == PSZ_CTRL_XBOX) return "XBOX (CC0)";
    if (c == PSZ_CTRL_SWITCH) return "NINTENDO SWITCH (CC0)";
    if (c == PSZ_CTRL_KEYBOARD) return "KEYBOARD (CC0)";
    return "AUTO-DETECT (CC0)";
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

static int psz_resolve_prompt_platform(int ctrl_style, SDL_GameController *pad) {
    if (ctrl_style == PSZ_CTRL_PLAYSTATION) return PSZ_PROMPT_PLAT_PS;
    if (ctrl_style == PSZ_CTRL_XBOX)        return PSZ_PROMPT_PLAT_XBOX;
    if (ctrl_style == PSZ_CTRL_SWITCH)      return PSZ_PROMPT_PLAT_SWITCH;
    if (ctrl_style == PSZ_CTRL_KEYBOARD)    return PSZ_PROMPT_PLAT_KB;
    if (pad) {
        const char *name = SDL_GameControllerName(pad);
        if (name) {
            if (strstr(name, "PS4") || strstr(name, "PS5") || strstr(name, "PS3") ||
                strstr(name, "DualShock") || strstr(name, "DualSense") ||
                strstr(name, "PlayStation") || strstr(name, "Vita")) {
                return PSZ_PROMPT_PLAT_PS;
            }
            if (strstr(name, "Switch") || strstr(name, "Nintendo") || strstr(name, "Joy-Con") ||
                strstr(name, "Pro Controller")) {
                return PSZ_PROMPT_PLAT_SWITCH;
            }
        }
        return PSZ_PROMPT_PLAT_XBOX;
    }
    return PSZ_PROMPT_PLAT_KB;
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

#ifdef PSZ_EXTRACT_MAIN_H
typedef struct {
    const char      *rom_path;
    const char      *out_dir;
    PszExtractOpts   opts;
    PszExtractStats  stats;
    SDL_mutex       *mu;
    int              stage;
    int              done;
    int              total;
    char             stage_label[96];
    char             item[256];
    volatile int     cancel_flag;
    volatile int     finished;
} PszExtractThreadCtx;

static void psz_extract_ui_prog_cb(int stage, const char *stage_label,
                                   int done, int total, const char *item, void *user) {
    PszExtractThreadCtx *c = (PszExtractThreadCtx *)user;
    if (!c || !c->mu) return;
    SDL_LockMutex(c->mu);
    c->stage = stage;
    c->done = done;
    c->total = total > 0 ? total : 1;
    snprintf(c->stage_label, sizeof(c->stage_label), "%s", stage_label ? stage_label : "");
    snprintf(c->item, sizeof(c->item), "%s", item ? item : "");
    SDL_UnlockMutex(c->mu);
}

static int SDLCALL psz_extract_worker_thread(void *data) {
    PszExtractThreadCtx *c = (PszExtractThreadCtx *)data;
    psz_extract_all_assets(c->rom_path, c->out_dir, &c->opts,
                           psz_extract_ui_prog_cb, c, &c->cancel_flag, &c->stats);
    c->finished = 1;
    return 0;
}

/* Modal SDL2 Progress Screen for One-Step ROM Asset Extraction (GLB / PNG / OGG / MPV).
 * Returns 1 if completed cleanly, 0 if cancelled or failed.
 */
static int psz_run_extract_progress_ui(SDL_Window *win, SDL_Renderer *ren,
                                       const char *rom_path, const char *out_dir,
                                       const PszExtractOpts *opts_in, PszExtractStats *stats_out) {
    if (!win || !ren || !rom_path || !out_dir) return 0;
    PszExtractThreadCtx *ctx = (PszExtractThreadCtx *)calloc(1, sizeof(PszExtractThreadCtx));
    if (!ctx) return 0;
    ctx->rom_path = rom_path;
    ctx->out_dir = out_dir;
    ctx->opts = opts_in ? *opts_in : psz_extract_default_opts();
    ctx->mu = SDL_CreateMutex();
    snprintf(ctx->stage_label, sizeof(ctx->stage_label), "PREPARING ASSET EXTRACTION...");
    ctx->total = 1;

    uint32_t t0_ms = SDL_GetTicks();
    SDL_Thread *th = SDL_CreateThread(psz_extract_worker_thread, "psz_extract", ctx);
    if (!th) {
        psz_extract_all_assets(rom_path, out_dir, &ctx->opts, NULL, NULL, NULL, &ctx->stats);
        ctx->finished = 1;
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    while (!ctx->finished) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                ctx->cancel_flag = 1;
            } else if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) {
                ctx->cancel_flag = 1;
            } else if (ev.type == SDL_CONTROLLERBUTTONDOWN && ev.cbutton.button == SDL_CONTROLLER_BUTTON_B) {
                ctx->cancel_flag = 1;
            }
        }

        int stage = 0, done = 0, total = 1;
        char slbl[96], itm[256];
        SDL_LockMutex(ctx->mu);
        stage = ctx->stage;
        done = ctx->done;
        total = ctx->total > 0 ? ctx->total : 1;
        snprintf(slbl, sizeof(slbl), "%s", ctx->stage_label);
        snprintf(itm, sizeof(itm), "%s", ctx->item);
        SDL_UnlockMutex(ctx->mu);

        int ww = 960, wh = 544;
        SDL_GetRendererOutputSize(ren, &ww, &wh);
        int pw = (ww * 80) / 100;
        if (pw > 820) pw = 820;
        if (pw < 420) pw = ww - 24;
        int ph = (wh * 62) / 100;
        if (ph > 380) ph = 380;
        if (ph < 260) ph = wh - 24;
        int px = (ww - pw) / 2;
        int py = (wh - ph) / 2;
        int ts = (pw >= 640 && ph >= 300) ? 2 : 1;

        SDL_SetRenderDrawColor(ren, 10, 15, 28, 255);
        SDL_RenderClear(ren);
        SDL_Rect top_glow = { 0, 0, ww, 4 };
        SDL_SetRenderDrawColor(ren, 56, 189, 248, 255);
        SDL_RenderFillRect(ren, &top_glow);

        SDL_Rect card = { px, py, pw, ph };
        SDL_SetRenderDrawColor(ren, 18, 26, 44, 255);
        SDL_RenderFillRect(ren, &card);
        SDL_SetRenderDrawColor(ren, 56, 189, 248, 255);
        SDL_RenderDrawRect(ren, &card);

        psz_ui_draw_text(ren, px + 24, py + 20, ts, 56, 189, 248, 255, "PHANTASY STAR ZERO - ONE-STEP ASSET SETUP");
        psz_ui_draw_text(ren, px + 24, py + 20 + 12 * ts, 1, 148, 163, 184, 255,
                         "EXTRACTING GLB 3D MODELS, PNG TEXTURES, OGG AUDIO & MPV CUTSCENES FROM YOUR ROM");

        /* Stage progress math (weighted across 4 stages: PNG 15%, GLB 15%, OGG 55%, MPV 15%) */
        float st_frac = (float)done / (float)total;
        if (st_frac < 0.0f) st_frac = 0.0f;
        if (st_frac > 1.0f) st_frac = 1.0f;
        float overall = 0.0f;
        if (stage == PSZ_EXTRACT_STAGE_PNG)      overall = 0.02f + 0.14f * st_frac;
        else if (stage == PSZ_EXTRACT_STAGE_GLB) overall = 0.16f + 0.14f * st_frac;
        else if (stage == PSZ_EXTRACT_STAGE_OGG) overall = 0.30f + 0.55f * st_frac;
        else if (stage == PSZ_EXTRACT_STAGE_MPV) overall = 0.85f + 0.14f * st_frac;
        else if (stage >= PSZ_EXTRACT_STAGE_DONE) overall = 1.0f;
        else overall = 0.02f;
        int pct = (int)(overall * 100.0f + 0.5f);
        if (pct > 100) pct = 100;

        uint32_t elapsed_s = (SDL_GetTicks() - t0_ms) / 1000u;
        char step_hdr[160];
        int st_num = (stage >= 1 && stage <= 4) ? stage : (stage >= 5 ? 4 : 1);
        snprintf(step_hdr, sizeof(step_hdr), "STAGE %d/4: %s  (%d%% - %02u:%02u)",
                 st_num, slbl, pct, elapsed_s / 60u, elapsed_s % 60u);
        int by = py + ph / 2 - 36;
        psz_ui_draw_text(ren, px + 24, by - 22, ts > 1 ? 2 : 1, 240, 248, 255, 255, step_hdr);

        /* Overall progress bar */
        SDL_Rect bar_bg = { px + 24, by + 6, pw - 48, 26 };
        SDL_SetRenderDrawColor(ren, 12, 20, 36, 255);
        SDL_RenderFillRect(ren, &bar_bg);
        SDL_SetRenderDrawColor(ren, 45, 72, 118, 255);
        SDL_RenderDrawRect(ren, &bar_bg);

        int fill_w = (int)((float)(bar_bg.w - 4) * overall);
        if (fill_w > 0) {
            SDL_Rect bar_fg = { bar_bg.x + 2, bar_bg.y + 2, fill_w, bar_bg.h - 4 };
            SDL_SetRenderDrawColor(ren, ctx->cancel_flag ? 245 : 56, ctx->cancel_flag ? 158 : 189, ctx->cancel_flag ? 11 : 248, 255);
            SDL_RenderFillRect(ren, &bar_fg);
        }

        /* Stage sub-bar */
        SDL_Rect sbar_bg = { px + 24, by + 40, pw - 48, 10 };
        SDL_SetRenderDrawColor(ren, 12, 20, 36, 255);
        SDL_RenderFillRect(ren, &sbar_bg);
        int sfill_w = (int)((float)(sbar_bg.w - 2) * st_frac);
        if (sfill_w > 0) {
            SDL_Rect sbar_fg = { sbar_bg.x + 1, sbar_bg.y + 1, sfill_w, sbar_bg.h - 2 };
            SDL_SetRenderDrawColor(ren, 74, 222, 128, 255);
            SDL_RenderFillRect(ren, &sbar_fg);
        }

        /* Current item line (truncate from left if long) */
        char item_disp[112];
        size_t ilen = strlen(itm);
        if (ilen > 76) snprintf(item_disp, sizeof(item_disp), "[%d/%d] ...%s", done, total, itm + (ilen - 70));
        else           snprintf(item_disp, sizeof(item_disp), "[%d/%d] %s", done, total, itm);
        psz_ui_draw_text(ren, px + 24, by + 62, 1, 148, 163, 184, 255, item_disp);

        const char *foot = ctx->cancel_flag ? "CANCELLING... FINISHING CURRENT FILE"
                                            : "PRESS ESC OR CONTROLLER B TO SKIP/CANCEL (YOU CAN RE-RUN ANYTIME IN F1 SETUP)";
        psz_ui_draw_text(ren, px + 24, py + ph - 28, 1,
                         ctx->cancel_flag ? 250 : 120,
                         ctx->cancel_flag ? 204 : 140,
                         ctx->cancel_flag ? 21  : 170, 255, foot);

        SDL_RenderPresent(ren);
        SDL_Delay(16);
    }

    if (th) SDL_WaitThread(th, NULL);
    int ok = ctx->stats.ok && !ctx->stats.cancelled;
    if (stats_out) *stats_out = ctx->stats;
    if (ctx->mu) SDL_DestroyMutex(ctx->mu);
    free(ctx);
    return ok;
}
#endif /* PSZ_EXTRACT_MAIN_H */

/* Modal SDL2 Setup & Config Screen.
 * Returns: 1 = Launch / Resume game, 0 = Quit / Cancelled.
 */
static int psz_run_setup_screen(SDL_Window *win, SDL_Renderer *ren, SDL_GameController *pad,
                                PszSetupState *st, int max_scale,
                                PszRomCandidateCb on_rom_file, PszRomBrowseCb on_browse,
                                PszExtractAssetsCb on_extract_assets, void *cb_ctx) {
    if (!win || !ren || !st) return st && st->rom_ready ? 1 : 0;

    enum {
        ROW_ROM = 0,
        ROW_EXTRACT_ASSETS,
        ROW_SCREEN_MODE,
        ROW_WIDESCREEN,
        ROW_HUD_PROMPTS,
        ROW_CTRL_STYLE,
        ROW_CONFIRM_BTN,
        ROW_RES_SCALE,
        ROW_FPS,
        ROW_GRAPHICS_API,
        ROW_LAUNCH,
        ROW_COUNT
    };

    SDL_Texture *prompt_tex[4][8];
    for (int pl = 0; pl < 4; pl++) {
        for (int ic = 0; ic < 8; ic++) {
            prompt_tex[pl][ic] = psz_create_prompt_tex(ren, pl, ic);
        }
    }

    int sel = st->rom_ready ? ROW_LAUNCH : ROW_ROM;
    SDL_EventState(SDL_DROPFILE, SDL_ENABLE);
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    int ret_code = 0;
    uint32_t last_axis_ms = 0;
    for (;;) {
        int ww = 960, wh = 544;
        SDL_GetRendererOutputSize(ren, &ww, &wh);
        int win_w = 960, win_h = 544;
        SDL_GetWindowSize(win, &win_w, &win_h);
        float sx_scale = (win_w > 0) ? ((float)ww / (float)win_w) : 1.0f;
        float sy_scale = (win_h > 0) ? ((float)wh / (float)win_h) : 1.0f;

        /* Compute layout metrics dynamically so it fits 960x544 Vita, 1280x720, HiDPI, etc. */
        int panel_w = (ww * 86) / 100;
        if (panel_w > 980) panel_w = 980;
        if (panel_w < 460) panel_w = ww - 20;
        int panel_h = (wh * 90) / 100;
        if (panel_h > 680) panel_h = 680;
        if (panel_h < 390) panel_h = wh - 20;
        int px = (ww - panel_w) / 2;
        int py = (wh - panel_h) / 2;
        int ts = (panel_h >= 540 && panel_w >= 740) ? 2 : 1;
        int header_h = (ts == 2) ? 72 : 46;
        int footer_h = (ts == 2) ? 84 : 62;
        int list_y = py + header_h;
        int list_h = panel_h - header_h - footer_h;
        int row_h = list_h / ROW_COUNT;
        if (row_h < 24) row_h = 24;

        SDL_Event ev;
        int move_y = 0, move_x = 0, activate = 0;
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
                if (k == SDLK_ESCAPE || k == SDLK_F1) {
                    if (st->in_game_overlay && st->rom_ready) { ret_code = 1; goto done; }
                    if (k == SDLK_ESCAPE && !st->in_game_overlay) { ret_code = 0; goto done; }
                } else if (k == SDLK_UP || k == SDLK_w) move_y = -1;
                else if (k == SDLK_DOWN || k == SDLK_s) move_y = 1;
                else if (k == SDLK_LEFT || k == SDLK_a) move_x = -1;
                else if (k == SDLK_RIGHT || k == SDLK_d) move_x = 1;
                else if (k == SDLK_RETURN || k == SDLK_SPACE || k == SDLK_z) activate = 1;
            } else if (ev.type == SDL_CONTROLLERBUTTONDOWN) {
                int b = ev.cbutton.button;
                if (b == SDL_CONTROLLER_BUTTON_DPAD_UP) move_y = -1;
                else if (b == SDL_CONTROLLER_BUTTON_DPAD_DOWN) move_y = 1;
                else if (b == SDL_CONTROLLER_BUTTON_DPAD_LEFT) move_x = -1;
                else if (b == SDL_CONTROLLER_BUTTON_DPAD_RIGHT) move_x = 1;
                else if (b == SDL_CONTROLLER_BUTTON_A || b == SDL_CONTROLLER_BUTTON_START) activate = 1;
                else if (b == SDL_CONTROLLER_BUTTON_B && st->in_game_overlay && st->rom_ready) { ret_code = 1; goto done; }
            } else if (ev.type == SDL_MOUSEMOTION) {
                int mx = (int)((float)ev.motion.x * sx_scale);
                int my = (int)((float)ev.motion.y * sy_scale);
                if (mx >= px + 16 && mx <= px + panel_w - 16 && my >= list_y && my < list_y + ROW_COUNT * row_h) {
                    sel = (my - list_y) / row_h;
                }
            } else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                int mx = (int)((float)ev.button.x * sx_scale);
                int my = (int)((float)ev.button.y * sy_scale);
                if (mx >= px + 16 && mx <= px + panel_w - 16 && my >= list_y && my < list_y + ROW_COUNT * row_h) {
                    sel = (my - list_y) / row_h;
                    if (sel == ROW_ROM || sel == ROW_EXTRACT_ASSETS || sel == ROW_LAUNCH) activate = 1;
                    else move_x = 1;
                }
            }
        }

        if (pad) {
            uint32_t now = SDL_GetTicks();
            if (now - last_axis_ms > 180) {
                int16_t lx = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX);
                int16_t ly = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY);
                if (ly < -16000) { move_y = -1; last_axis_ms = now; }
                else if (ly > 16000) { move_y = 1; last_axis_ms = now; }
                else if (lx < -16000) { move_x = -1; last_axis_ms = now; }
                else if (lx > 16000) { move_x = 1; last_axis_ms = now; }
            }
        }

        if (move_y != 0) sel = (sel + move_y + ROW_COUNT) % ROW_COUNT;

        if (move_x != 0 || (activate && sel != ROW_ROM && sel != ROW_EXTRACT_ASSETS && sel != ROW_LAUNCH)) {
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
            case ROW_CTRL_STYLE:
                st->controller_style = (st->controller_style + dir + 5) % 5;
                if (st->controller_style == PSZ_CTRL_SWITCH) st->confirm_south = 0;
                else if (st->controller_style == PSZ_CTRL_PLAYSTATION || st->controller_style == PSZ_CTRL_XBOX) st->confirm_south = 1;
                break;
            case ROW_CONFIRM_BTN:
                st->confirm_south = !st->confirm_south;
                break;
            case ROW_RES_SCALE:
                st->res_scale = ((st->res_scale - 1 + dir + max_scale) % max_scale) + 1;
                break;
            case ROW_FPS:
                st->fps_mode = (st->fps_mode == 60) ? 30 : 60;
                break;
            case ROW_GRAPHICS_API:
                st->gpu_backend = psz_gpu_cycle_option(st->gpu_backend, dir);
                break;
            default:
                break;
            }
        }

        if (activate && sel == ROW_ROM && on_browse && on_rom_file) {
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
        } else if (activate && sel == ROW_EXTRACT_ASSETS) {
            if (!st->rom_ready) {
                snprintf(st->status_msg, sizeof(st->status_msg), "DROP OR BROWSE YOUR .NDS ROM FIRST BEFORE EXTRACTING!");
                st->status_is_err = 1;
                sel = ROW_ROM;
            } else if (on_extract_assets) {
                char disp[128] = {0}, smsg[256] = {0};
                int ok = on_extract_assets(cb_ctx, win, ren, disp, sizeof(disp), smsg, sizeof(smsg));
                if (disp[0]) snprintf(st->assets_display, sizeof(st->assets_display), "%s", disp);
                if (ok) {
                    st->assets_ready = 1;
                    snprintf(st->status_msg, sizeof(st->status_msg), "%s",
                             smsg[0] ? smsg : "ALL ASSETS EXTRACTED (GLB/PNG/OGG/MPV)!");
                    st->status_is_err = 0;
                    sel = ROW_LAUNCH;
                } else {
                    snprintf(st->status_msg, sizeof(st->status_msg), "%s",
                             smsg[0] ? smsg : "ASSET EXTRACTION CANCELLED OR INCOMPLETE.");
                    st->status_is_err = 1;
                }
            }
        } else if (activate && sel == ROW_LAUNCH) {
            if (st->rom_ready) {
                if (!st->in_game_overlay && !st->assets_ready && on_extract_assets) {
                    char disp[128] = {0}, smsg[256] = {0};
                    if (on_extract_assets(cb_ctx, win, ren, disp, sizeof(disp), smsg, sizeof(smsg))) {
                        st->assets_ready = 1;
                    }
                    if (disp[0]) snprintf(st->assets_display, sizeof(st->assets_display), "%s", disp);
                }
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
        SDL_Rect top_glow = { 0, 0, ww, 4 };
        SDL_SetRenderDrawColor(ren, 56, 189, 248, 255);
        SDL_RenderFillRect(ren, &top_glow);

        /* Main card */
        SDL_Rect card = { px, py, panel_w, panel_h };
        SDL_SetRenderDrawColor(ren, 18, 26, 44, 255);
        SDL_RenderFillRect(ren, &card);
        SDL_SetRenderDrawColor(ren, 45, 72, 118, 255);
        SDL_RenderDrawRect(ren, &card);

        /* Header */
        const char *hdr = st->in_game_overlay ? "PHANTASY STAR ZERO - DISPLAY & INPUT SETTINGS"
                                              : "PHANTASY STAR ZERO - FIRST-BOOT SETUP";
        psz_ui_draw_text(ren, px + 24, py + 16, ts, 56, 189, 248, 255, hdr);
        psz_ui_draw_text(ren, px + 24, py + 16 + 11 * ts, 1, 148, 163, 184, 255,
                         "DRAG & DROP YOUR .NDS ROM ONTO THIS WINDOW OR SELECT OPTIONS BELOW (F1 ANYTIME)");

        /* Rows */
        char val_buf[128];
        for (int r = 0; r < ROW_COUNT; r++) {
            int ry = list_y + r * row_h;
            SDL_Rect rbox = { px + 18, ry + 2, panel_w - 36, row_h - 4 };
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
                const char *ltxt = st->in_game_overlay ? "[ APPLY & RESUME GAME ]"
                                                       : (st->rom_ready
                                                          ? ((!st->assets_ready && on_extract_assets)
                                                             ? "[ EXTRACT ASSETS & LAUNCH ]"
                                                             : "[ LAUNCH PHANTASY STAR ZERO ]")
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
            case ROW_EXTRACT_ASSETS:
                lbl = "GAME ASSETS";
                snprintf(val_buf, sizeof(val_buf), "%s",
                         st->assets_display[0] ? st->assets_display
                                               : (st->assets_ready ? "EXTRACTED (ENTER TO RE-EXTRACT)"
                                                                   : "NOT EXTRACTED (ENTER TO EXTRACT ALL)"));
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
                lbl = "SINGLE-SCREEN HUD";
                snprintf(val_buf, sizeof(val_buf), "< %s >", st->hud_prompts ? "ON (NATIVE PROMPTS)" : "OFF (CLEAN)");
                break;
            case ROW_CTRL_STYLE:
                lbl = "BUTTON PROMPTS";
                snprintf(val_buf, sizeof(val_buf), "< %s >", psz_ctrl_label(st->controller_style));
                break;
            case ROW_CONFIRM_BTN:
                lbl = "CONFIRM BUTTON";
                snprintf(val_buf, sizeof(val_buf), "< %s >",
                         st->confirm_south ? "SOUTH (PS X / XBOX A)" : "EAST (PS O / SWITCH A)");
                break;
            case ROW_RES_SCALE:
                lbl = "3D RESOLUTION";
                snprintf(val_buf, sizeof(val_buf), "< %dX HD >", st->res_scale);
                break;
            case ROW_FPS:
                lbl = "FRAME RATE";
                snprintf(val_buf, sizeof(val_buf), "< %d FPS >", st->fps_mode == 60 ? 60 : 30);
                break;
            case ROW_GRAPHICS_API:
                lbl = "GRAPHICS API";
                snprintf(val_buf, sizeof(val_buf), "< %s >", psz_gpu_label(st->gpu_backend));
                break;
            default:
                break;
            }

            int ty = rbox.y + (rbox.h - 7 * ts) / 2;
            uint8_t lr = dimmed ? 100 : (is_sel ? 255 : 203);
            uint8_t lg = dimmed ? 116 : (is_sel ? 255 : 213);
            uint8_t lb = dimmed ? 139 : (is_sel ? 255 : 225);
            psz_ui_draw_text(ren, rbox.x + 14, ty, ts, lr, lg, lb, 255, lbl);

            int is_ready_row = (r == ROW_ROM && st->rom_ready) || (r == ROW_EXTRACT_ASSETS && st->assets_ready);
            uint8_t vr = is_ready_row ? 74 : (dimmed ? 90 : 56);
            uint8_t vg = is_ready_row ? 222 : (dimmed ? 105 : 189);
            uint8_t vb = is_ready_row ? 128 : (dimmed ? 128 : 248);
            int vw = psz_ui_text_width(val_buf, ts);
            int vx = rbox.x + rbox.w - vw - 14;
            if (vx < rbox.x + 180) vx = rbox.x + 180;
            psz_ui_draw_text(ren, vx, ty, ts, vr, vg, vb, 255, val_buf);
        }

        /* Live CC0 Button Prompt Preview Strip + Status Footer */
        int fy = py + panel_h - footer_h + 6;
        int pplat = psz_resolve_prompt_platform(st->controller_style, pad);
        int ic_sz = (ts == 2) ? 24 : 18;
        int ix = px + 24;
        const int prev_icons[6] = {
            st->confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST,
            st->confirm_south ? PSZ_PROMPT_EAST : PSZ_PROMPT_SOUTH,
            PSZ_PROMPT_WEST, PSZ_PROMPT_NORTH, PSZ_PROMPT_L, PSZ_PROMPT_R
        };
        const char *prev_lbls[6] = { "OK", "BACK", "HEAVY", "ACT", "CAM", "PAL" };
        for (int k = 0; k < 6; k++) {
            SDL_Texture *pt = prompt_tex[pplat][prev_icons[k]];
            if (pt) {
                SDL_Rect dst = { ix, fy, ic_sz, ic_sz };
                SDL_RenderCopy(ren, pt, NULL, &dst);
            }
            psz_ui_draw_text(ren, ix + ic_sz + 4, fy + (ic_sz - 7) / 2, 1, 203, 213, 225, 255, prev_lbls[k]);
            ix += ic_sz + psz_ui_text_width(prev_lbls[k], 1) + 18;
        }

        int sy_msg = fy + ic_sz + 8;
        if (st->status_msg[0]) {
            psz_ui_draw_text(ren, px + 24, sy_msg, 1,
                             st->status_is_err ? 248 : 74,
                             st->status_is_err ? 113 : 222,
                             st->status_is_err ? 113 : 128, 255, st->status_msg);
        }
        psz_ui_draw_text(ren, px + 24, sy_msg + 14, 1, 148, 163, 184, 255,
                         "F1: SETUP   F2: LAYOUT   F8: ASPECT   TAB: MENU/MAP VIEW   F6: SCALE   F7: FPS");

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
