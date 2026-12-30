/* Single-Screen Custom Frontend UI for Phantasy Star Zero (psz-godot reference style).
 *
 * Renders clean, modern, controller-first icy-blue chamfered PSZ panels with warm amber
 * selection pills and CC0 PlayStation/Xbox/Switch/Keyboard button prompt bars directly
 * over the live widescreen 3D Eng0 backdrop (Title clouds, Select File/Mode 3D character
 * showcase, Create Character 3D studio) — ZERO Picture-in-Picture!
 *
 * Shared across macOS, Windows, Linux, and PS Vita SDL2 hosts.
 */
#ifndef PSZ_FRONTEND_UI_H
#define PSZ_FRONTEND_UI_H

#include <SDL.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "psz_frontend_state.h"
#include "psz_shop_state.h"
#include "psz_submenu_state.h"
#include "psz_field_map.h"
#include "psz_prompts.h"
#include "psz_ui_skin.h"

/* Forward declarations from psz_setup_ui.h (included before this header) */
static void psz_ui_draw_text(SDL_Renderer *ren, int x, int y, int scale,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *s);
static int  psz_ui_text_width(const char *s, int scale);

static void fe_fill_rect(SDL_Renderer *ren, int x, int y, int w, int h,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_Rect rc = { x, y, w, h };
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    SDL_RenderFillRect(ren, &rc);
}

static void fe_draw_rect(SDL_Renderer *ren, int x, int y, int w, int h,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    SDL_Rect rc = { x, y, w, h };
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    SDL_RenderDrawRect(ren, &rc);
}

/* Proportional font/spacing scaler anchored at 544p reference height (stays 1:1 crisp on 1080p & 2x Retina) */
static inline int fe_spx(SDL_Rect vp, int base_544) {
    int v = (vp.h * base_544 + 272) / 544;
    return (v < 11) ? 11 : v;
}

/* Forward declarations for chamfered PSZ design primitives (defined below) */
static void psz_fill_chamfer(SDL_Renderer *ren, int x, int y, int w, int h, int cut,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t a);
static void psz_draw_chamfer_border(SDL_Renderer *ren, int x, int y, int w, int h, int cut,
                                    uint8_t r, uint8_t g, uint8_t b, uint8_t a);
static void psz_draw_glass_panel(SDL_Renderer *ren, int x, int y, int w, int h, int cut);
static void psz_draw_psz_inner_box(SDL_Renderer *ren, int x, int y, int w, int h);

/* Shared header tab height helper for fe_draw_psz_window (scales smoothly from 544p through 4K Retina) */
static inline int fe_window_rib_h(int h, int text_sc) {
    int rib_h = 22 + text_sc * 5;
    if (h > 400) {
        int scaled_rib = (h * 72) / 1000;
        if (scaled_rib > rib_h) rib_h = scaled_rib;
    }
    if (rib_h > 140) rib_h = 140;
    return rib_h;
}

/* Draw authentic Mock 1 chamfered icy-blue PSZ window with angled steel-blue header tab */
static void fe_draw_psz_window(SDL_Renderer *ren, int x, int y, int w, int h,
                               int text_sc, const char *title) {
    int cut = (h >= 720) ? 14 : ((text_sc >= 2) ? 10 : 7);
    /* Soft drop shadow */
    psz_fill_chamfer(ren, x + 4, y + 5, w, h, cut, 8, 18, 34, 96);
    /* Pale icy-blue metallic outer shell */
    psz_fill_chamfer(ren, x, y, w, h, cut, 184, 214, 238, 240);
    /* Subtle PSZ horizontal scanlines */
    SDL_SetRenderDrawColor(ren, 128, 168, 206, 36);
    for (int sy = y + cut; sy < y + h - cut; sy += 4) {
        SDL_RenderDrawLine(ren, x + 3, sy, x + w - 4, sy);
    }
    /* Crisp outer dark-steel border + bright white inner rim */
    psz_draw_chamfer_border(ren, x, y, w, h, cut, 56, 86, 122, 255);
    psz_draw_chamfer_border(ren, x + 1, y + 1, w - 2, h - 2, cut > 1 ? cut - 1 : 0, 236, 248, 255, 240);
    psz_draw_chamfer_border(ren, x + 3, y + 3, w - 6, h - 6, cut > 3 ? cut - 3 : 0, 124, 158, 194, 210);

    /* Mock 1 angled steel-blue header tab flush inside top-left chamfer */
    int rib_h = fe_window_rib_h(h, text_sc);
    int tab_x = x + 6;
    int tab_y = y + 6;
    int tab_w = (w * 82) / 100;
    int slant = (rib_h * 56) / 100;
    if (slant < 16) slant = 16;
    for (int dy = 0; dy < rib_h; dy++) {
        int lx = tab_x + ((dy < 4) ? (4 - dy) : 0);
        int rx = tab_x + tab_w - (dy * slant) / rib_h;
        int rr = 76 + (dy * 18) / rib_h;
        int gg = 104 + (dy * 22) / rib_h;
        int bb = 138 + (dy * 26) / rib_h;
        SDL_SetRenderDrawColor(ren, (uint8_t)rr, (uint8_t)gg, (uint8_t)bb, 252);
        if (rx > lx) {
            SDL_Rect r1 = { lx, tab_y + dy, rx - lx, 1 };
            SDL_RenderFillRect(ren, &r1);
        }
    }
    /* Top & diagonal bevel on header tab + crisp full-width divider rule below header */
    SDL_SetRenderDrawColor(ren, 224, 240, 254, 215);
    SDL_RenderDrawLine(ren, tab_x + 4, tab_y, tab_x + tab_w, tab_y);
    SDL_RenderDrawLine(ren, tab_x + tab_w, tab_y, tab_x + tab_w - slant, tab_y + rib_h - 1);
    SDL_SetRenderDrawColor(ren, 52, 78, 112, 240);
    SDL_RenderDrawLine(ren, x + 6, tab_y + rib_h, x + w - 7, tab_y + rib_h);
    SDL_SetRenderDrawColor(ren, 232, 246, 255, 200);
    SDL_RenderDrawLine(ren, x + 6, tab_y + rib_h + 1, x + w - 7, tab_y + rib_h + 1);

    if (title && title[0]) {
        int px_h = (rib_h * 60) / 100;
        if (px_h < 13) px_h = 13;
        int tx = tab_x + 12 + (rib_h > 36 ? 4 : 0);
        int ty = tab_y + (rib_h - px_h) / 2;
        psz_hd_draw_text(ren, tx + 1, ty + 1, px_h, 20, 32, 50, 210, title);
        psz_hd_draw_text(ren, tx, ty, px_h, 246, 252, 255, 255, title);
    }
}

/* Draw Mock 1 chamfered PSZ card row: frosted-white unselected, luminous orange-gold selected */
static void fe_draw_pill(SDL_Renderer *ren, int x, int y, int w, int h,
                         int selected, int text_sc, const char *left_txt, const char *right_txt,
                         const char *sub_txt) {
    (void)text_sc;
    int cut = (h >= 60) ? 7 : ((h >= 38) ? 5 : 4);
    if (selected) {
        /* Warm orange-gold vertical gradient matching Mock 1 */
        psz_fill_chamfer(ren, x, y, w, h, cut, 246, 174, 24, 255);
        psz_fill_chamfer(ren, x + 2, y + 2, w - 4, (h * 44) / 100, cut > 2 ? cut - 2 : 1, 255, 206, 62, 185);
        psz_draw_chamfer_border(ren, x, y, w, h, cut, 186, 108, 12, 255);
        psz_draw_chamfer_border(ren, x + 1, y + 1, w - 2, h - 2, cut > 1 ? cut - 1 : 0, 255, 232, 148, 210);
    } else {
        psz_fill_chamfer(ren, x, y, w, h, cut, 244, 249, 254, 236);
        fe_fill_rect(ren, x + cut, y + 1, w - cut * 2, 2, 255, 255, 255, 200);
        psz_draw_chamfer_border(ren, x, y, w, h, cut, 124, 158, 192, 235);
    }

    int has_sub = (sub_txt && sub_txt[0]);
    int main_px = has_sub ? ((h * 34) / 100) : ((h * 48) / 100);
    if (main_px < 13) main_px = 13;
    int sub_px = (h * 25) / 100;
    if (sub_px < 11) sub_px = 11;

    int pad_x = (h >= 54) ? 20 : 14;
    int sq_sz = (main_px * 45) / 100;
    if (sq_sz < 6) sq_sz = 6;
    int tx = x + pad_x;
    if (selected && !has_sub) {
        fe_fill_rect(ren, x + pad_x - 2, y + (h - sq_sz) / 2, sq_sz, sq_sz, 24, 28, 40, 255);
        tx = x + pad_x + sq_sz + (pad_x / 2);
    }

    int main_y;
    if (has_sub) {
        int gap = (h >= 64) ? 6 : 3;
        int block_h = main_px + gap + sub_px;
        main_y = y + (h - block_h) / 2;
        if (main_y < y + 4) main_y = y + 4;
    } else {
        main_y = y + (h - main_px) / 2;
    }

    if (left_txt && left_txt[0]) {
        psz_hd_draw_text(ren, tx, main_y, main_px, 18, 24, 36, 255, left_txt);
    }

    if (right_txt && right_txt[0]) {
        int rw = psz_hd_text_width(main_px, right_txt);
        int rx = x + w - rw - pad_x;
        psz_hd_draw_text(ren, rx, main_y, main_px,
                         selected ? 24 : 36, selected ? 26 : 52, selected ? 38 : 76, 255, right_txt);
    }

    if (has_sub) {
        int gap = (h >= 64) ? 6 : 3;
        int sub_y = main_y + main_px + gap;
        int sx = tx;
        if (selected) {
            /* Signature Mock 1 dark square bullet on second line */
            int bsz = (sub_px * 52) / 100;
            if (bsz < 6) bsz = 6;
            fe_fill_rect(ren, x + pad_x - 2, sub_y + (sub_px - bsz) / 2, bsz, bsz, 22, 24, 34, 255);
            sx = x + pad_x + bsz + (pad_x / 2);
        }
        psz_hd_draw_text(ren, sx, sub_y, sub_px,
                         selected ? 34 : 52, selected ? 28 : 74, selected ? 14 : 102, 255, sub_txt);
    }
}

/* Draw centered-text compact footer button (Mock 1 OPTIONS / VISUAL CHAT | RETURN TO TITLE) */
static void fe_draw_footer_btn(SDL_Renderer *ren, int x, int y, int w, int h,
                               int selected, int text_sc, const char *label) {
    (void)text_sc;
    int cut = (h >= 50) ? 7 : 5;
    if (selected) {
        psz_fill_chamfer(ren, x, y, w, h, cut, 246, 174, 24, 255);
        psz_fill_chamfer(ren, x + 2, y + 2, w - 4, h / 2, cut - 2, 255, 206, 62, 180);
        psz_draw_chamfer_border(ren, x, y, w, h, cut, 186, 108, 12, 255);
    } else {
        psz_fill_chamfer(ren, x, y, w, h, cut, 246, 250, 255, 240);
        psz_draw_chamfer_border(ren, x, y, w, h, cut, 118, 152, 188, 240);
    }
    int px_h = (h * 42) / 100;
    if (px_h < 12) px_h = 12;
    int tw = psz_hd_text_width(px_h, label);
    while (tw > w - 16 && px_h > 10) {
        px_h--;
        tw = psz_hd_text_width(px_h, label);
    }
    psz_hd_draw_text(ren, x + (w - tw) / 2, y + (h - px_h) / 2, px_h, 20, 28, 42, 255, label);
}

typedef struct {
    int         icon;
    const char *label;
} PszHintItem;

/* Draw centered bottom controller hint bar with CC0 PlayStation/Xbox/Switch/Keyboard icons */
static void fe_draw_hint_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                             int plat, const PszHintItem *items, int count) {
    int ic = (vp.h >= 620) ? 24 : 20;
    int tsc = (vp.h >= 720) ? 2 : 1;
    int bar_h = ic + 14;
    int total_w = 18;
    for (int i = 0; i < count; i++) {
        total_w += ic + 6 + psz_ui_text_width(items[i].label, tsc) + 20;
    }
    int bar_w = total_w;
    if (bar_w > vp.w - 24) bar_w = vp.w - 24;
    int bx = vp.x + (vp.w - bar_w) / 2;
    int by = vp.y + vp.h - bar_h - 10;

    fe_fill_rect(ren, bx, by, bar_w, bar_h, 14, 22, 38, 214);
    fe_draw_rect(ren, bx, by, bar_w, bar_h, 96, 152, 204, 210);

    int cx = bx + 14;
    int cy = by + (bar_h - ic) / 2;
    for (int i = 0; i < count; i++) {
        if (cx + ic > bx + bar_w - 8) break;
        if (items[i].icon >= 0 && items[i].icon < 8) {
            psz_draw_prompt_icon(ren, prompts, plat, items[i].icon, cx, cy, ic);
        }
        cx += ic + 6;
        int ty = by + (bar_h - 7 * tsc) / 2;
        psz_ui_draw_text(ren, cx, ty, tsc, 232, 242, 255, 255, items[i].label);
        cx += psz_ui_text_width(items[i].label, tsc) + 18;
    }
}

/* Mock 1 authentic chamfered metallic icy-blue centered bottom prompt bar */
static void fe_draw_psz_pill_hint_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                      int plat, const PszHintItem *items, int count) {
    int ic = fe_spx(vp, 18);
    int px_h = fe_spx(vp, 14);
    int bar_h = ic + fe_spx(vp, 14);
    int pad_x = fe_spx(vp, 26);
    int gap = fe_spx(vp, 22);
    int ic_gap = fe_spx(vp, 7);
    int total_w = pad_x * 2;
    for (int i = 0; i < count; i++) {
        if (items[i].icon >= 0 && items[i].icon < 8) total_w += ic + ic_gap;
        total_w += psz_hd_text_width(px_h, items[i].label);
        if (i + 1 < count) total_w += gap;
    }
    int min_w = (vp.w * 32) / 100;
    if (total_w < min_w) total_w = min_w;
    if (total_w > vp.w - 32) total_w = vp.w - 32;
    int bx = vp.x + (vp.w - total_w) / 2;
    int by = vp.y + vp.h - bar_h - fe_spx(vp, 12);
    int cut = bar_h / 2 - 2;
    if (cut > fe_spx(vp, 12)) cut = fe_spx(vp, 12);

    psz_fill_chamfer(ren, bx + 2, by + 3, total_w, bar_h, cut, 12, 28, 48, 86);
    psz_fill_chamfer(ren, bx, by, total_w, bar_h, cut, 186, 212, 236, 242);
    psz_fill_chamfer(ren, bx + 3, by + 2, total_w - 6, bar_h / 2, cut > 3 ? cut - 2 : 2, 216, 234, 248, 175);
    psz_draw_chamfer_border(ren, bx, by, total_w, bar_h, cut, 62, 92, 126, 255);
    psz_draw_chamfer_border(ren, bx + 1, by + 1, total_w - 2, bar_h - 2, cut > 1 ? cut - 1 : 0, 242, 250, 255, 235);

    /* Center the prompt items inside the metallic pill */
    int content_w = 0;
    for (int i = 0; i < count; i++) {
        if (items[i].icon >= 0 && items[i].icon < 8) content_w += ic + ic_gap;
        content_w += psz_hd_text_width(px_h, items[i].label);
        if (i + 1 < count) content_w += gap;
    }
    int cx = bx + (total_w - content_w) / 2;
    int cy = by + (bar_h - ic) / 2;
    int ty = by + (bar_h - px_h) / 2;
    for (int i = 0; i < count; i++) {
        if (items[i].icon >= 0 && items[i].icon < 8) {
            psz_draw_prompt_icon(ren, prompts, plat, items[i].icon, cx, cy, ic);
            cx += ic + ic_gap;
        }
        psz_hd_draw_text(ren, cx, ty, px_h, 20, 30, 48, 255, items[i].label);
        cx += psz_hd_text_width(px_h, items[i].label) + gap;
    }
}

/* Character Creation 3-Step Top Breadcrumb rendered cleanly BELOW the 3.4% silver-blue top chrome bar.
 * Returns the bottom Y coordinate of the stepper cradle so content below aligns cleanly without overlap. */
static int fe_draw_cc_stepper(SDL_Renderer *ren, SDL_Rect vp, int step, const char *race_tag) {
    char s1[36];
    if (step > 0 && race_tag && race_tag[0]) snprintf(s1, sizeof(s1), "1. RACE: %s", race_tag);
    else snprintf(s1, sizeof(s1), "1. RACE");
    const char *labels[3] = { s1, "2. CLASS", "3. CUSTOMIZE" };

    int h = fe_spx(vp, 26);
    int px_h = fe_spx(vp, 14);
    int pad_pill = fe_spx(vp, 32);
    int min_pill = fe_spx(vp, 126);
    int sep_w = fe_spx(vp, 22);
    int outer_pad_x = fe_spx(vp, 10);
    int outer_pad_y = fe_spx(vp, 4);
    int pill_w[3];
    int total_w = outer_pad_x * 2 + sep_w * 2;
    for (int i = 0; i < 3; i++) {
        int tw = psz_hd_text_width(px_h, labels[i]);
        pill_w[i] = tw + pad_pill;
        if (pill_w[i] < min_pill) pill_w[i] = min_pill;
        total_w += pill_w[i];
    }
    if (total_w > vp.w - 36) total_w = vp.w - 36;

    /* Start strictly below the 3.4% stepped silver-blue studio chrome trim bar (zero overlap!) */
    int trim_h = (vp.h * 34) / 1000;
    int bx = vp.x + (vp.w - total_w) / 2;
    int by = vp.y + trim_h + fe_spx(vp, 8);
    int cradle_h = h + outer_pad_y * 2;
    int cut = fe_spx(vp, 7);

    /* Outer stepped steel-blue cradle */
    psz_fill_chamfer(ren, bx + 2, by + 3, total_w, cradle_h, cut, 12, 24, 44, 82);
    psz_fill_chamfer(ren, bx, by, total_w, cradle_h, cut, 174, 206, 234, 238);
    psz_draw_chamfer_border(ren, bx, by, total_w, cradle_h, cut, 56, 86, 122, 255);
    psz_draw_chamfer_border(ren, bx + 1, by + 1, total_w - 2, cradle_h - 2, cut > 1 ? cut - 1 : 1, 238, 248, 255, 230);

    int cx = bx + outer_pad_x;
    int py = by + outer_pad_y;
    int pcut = fe_spx(vp, 5);
    for (int i = 0; i < 3; i++) {
        int pw = pill_w[i];
        int active = (i == step);
        int done = (i < step);
        if (active) {
            psz_fill_chamfer(ren, cx, py, pw, h, pcut, 246, 172, 24, 255);
            psz_fill_chamfer(ren, cx + 2, py + 2, pw - 4, h / 2, pcut > 2 ? pcut - 2 : 1, 255, 208, 68, 180);
            psz_draw_chamfer_border(ren, cx, py, pw, h, pcut, 182, 104, 10, 255);
        } else if (done) {
            psz_fill_chamfer(ren, cx, py, pw, h, pcut, 224, 240, 252, 242);
            psz_draw_chamfer_border(ren, cx, py, pw, h, pcut, 88, 124, 162, 240);
        } else {
            psz_fill_chamfer(ren, cx, py, pw, h, pcut, 198, 222, 242, 215);
            psz_draw_chamfer_border(ren, cx, py, pw, h, pcut, 118, 152, 186, 215);
        }
        int tw = psz_hd_text_width(px_h, labels[i]);
        int tx = cx + (pw - tw) / 2;
        int ty = py + (h - px_h) / 2;
        if (active) {
            psz_hd_draw_text(ren, tx, ty, px_h, 18, 22, 32, 255, labels[i]);
        } else if (done) {
            psz_hd_draw_text(ren, tx, ty, px_h, 24, 48, 78, 255, labels[i]);
        } else {
            psz_hd_draw_text(ren, tx, ty, px_h, 66, 96, 128, 245, labels[i]);
        }
        cx += pw;
        if (i < 2) {
            int ax = cx + (sep_w - psz_hd_text_width(px_h, ">")) / 2;
            psz_hd_draw_text(ren, ax, ty, px_h, 48, 76, 112, 245, ">");
            cx += sep_w;
        }
    }
    return by + cradle_h;
}

/* Exact verbatim retail US ROM descriptions from race.ntft / human.ntft / numan.ntft / cast.ntft */
static const char *const k_psz_race_ds_desc[3] = {
    "The original race, and the most numerous. Well-balanced and suited for beginners.",
    "Artificial life forms. Can use traps. Suited for intermediate players.",
    "A lunar race skilled with techniques, but with low defense and HP. For advanced players."
};

static const char *const k_psz_class_ds_desc[14] = {
    /*  0 HUmar     */ "Well-balanced, and most skilled with striking weapons. Can use techniques as well.",
    /*  1 HUmarl    */ "Less powerful than the HUmar, but more accurate. Well-rounded, and can use techniques as well.",
    /*  2 RAmar     */ "Excels at accurate ranged attacks. Can also use some techniques.",
    /*  3 RAmarl    */ "Skilled with ranged weapons, and has high accuracy. Can also use some techniques.",
    /*  4 FOmar     */ "Can use all techniques, to great effect. More advanced FOmars can also use melee attacks.",
    /*  5 FOmarl    */ "Unsuited for melee combat, but has unrivaled power with techniques.",
    /*  6 HUnewm    */ "Can fight at any range, with powerful techniques and high evasion. But HP and attack power are low.",
    /*  7 HUnewearl */ "Has higher evasion than any other class, and can balance melee combat and techniques.",
    /*  8 FOnewm    */ "Has low defense, but can use all techniques with extreme effectiveness.",
    /*  9 FOnewearl */ "Unsuited to melee combat due to low defense, but is unrivaled in power with techniques.",
    /* 10 HUcast    */ "A melee specialist with the highest HP and attack power. Cannot use techniques.",
    /* 11 HUcaseal  */ "Well-suited for melee combat, with top-level attack power and defense. Cannot use techniques.",
    /* 12 RAcast    */ "Accurate from afar, and balanced for offense and defense. Cannot use techniques.",
    /* 13 RAcaseal  */ "A ranged fighter with higher accuracy than any other class. Cannot use techniques."
};

/* Helper: word-wrap HD text into up to max_lines crisp lines */
static void fe_draw_hd_wrapped(SDL_Renderer *ren, int x, int y, int max_w, int px_h, int line_gap,
                               int max_lines, uint8_t r, uint8_t g, uint8_t b, uint8_t a, const char *txt) {
    if (!txt || !txt[0] || max_w < 40) return;
    const char *p = txt;
    for (int ln = 0; ln < max_lines && *p; ln++) {
        char line[128];
        int len = 0, last_sp = -1;
        while (p[len] && len < 120) {
            line[len] = p[len];
            line[len + 1] = '\0';
            if (p[len] == ' ') last_sp = len;
            if (psz_hd_text_width(px_h, line) > max_w && len > 0) break;
            len++;
        }
        int take = len;
        if (p[len] && last_sp > 0) take = last_sp;
        memcpy(line, p, (size_t)take);
        line[take] = '\0';
        psz_hd_draw_text(ren, x, y + ln * (px_h + line_gap), px_h, r, g, b, a, line);
        p += take;
        while (*p == ' ') p++;
    }
}

/* Crisp geometric role emblem (0=Hunter blade, 1=Ranger reticle, 2=Force orb) */
static void fe_draw_role_icon(SDL_Renderer *ren, int x, int y, int sz, int role, int active) {
    uint8_t br = active ? 168 : 66;
    uint8_t bg = active ? 92  : 96;
    uint8_t bb = active ? 10  : 132;
    psz_fill_chamfer(ren, x, y, sz, sz, 4, br, bg, bb, 245);
    psz_draw_chamfer_border(ren, x, y, sz, sz, 4, 240, 248, 255, 190);
    SDL_SetRenderDrawColor(ren, 252, 254, 255, 255);
    int cx = x + sz / 2, cy = y + sz / 2;
    int r = sz / 4;
    if (role == 0) {
        /* Diagonal saber slash */
        for (int t = -1; t <= 1; t++) {
            SDL_RenderDrawLine(ren, x + 5, y + sz - 5 + t, x + sz - 5, y + 5 + t);
        }
        fe_fill_rect(ren, x + 4, y + sz - 8, 5, 5, 255, 244, 210, 255);
    } else if (role == 1) {
        /* Ranged targeting reticle */
        fe_draw_rect(ren, cx - r, cy - r, r * 2, r * 2, 252, 254, 255, 255);
        SDL_RenderDrawLine(ren, cx, y + 4, cx, y + sz - 5);
        SDL_RenderDrawLine(ren, x + 4, cy, x + sz - 5, cy);
    } else {
        /* Force photon diamond */
        psz_fill_chamfer(ren, cx - r, cy - r, r * 2, r * 2, r, 252, 254, 255, 255);
        fe_fill_rect(ren, cx - 1, cy - 1, 3, 3, br, bg, bb, 255);
    }
}

/* Render custom psz-godot Single-Screen Frontend UI over the live widescreen 3D Eng0 backdrop.
 * Returns:
 *   0 = not a frontend state (caller falls back to normal gameplay/overlay logic)
 *   1 = custom frontend UI drawn; suppress raw DS sub-screen overlay
 *   2 = custom frontend UI drawn AND request raw transparent DS sub-screen (e.g. Name keyboard)
 */
static int psz_draw_single_screen_frontend(SDL_Renderer *ren, SDL_Rect vp,
                                           SDL_Texture *tex_eng1_alpha,
                                           SDL_Texture *tex_race_art[3],
                                           SDL_Texture *tex_class_art,
                                           SDL_Texture *prompts[4][8],
                                           int plat, int confirm_south,
                                           const PszFrontendUiState *st) {
    if (!ren || !st) return 0;
    if (st->gs != 0 && st->gs != 3 && st->gs != 4 && st->gs != 5 && st->gs != 6 && st->gs != 9) return 0;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    int ok_ic = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST : PSZ_PROMPT_SOUTH;
    int tsc = (vp.h >= 620) ? 2 : 1;

    /* ---- 1. TITLE SCREEN (GS 0 / ov000) ---- */
    if (st->gs == 0) {
        (void)tex_eng1_alpha;
        /* The authentic DS Phantasy Star Zero title logo (Main Engine OAM obm_title_l1/l2/l3)
         * is alpha-composited directly over the HD 3D swirling clouds & celestial pillar in
         * render_ds_eng0_hd(). Draw only the blinking "PRESS START" prompt & edition line here. */
        int blink_gold = ((st->frame_tick / 28) & 1) == 0;
        const char *prompt = "PRESS START";
        int psc = (vp.h >= 960) ? 5 : ((vp.h >= 540) ? 3 : 2);
        int ic = fe_spx(vp, 26);
        int pw = psz_ui_text_width(prompt, psc);
        int pill_w = pw + ic + fe_spx(vp, 42);
        int pill_h = ic + fe_spx(vp, 20);
        int px = vp.x + (vp.w - pill_w) / 2;
        int py = vp.y + vp.h - pill_h - fe_spx(vp, 46);

        fe_fill_rect(ren, px, py, pill_w, pill_h, 10, 18, 34, 178);
        fe_draw_rect(ren, px, py, pill_w, pill_h,
                     blink_gold ? 255 : 140, blink_gold ? 204 : 184, blink_gold ? 0 : 228, 220);

        psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_START, px + fe_spx(vp, 14), py + (pill_h - ic) / 2, ic);
        int tx = px + fe_spx(vp, 14) + ic + fe_spx(vp, 12);
        int ty = py + (pill_h - 7 * psc) / 2;
        psz_ui_draw_text(ren, tx + 2, ty + 2, psc, 0, 0, 0, 210, prompt);
        psz_ui_draw_text(ren, tx, ty, psc,
                         blink_gold ? 255 : 230, blink_gold ? 204 : 237, blink_gold ? 0 : 243, 255, prompt);

        const char *ver = "PHANTASY STAR ZERO  |  SINGLE-SCREEN EDITION (F1: SETTINGS)";
        int vpx = fe_spx(vp, 12);
        int vw = psz_hd_text_width(vpx, ver);
        int vx = vp.x + (vp.w - vw) / 2;
        int vy = py + pill_h + fe_spx(vp, 12);
        psz_hd_draw_text(ren, vx + 1, vy + 1, vpx, 0, 0, 0, 200, ver);
        psz_hd_draw_text(ren, vx, vy, vpx, 196, 212, 230, 225, ver);
        return 1;
    }

    /* Left-side card geometry (scales cleanly from 544p to 1080p & 2x Retina, leaving right side unobstructed!) */
    int margin = fe_spx(vp, 26);
    int card_w = (vp.w * 42) / 100;
    if (card_w < fe_spx(vp, 320)) card_w = fe_spx(vp, 320);
    if (card_w > fe_spx(vp, 440)) card_w = fe_spx(vp, 440);
    int card_x = vp.x + margin;
    int card_y = vp.y + fe_spx(vp, 28);
    int card_h = vp.h - (card_y - vp.y) - fe_spx(vp, 62);
    if (card_h < fe_spx(vp, 280)) card_h = fe_spx(vp, 280);
    int rib_h = fe_window_rib_h(card_h, tsc);
    int inner_x = card_x + fe_spx(vp, 14);
    int inner_w = card_w - fe_spx(vp, 28);
    int cur_y = card_y + rib_h + fe_spx(vp, 18);

    /* ---- 2. SELECT FILE / SELECT MODE (GS 3 / ov014) ---- */
    if (st->gs == 3) {
        if (st->page_id == 0) {
            /* Mock 1 strict layout: Scrollable 15-slot list (7 visible rows + vertical PSZ scrollbar)
             * + side-by-side 2-column footer buttons + chamfered metallic prompt bar. */
            int sf_w = (vp.w * 43) / 100;
            if (sf_w < fe_spx(vp, 330)) sf_w = fe_spx(vp, 330);
            int sf_x = vp.x + fe_spx(vp, 26);
            int sf_y = vp.y + fe_spx(vp, 26);
            int sf_h = vp.h - (sf_y - vp.y) - fe_spx(vp, 60);
            if (sf_h < 320) sf_h = 320;
            fe_draw_psz_window(ren, sf_x, sf_y, sf_w, sf_h, tsc, "SELECT FILE");

            int spg = (st->save_page >= 0 && st->save_page < 5) ? st->save_page : 0;
            int sel_slot = (st->cursor >= 0 && st->cursor < 3) ? (spg * 3 + st->cursor) : -1;
            static int s_sf_scroll = 0;
            if (sel_slot >= 0) {
                if (sel_slot < s_sf_scroll) s_sf_scroll = sel_slot;
                if (sel_slot >= s_sf_scroll + 7) s_sf_scroll = sel_slot - 6;
            }
            if (s_sf_scroll < 0) s_sf_scroll = 0;
            if (s_sf_scroll > 8) s_sf_scroll = 8;

            int sf_rib = fe_window_rib_h(sf_h, tsc);
            int body_x = sf_x + fe_spx(vp, 12);
            int body_y = sf_y + fe_spx(vp, 12) + sf_rib;
            int body_w = sf_w - fe_spx(vp, 24);
            int foot_h = fe_spx(vp, 34);
            int foot_y = sf_y + sf_h - foot_h - fe_spx(vp, 12);
            int list_h = foot_y - body_y - fe_spx(vp, 10);

            /* Reserve scrollbar column on the right of the list */
            int sb_w = fe_spx(vp, 18);
            int sb_gap = fe_spx(vp, 8);
            int list_w = body_w - sb_w - sb_gap;
            int row_gap = fe_spx(vp, 5);
            int row_h = (list_h - row_gap * 6) / 7;
            if (row_h < 34) row_h = 34;

            for (int vi = 0; vi < 7; vi++) {
                int idx = s_sf_scroll + vi;
                if (idx < 0 || idx >= 15) continue;
                const PszFrontendSlot *sl = NULL;
                if (st->all_slots_valid) {
                    sl = &st->all_slots[idx];
                } else if (idx / 3 == spg) {
                    sl = &st->slots[idx % 3];
                }
                int ry = body_y + vi * (row_h + row_gap);
                int is_sel = (sel_slot == idx);
                char left[48], right[24], sub[72];
                if (sl && sl->occupied) {
                    snprintf(left, sizeof(left), "%d. %s", idx + 1, sl->name[0] ? sl->name : "HUNTER");
                    snprintf(right, sizeof(right), "LV %d", sl->level > 0 ? sl->level : 1);
                    snprintf(sub, sizeof(sub), "%s   (%s %s)",
                             psz_class_name_safe(sl->class_id),
                             psz_class_race_safe(sl->class_id),
                             psz_class_arch_safe(sl->class_id));
                } else {
                    snprintf(left, sizeof(left), "%d. NEW CHARACTER", idx + 1);
                    right[0] = '\0';
                    snprintf(sub, sizeof(sub), "EMPTY SAVE SLOT %d OF 15 - CREATE A NEW HUNTER", idx + 1);
                }
                fe_draw_pill(ren, body_x, ry, list_w, row_h, is_sel, tsc, left, right, sub);
            }

            /* Vertical Chamfered PSZ Scrollbar (▲ button, track + proportional thumb, ▼ button) */
            {
                int sbx = body_x + list_w + sb_gap;
                int sby = body_y;
                int sbh = row_h * 7 + row_gap * 6;
                int btn_h = sb_w;
                /* Top ▲ button */
                psz_fill_chamfer(ren, sbx, sby, sb_w, btn_h, 3, 74, 102, 134, 248);
                psz_draw_chamfer_border(ren, sbx, sby, sb_w, btn_h, 3, 46, 68, 96, 255);
                for (int r = 0; r < 5; r++) {
                    fe_fill_rect(ren, sbx + sb_w / 2 - r, sby + 6 + r, r * 2 + 1, 1, 242, 248, 255, 255);
                }
                /* Bottom ▼ button */
                int bby = sby + sbh - btn_h;
                psz_fill_chamfer(ren, sbx, bby, sb_w, btn_h, 3, 74, 102, 134, 248);
                psz_draw_chamfer_border(ren, sbx, bby, sb_w, btn_h, 3, 46, 68, 96, 255);
                for (int r = 0; r < 5; r++) {
                    fe_fill_rect(ren, sbx + sb_w / 2 - r, bby + btn_h - 7 - r, r * 2 + 1, 1, 242, 248, 255, 255);
                }
                /* Track + Thumb */
                int trk_y = sby + btn_h + 4;
                int trk_h = (bby - 4) - trk_y;
                if (trk_h > 20) {
                    psz_fill_chamfer(ren, sbx + 2, trk_y, sb_w - 4, trk_h, 4, 214, 232, 248, 225);
                    psz_draw_chamfer_border(ren, sbx + 2, trk_y, sb_w - 4, trk_h, 4, 114, 148, 184, 235);
                    int th_h = (trk_h * 7) / 15;
                    if (th_h < 28) th_h = 28;
                    int max_travel = trk_h - th_h - 4;
                    int th_y = trk_y + 2 + (max_travel * s_sf_scroll) / 8;
                    psz_fill_chamfer(ren, sbx + 4, th_y, sb_w - 8, th_h, 3, 128, 166, 206, 250);
                    psz_draw_chamfer_border(ren, sbx + 4, th_y, sb_w - 8, th_h, 3, 76, 112, 150, 245);
                }
            }

            /* Side-by-Side 2-Column Footer Buttons (Mock 1 exact layout!) */
            {
                int gap_f = 10;
                int fw = (body_w - gap_f) / 2;
                fe_draw_footer_btn(ren, body_x, foot_y, fw, foot_h, st->cursor == 3, tsc, "OPTIONS / VISUAL CHAT");
                fe_draw_footer_btn(ren, body_x + fw + gap_f, foot_y, body_w - fw - gap_f, foot_h, st->cursor == 4, tsc, "RETURN TO TITLE");
            }

            const PszHintItem hints[2] = {
                { ok_ic, "Select" }, { back_ic, "TITLE" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }

        if (st->page_id == 2) {
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "SELECT MODE");
            /* Active Character Summary Box */
            int as = (st->active_slot >= 0 && st->active_slot < 3) ? st->active_slot : 0;
            const PszFrontendSlot *sl = &st->slots[as];
            int sum_h = fe_spx(vp, 56);
            psz_fill_chamfer(ren, inner_x, cur_y, inner_w, sum_h, 5, 232, 242, 252, 232);
            psz_draw_chamfer_border(ren, inner_x, cur_y, inner_w, sum_h, 5, 124, 158, 192, 230);
            char hdr_line[64], det_line[80];
            snprintf(hdr_line, sizeof(hdr_line), "%s   LV %d",
                     sl->name[0] ? sl->name : "HUNTER", sl->level > 0 ? sl->level : 1);
            snprintf(det_line, sizeof(det_line), "%s (%s)  |  %d MESETA",
                     psz_class_name_safe(sl->class_id), psz_class_race_safe(sl->class_id), sl->meseta);
            int hpx = fe_spx(vp, 17);
            int dpx = fe_spx(vp, 13);
            int bpad = fe_spx(vp, 14);
            int by0 = cur_y + (sum_h - (hpx + fe_spx(vp, 5) + dpx)) / 2;
            psz_hd_draw_text(ren, inner_x + bpad, by0, hpx, 18, 28, 46, 255, hdr_line);
            psz_hd_draw_text(ren, inner_x + bpad, by0 + hpx + fe_spx(vp, 5), dpx, 48, 74, 108, 255, det_line);
            cur_y += sum_h + fe_spx(vp, 12);

            static const char *const k_modes[5] = {
                "STORY MODE", "MULTI-PLAY", "PLAY ALONE / WFC", "DRESSING ROOM", "DELETE CHARACTER"
            };
            static const char *const k_mode_subs[5] = {
                "Single Play - Story & Guild Quests",
                "Online / Wireless Co-op Lobby",
                "Solo Free Field / Wi-Fi Mode",
                "Edit Character Appearance & Voice",
                "Erase This Character Save File"
            };
            int row_gap = fe_spx(vp, 8);
            int avail_h = (card_y + card_h - fe_spx(vp, 16)) - cur_y;
            int row_h = (avail_h - row_gap * 4) / 5;
            if (row_h > fe_spx(vp, 62)) row_h = fe_spx(vp, 62);
            if (row_h < fe_spx(vp, 38)) row_h = fe_spx(vp, 38);
            for (int i = 0; i < 5; i++) {
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc,
                             k_modes[i], NULL, k_mode_subs[i]);
                cur_y += row_h + row_gap;
            }

            const PszHintItem hints[4] = {
                { ok_ic, "Confirm" }, { back_ic, "Change File" }, { PSZ_PROMPT_L, "Rotate" }, { PSZ_PROMPT_R, "Rotate" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 1;
        }

        if (st->page_id == 1) {
            /* Centered Delete Confirmation Modal */
            int mw = fe_spx(vp, 390), mh = fe_spx(vp, 200);
            int mx = vp.x + (vp.w - mw) / 2;
            int my = vp.y + (vp.h - mh) / 2;
            fe_draw_psz_window(ren, mx, my, mw, mh, tsc, "DELETE CHARACTER?");
            int mrib = fe_window_rib_h(mh, tsc);
            int mpad = fe_spx(vp, 20);
            int mpx  = fe_spx(vp, 14);
            int mpill = fe_spx(vp, 38);
            psz_hd_draw_text(ren, mx + mpad, my + mrib + fe_spx(vp, 22), mpx, 22, 32, 50, 255, "Erase this character permanently?");
            fe_draw_pill(ren, mx + mpad, my + mrib + fe_spx(vp, 52), mw - mpad * 2, mpill, st->cursor == 0, tsc, "YES - DELETE", NULL, NULL);
            fe_draw_pill(ren, mx + mpad, my + mrib + fe_spx(vp, 52) + mpill + fe_spx(vp, 10), mw - mpad * 2, mpill, st->cursor != 0, tsc, "NO - CANCEL", NULL, NULL);
            const PszHintItem hints[2] = { { ok_ic, "Confirm" }, { back_ic, "Cancel" } };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }
        return 2; /* Other ov014 sub-pages (e.g. rename keyboard): show transparent DS sub-screen */
    }

    /* ---- 3. CREATE CHARACTER / DRESSING ROOM (GS 9 / ov011) ---- */
    if (st->gs == 9) {
        if (st->page_id == 0) {
            int in_cls = st->sub_cursor; /* 0=Race, 1=Human, 2=CAST, 3=Newman */
            if (in_cls == 0) {
                /* Widescreen Panoramic Race Showcase in Mock 1/2 PSZ steel style:
                 * Top stepper -> Horizontal 3-Race Tabs -> HUGE panoramic group artwork stage ->
                 * Minimal authentic DS description strip! */
                int sel_r = (st->cursor >= 0 && st->cursor < 3) ? st->cursor : 0;
                int step_bot = fe_draw_cc_stepper(ren, vp, 0, NULL);

                static const char *const k_race_caps[3] = { "HUMAN", "CAST", "NEWMAN" };
                int area_w = (vp.w * 86) / 100;
                int area_x = vp.x + (vp.w - area_w) / 2;
                int tabs_y = step_bot + fe_spx(vp, 10);
                int tab_h = fe_spx(vp, 34);
                int tab_gap = fe_spx(vp, 12);
                int tab_w = (area_w - tab_gap * 2) / 3;

                /* Horizontal 3-Tab Race Selector Strip (0=Human, 1=CAST, 2=Newman) */
                for (int r = 0; r < 3; r++) {
                    int is_sel = (r == sel_r);
                    int tx = area_x + r * (tab_w + tab_gap);
                    int cut = fe_spx(vp, 6);
                    psz_fill_chamfer(ren, tx + 2, tabs_y + 3, tab_w, tab_h, cut, 10, 22, 40, is_sel ? 105 : 70);
                    if (is_sel) {
                        psz_fill_chamfer(ren, tx, tabs_y, tab_w, tab_h, cut, 246, 174, 24, 255);
                        psz_fill_chamfer(ren, tx + 2, tabs_y + 2, tab_w - 4, tab_h / 2, cut > 2 ? cut - 2 : 1, 255, 208, 68, 180);
                        psz_draw_chamfer_border(ren, tx, tabs_y, tab_w, tab_h, cut, 184, 106, 12, 255);
                        psz_draw_chamfer_border(ren, tx + 1, tabs_y + 1, tab_w - 2, tab_h - 2, cut > 1 ? cut - 1 : 1, 255, 236, 162, 220);
                    } else {
                        psz_fill_chamfer(ren, tx, tabs_y, tab_w, tab_h, cut, 188, 218, 240, 238);
                        psz_fill_chamfer(ren, tx + 2, tabs_y + 2, tab_w - 4, tab_h / 2, cut > 2 ? cut - 2 : 1, 224, 240, 252, 160);
                        psz_draw_chamfer_border(ren, tx, tabs_y, tab_w, tab_h, cut, 64, 96, 132, 248);
                        psz_draw_chamfer_border(ren, tx + 1, tabs_y + 1, tab_w - 2, tab_h - 2, cut > 1 ? cut - 1 : 1, 242, 250, 255, 225);
                    }
                    int tpx = fe_spx(vp, 15);
                    int spx = fe_spx(vp, 12);
                    int sq = fe_spx(vp, 8);
                    char csub[20];
                    snprintf(csub, sizeof(csub), "%d Classes", k_psz_race_class_cnt[r]);
                    if (is_sel) {
                        fe_fill_rect(ren, tx + fe_spx(vp, 14), tabs_y + (tab_h - sq) / 2, sq, sq, 24, 28, 40, 255);
                    }
                    psz_hd_draw_text(ren, tx + (is_sel ? fe_spx(vp, 28) : fe_spx(vp, 16)), tabs_y + (tab_h - tpx) / 2, tpx,
                                     is_sel ? 20 : 26, is_sel ? 24 : 42, is_sel ? 34 : 66, 255, k_race_caps[r]);
                    int sw = psz_hd_text_width(spx, csub);
                    psz_hd_draw_text(ren, tx + tab_w - sw - fe_spx(vp, 16), tabs_y + (tab_h - spx) / 2 + 1, spx,
                                     is_sel ? 58 : 62, is_sel ? 34 : 92, is_sel ? 8 : 126, 255, csub);
                }

                /* MASSIVE Widescreen Hero Showcase Stage */
                int stage_y = tabs_y + tab_h + fe_spx(vp, 10);
                int stage_h = vp.y + vp.h - stage_y - fe_spx(vp, 56);
                if (stage_h < 220) stage_h = 220;
                int scut = fe_spx(vp, 10);

                psz_fill_chamfer(ren, area_x + 4, stage_y + 5, area_w, stage_h, scut, 8, 18, 34, 102);
                psz_fill_chamfer(ren, area_x, stage_y, area_w, stage_h, scut, 184, 214, 238, 242);
                psz_draw_chamfer_border(ren, area_x, stage_y, area_w, stage_h, scut, 56, 86, 122, 255);
                psz_draw_chamfer_border(ren, area_x + 1, stage_y + 1, area_w - 2, stage_h - 2, scut - 1, 238, 248, 255, 242);

                int pad_in = fe_spx(vp, 10);
                int in_x = area_x + pad_in;
                int in_y = stage_y + pad_in;
                int in_w = area_w - pad_in * 2;
                int in_h = stage_h - pad_in * 2;
                psz_draw_psz_inner_box(ren, in_x, in_y, in_w, in_h);

                /* Subtle horizontal PSZ scanlines across the showcase interior */
                SDL_SetRenderDrawColor(ren, 174, 206, 232, 34);
                for (int sy = in_y + 4; sy < in_y + in_h - 4; sy += 4) {
                    SDL_RenderDrawLine(ren, in_x + 2, sy, in_x + in_w - 3, sy);
                }

                /* Bottom minimal caption zone (~23% of stage) leaving ~77% unobstructed for HUGE artwork! */
                int cap_h = (in_h * 23) / 100;
                int cap_min = fe_spx(vp, 72);
                if (cap_h < cap_min) cap_h = cap_min;
                int cap_y = in_y + in_h - cap_h;

                /* Official Panoramic Race Group Artwork (252x118, fills the hero stage HUGE & crisp!) */
                if (tex_race_art && tex_race_art[sel_r]) {
                    int art_w_max = in_w - fe_spx(vp, 84);
                    int art_h_max = (cap_y - in_y) - 6;
                    if (art_w_max > 64 && art_h_max > 48) {
                        int dw = art_w_max;
                        int dh = (dw * 118) / 252;
                        if (dh > art_h_max) {
                            dh = art_h_max;
                            dw = (dh * 252) / 118;
                        }
                        SDL_Rect adst = {
                            in_x + (in_w - dw) / 2,
                            in_y + 4 + (art_h_max - dh) / 2,
                            dw, dh
                        };
                        SDL_RenderCopy(ren, tex_race_art[sel_r], NULL, &adst);
                    }
                }

                /* Subtle Left / Right chevron arrows flanking the panoramic stage */
                {
                    int cy_mid = in_y + (cap_y - in_y) / 2;
                    int bw = fe_spx(vp, 26), bh = fe_spx(vp, 44);
                    int lx_btn = in_x + fe_spx(vp, 12);
                    int rx_btn = in_x + in_w - bw - fe_spx(vp, 12);
                    psz_fill_chamfer(ren, lx_btn, cy_mid - bh / 2, bw, bh, 5, 196, 222, 242, 215);
                    psz_draw_chamfer_border(ren, lx_btn, cy_mid - bh / 2, bw, bh, 5, 96, 132, 168, 220);
                    psz_fill_chamfer(ren, rx_btn, cy_mid - bh / 2, bw, bh, 5, 196, 222, 242, 215);
                    psz_draw_chamfer_border(ren, rx_btn, cy_mid - bh / 2, bw, bh, 5, 96, 132, 168, 220);
                    int chv = fe_spx(vp, 7);
                    for (int k = 0; k < chv; k++) {
                        fe_fill_rect(ren, lx_btn + (bw - chv) / 2 + k, cy_mid - k, 2, k * 2 + 1, 56, 86, 120, 240);
                        fe_fill_rect(ren, rx_btn + bw - (bw - chv) / 2 - 2 - k, cy_mid - k, 2, k * 2 + 1, 56, 86, 120, 240);
                    }
                }

                /* Minimal Authentic Caption Strip (Race Name + exact verbatim DS description) */
                fe_fill_rect(ren, in_x + 1, cap_y, in_w - 2, cap_h - 1, 232, 242, 252, 240);
                fe_fill_rect(ren, in_x + 16, cap_y, in_w - 32, 1, 132, 166, 200, 210);
                {
                    int cx0 = in_x + fe_spx(vp, 24);
                    int rpx = fe_spx(vp, 20);
                    int dpx = fe_spx(vp, 15);
                    int lgap = fe_spx(vp, 6);
                    int ty0 = cap_y + ((cap_h - (rpx + lgap + dpx)) / 2);
                    if (ty0 < cap_y + 8) ty0 = cap_y + 8;
                    psz_hd_draw_text(ren, cx0, ty0, rpx, 16, 24, 40, 255, k_psz_race_names[sel_r]);
                    psz_hd_draw_text(ren, cx0 + 1, ty0, rpx, 16, 24, 40, 175, k_psz_race_names[sel_r]);
                    fe_draw_hd_wrapped(ren, cx0, ty0 + rpx + lgap, in_w - fe_spx(vp, 48), dpx, fe_spx(vp, 4), 2,
                                       22, 36, 56, 255, k_psz_race_ds_desc[sel_r]);
                }

                const PszHintItem hints[2] = { { ok_ic, "Select Race" }, { back_ic, "File Select" } };
                fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 2);
            } else {
                /* Class Select: clean breadcrumb below top trim, STATIC non-jumping left class list
                 * (zero accordion collapse/expand, zero random class icons!), unobstructed official
                 * DS class art, and crisp minimal verbatim DS description! */
                int r_idx = (in_cls >= 1 && in_cls <= 3) ? (in_cls - 1) : 0;
                static const char *const k_race_caps[3] = { "HUMAN", "CAST", "NEWMAN" };
                int step_bot = fe_draw_cc_stepper(ren, vp, 1, k_race_caps[r_idx]);

                int cnt = k_psz_race_class_cnt[r_idx];
                int cur = (st->cursor >= 0 && st->cursor < cnt) ? st->cursor : 0;
                int sel_cid = k_psz_race_classes[r_idx][cur];
                int active_grp = cur / 2;
                int ngroups = cnt / 2; /* Human: 3 (Hunter/Ranger/Force), CAST: 2 (Hunter/Ranger), Newman: 2 (Hunter/Force) */

                int body_w = (vp.w * 92) / 100;
                int body_x = vp.x + (vp.w - body_w) / 2;
                int body_y = step_bot + fe_spx(vp, 10);
                int body_h = vp.y + vp.h - body_y - fe_spx(vp, 56);
                if (body_h < 240) body_h = 240;

                int col_gap = fe_spx(vp, 16);
                int left_w = (body_w * 34) / 100;
                if (left_w < fe_spx(vp, 250)) left_w = fe_spx(vp, 250);
                int right_x = body_x + left_w + col_gap;
                int right_w = body_w - left_w - col_gap;

                /* Left Column: CHOOSE CLASS PSZ Window with STATIC always-expanded role groups */
                fe_draw_psz_window(ren, body_x, body_y, left_w, body_h, tsc, "CHOOSE CLASS");
                int pad_l = fe_spx(vp, 12);
                int win_rib = fe_window_rib_h(body_h, tsc);
                int lx = body_x + pad_l;
                int lw = left_w - pad_l * 2;
                int list_top = body_y + win_rib + fe_spx(vp, 14);
                int list_avail = (body_y + body_h - fe_spx(vp, 14)) - list_top;

                static const char *const k_grp_names[3][3] = {
                    { "HUNTER", "RANGER", "FORCE" }, /* Human */
                    { "HUNTER", "RANGER", ""      }, /* CAST  */
                    { "HUNTER", "FORCE",  ""      }  /* Newman */
                };

                /* Compute fixed uniform row heights so EVERY group stays permanently expanded (zero jumping!) */
                int grp_hdr_h = fe_spx(vp, 24);
                int row_gap   = fe_spx(vp, 5);
                int grp_gap   = fe_spx(vp, 12);
                int fixed_oh  = ngroups * (grp_hdr_h + row_gap * 2) + (ngroups - 1) * grp_gap;
                int sub_row_h = (list_avail - fixed_oh) / (ngroups * 2);
                int max_row_h = fe_spx(vp, 40);
                int min_row_h = fe_spx(vp, 28);
                if (sub_row_h > max_row_h) sub_row_h = max_row_h;
                if (sub_row_h < min_row_h) sub_row_h = min_row_h;

                int ly = list_top;
                for (int g = 0; g < ngroups; g++) {
                    int is_act = (g == active_grp);
                    int c_m = k_psz_race_classes[r_idx][g * 2 + 0];
                    int c_f = k_psz_race_classes[r_idx][g * 2 + 1];

                    /* Clean text-only Role Section Header (no random icon, uniform static height!) */
                    if (is_act) {
                        psz_fill_chamfer(ren, lx, ly, lw, grp_hdr_h, 4, 88, 126, 168, 245);
                        psz_draw_chamfer_border(ren, lx, ly, lw, grp_hdr_h, 4, 54, 84, 120, 250);
                    } else {
                        psz_fill_chamfer(ren, lx, ly, lw, grp_hdr_h, 4, 134, 166, 200, 230);
                        psz_draw_chamfer_border(ren, lx, ly, lw, grp_hdr_h, 4, 78, 112, 148, 235);
                    }
                    int rpx = (grp_hdr_h * 58) / 100;
                    if (rpx < 12) rpx = 12;
                    psz_hd_draw_text(ren, lx + fe_spx(vp, 12), ly + (grp_hdr_h - rpx) / 2, rpx,
                                     248, 252, 255, 255, k_grp_names[r_idx][g]);
                    ly += grp_hdr_h + row_gap;

                    /* Always show BOTH Male & Female selectable pills at fixed vertical positions */
                    char m_lbl[40], f_lbl[40];
                    snprintf(m_lbl, sizeof(m_lbl), "%s (Male)", psz_class_name_safe(c_m));
                    snprintf(f_lbl, sizeof(f_lbl), "%s (Female)", psz_class_name_safe(c_f));
                    fe_draw_pill(ren, lx, ly, lw, sub_row_h, cur == g * 2 + 0, tsc, m_lbl, NULL, NULL);
                    ly += sub_row_h + row_gap;
                    fe_draw_pill(ren, lx, ly, lw, sub_row_h, cur == g * 2 + 1, tsc, f_lbl, NULL, NULL);
                    ly += sub_row_h + grp_gap;
                }

                /* Right Column: Large PSZ Showcase Window + Unobstructed Class Art + Crisp Authentic DS Caption */
                {
                    int cut = fe_spx(vp, 10);
                    psz_fill_chamfer(ren, right_x + 4, body_y + 5, right_w, body_h, cut, 8, 18, 34, 96);
                    psz_fill_chamfer(ren, right_x, body_y, right_w, body_h, cut, 184, 214, 238, 240);
                    psz_draw_chamfer_border(ren, right_x, body_y, right_w, body_h, cut, 56, 86, 122, 255);
                    psz_draw_chamfer_border(ren, right_x + 1, body_y + 1, right_w - 2, body_h - 2, cut - 1, 238, 248, 255, 240);

                    int pad_in = fe_spx(vp, 10);
                    int in_x = right_x + pad_in;
                    int in_y = body_y + pad_in;
                    int in_w = right_w - pad_in * 2;
                    int in_h = body_h - pad_in * 2;
                    psz_draw_psz_inner_box(ren, in_x, in_y, in_w, in_h);

                    /* Subtle scanlines across the showcase interior */
                    SDL_SetRenderDrawColor(ren, 174, 206, 232, 34);
                    for (int sy = in_y + 4; sy < in_y + in_h - 4; sy += 4) {
                        SDL_RenderDrawLine(ren, in_x + 2, sy, in_x + in_w - 3, sy);
                    }

                    /* Reserve compact bottom caption strip (~26% of showcase) so official art is 100% unobstructed! */
                    int cap_h = (in_h * 26) / 100;
                    int cap_min = fe_spx(vp, 86);
                    if (cap_h < cap_min) cap_h = cap_min;
                    int cap_y = in_y + in_h - cap_h;

                    /* Clean Cropped Official DS Class Art (256x112, seamlessly feathered bottom edge!) */
                    if (tex_class_art) {
                        int aw_max = in_w - fe_spx(vp, 16);
                        int ah_max = (cap_y - in_y) - fe_spx(vp, 8);
                        int dw = aw_max;
                        int dh = (dw * 112) / 256;
                        if (dh > ah_max) {
                            dh = ah_max;
                            dw = (dh * 256) / 112;
                        }
                        int ax = in_x + (in_w - dw) / 2;
                        int ay = in_y + fe_spx(vp, 4) + (ah_max - dh) / 2;
                        SDL_Rect adst = { ax, ay, dw, dh };
                        SDL_RenderCopy(ren, tex_class_art, NULL, &adst);
                    }

                    /* Clean Minimal Caption Strip: Bold Class Name (no random icon!) + Crisp Verbatim DS Description */
                    fe_fill_rect(ren, in_x + 1, cap_y, in_w - 2, cap_h - 1, 232, 242, 252, 242);
                    fe_fill_rect(ren, in_x + 16, cap_y, in_w - 32, 1, 132, 166, 200, 210);

                    int cx0 = in_x + fe_spx(vp, 22);
                    int npx = fe_spx(vp, 22);
                    int dpx = fe_spx(vp, 15);
                    int lgap = fe_spx(vp, 6);
                    int ty0 = cap_y + fe_spx(vp, 12);
                    psz_hd_draw_text(ren, cx0, ty0, npx, 16, 24, 40, 255, psz_class_name_safe(sel_cid));
                    psz_hd_draw_text(ren, cx0 + 1, ty0, npx, 16, 24, 40, 175, psz_class_name_safe(sel_cid));

                    const char *ds_desc = (sel_cid >= 0 && sel_cid < 14) ? k_psz_class_ds_desc[sel_cid] : "";
                    fe_draw_hd_wrapped(ren, cx0, ty0 + npx + lgap, in_w - fe_spx(vp, 44), dpx, fe_spx(vp, 4), 2,
                                       22, 36, 56, 255, ds_desc);
                }

                const PszHintItem hints[2] = { { ok_ic, "Next: Customize" }, { back_ic, "Back to Race" } };
                fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 2);
            }
            return 1;
        }

        if (st->page_id == 1) {
            char hdr[64];
            snprintf(hdr, sizeof(hdr), "%s - %s",
                     st->dressing_room ? "DRESSING ROOM" : "CUSTOMIZE",
                     psz_class_name_safe(st->cc_class_id));
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, hdr);

            int nrows = st->dressing_room ? 6 : 7;
            int row_gap = fe_spx(vp, 8);
            int avail_h = (card_y + card_h - fe_spx(vp, 16)) - cur_y;
            int row_h = (avail_h - row_gap * (nrows - 1)) / nrows;
            if (row_h > fe_spx(vp, 52)) row_h = fe_spx(vp, 52);
            if (row_h < fe_spx(vp, 32)) row_h = fe_spx(vp, 32);

            int is_cast = (st->cc_class_id >= 10 && st->cc_class_id <= 13);
            static const char *const k_rows_org[7] = {
                "HAIR STYLE", "HAIR COLOR", "COSTUME COLOR",
                "SKIN TONE", "VOICE TYPE", "MAG COLOR", "NEXT: ENTER NAME >"
            };
            static const char *const k_rows_cast[7] = {
                "HEAD PARTS", "BODY COLOR A", "BODY COLOR B",
                "BODY COLOR C", "VOICE TYPE", "MAG COLOR", "NEXT: ENTER NAME >"
            };
            const char *const *k_rows = is_cast ? k_rows_cast : k_rows_org;
            const int vals[6] = { st->cc_head, st->cc_hair_col, st->cc_costume, st->cc_skin, st->cc_voice, st->cc_mag_col };
            const int maxv[6] = { 4, 3, 5, 3, 8, 5 };
            for (int i = 0; i < nrows; i++) {
                char val_buf[24];
                if (i == 4) {
                    if (vals[i] >= 8) snprintf(val_buf, sizeof(val_buf), "< NONE >");
                    else {
                        int v = vals[i] < 0 ? 0 : vals[i];
                        snprintf(val_buf, sizeof(val_buf), "< %d / 8 >", v + 1);
                    }
                } else if (i < 6) {
                    int v = vals[i];
                    if (v < 0) v = 0;
                    if (v >= maxv[i]) v = maxv[i] - 1;
                    snprintf(val_buf, sizeof(val_buf), "< %d / %d >", v + 1, maxv[i]);
                } else {
                    val_buf[0] = '\0';
                }
                const char *lbl = (i == 5 && st->dressing_room) ? "SAVE CHANGES >" : k_rows[i];
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc,
                             lbl, (i < 6 && !(i == 5 && st->dressing_room)) ? val_buf : NULL, NULL);
                cur_y += row_h + row_gap;
            }
            const PszHintItem hints[5] = {
                { ok_ic, "Next" }, { PSZ_PROMPT_WEST, "Test Voice" },
                { PSZ_PROMPT_L, "Rotate" }, { PSZ_PROMPT_R, "Rotate" }, { back_ic, "Back" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 5);
            return 1;
        }

        if (st->page_id == 2) {
            /* Name Entry: full-width Mock 1 studio backdrop (zero white sidebars!),
             * top 3-step breadcrumb cleanly below top trim, and framed interactive DS keyboard. */
            const char *rc = (st->cc_class_id >= 10 && st->cc_class_id <= 13) ? "CAST" :
                             ((st->cc_class_id >= 6 && st->cc_class_id <= 9) ? "NEWMAN" : "HUMAN");
            fe_draw_cc_stepper(ren, vp, 2, rc);
            const PszHintItem hints[4] = {
                { ok_ic, "Type" }, { back_ic, "Backspace" }, { PSZ_PROMPT_L, "Charset" }, { PSZ_PROMPT_START, "Finish" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 2; /* Keep real ov011 DS on-screen keyboard transparently interactive! */
        }

        if (st->page_id == 3) {
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "CONFIRM CHARACTER");
            int sum_h = fe_spx(vp, 152);
            psz_fill_chamfer(ren, inner_x, cur_y, inner_w, sum_h, 6, 232, 242, 252, 236);
            psz_draw_chamfer_border(ren, inner_x, cur_y, inner_w, sum_h, 6, 124, 158, 192, 230);
            char l1[48], l2[64], l3[64];
            snprintf(l1, sizeof(l1), "NAME:  %s", st->cc_name[0] ? st->cc_name : "HUNTER");
            snprintf(l2, sizeof(l2), "CLASS: %s (%s %s)",
                     psz_class_name_safe(st->cc_class_id),
                     psz_class_race_safe(st->cc_class_id),
                     psz_class_arch_safe(st->cc_class_id));
            {
                char vbuf[16];
                int mv = st->cc_mag_col < 0 ? 0 : (st->cc_mag_col > 4 ? 4 : st->cc_mag_col);
                if (st->cc_voice >= 8) snprintf(vbuf, sizeof(vbuf), "NONE");
                else snprintf(vbuf, sizeof(vbuf), "%d/8", (st->cc_voice < 0 ? 0 : st->cc_voice) + 1);
                if (st->dressing_room) {
                    snprintf(l3, sizeof(l3), "VOICE: %s", vbuf);
                } else {
                    snprintf(l3, sizeof(l3), "VOICE: %s   |   MAG COLOR: %d/5", vbuf, mv + 1);
                }
            }
            int spad = fe_spx(vp, 16);
            int p1 = fe_spx(vp, 19), p2 = fe_spx(vp, 14), p3 = fe_spx(vp, 14);
            psz_hd_draw_text(ren, inner_x + spad, cur_y + fe_spx(vp, 16), p1, 18, 28, 46, 255, l1);
            psz_hd_draw_text(ren, inner_x + spad, cur_y + fe_spx(vp, 50), p2, 38, 66, 108, 255, l2);
            psz_hd_draw_text(ren, inner_x + spad, cur_y + fe_spx(vp, 78), p3, 52, 80, 114, 255, l3);
            psz_hd_draw_text(ren, inner_x + spad, cur_y + fe_spx(vp, 114), p2, 178, 98, 12, 255, "Create this character and save?");
            cur_y += sum_h + fe_spx(vp, 16);

            int c_rh = fe_spx(vp, 48);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, c_rh, st->cursor == 0, tsc, "YES - CREATE CHARACTER", NULL, NULL);
            cur_y += c_rh + fe_spx(vp, 10);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, c_rh, st->cursor != 0, tsc, "NO - EDIT NAME", NULL, NULL);

            const PszHintItem hints[2] = { { ok_ic, "Confirm" }, { back_ic, "Back" } };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }
    }

    /* ==================== GS 4 / 5 / 6: SINGLE-SCREEN MULTI-PLAY LOBBY ==================== */
    if (st->gs == 4 || st->gs == 5 || st->gs == 6) {
        int lstate = st->page_id;
        int peers  = st->sub_cursor > 0 ? st->sub_cursor : 1;
        int lmode  = st->play_lv;
        int rstat  = st->play_pb;
        const char *title = (st->gs == 4) ? "MULTI-PLAY LOBBY" : "ONLINE / WIRELESS";
        int card_h = (vp.h * 74) / 100;
        if (card_h < 340) card_h = 340;
        if (card_h > vp.h - 76) card_h = vp.h - 76;
        int card_y = vp.y + (vp.h - 44 - card_h) / 2;
        if (card_y < vp.y + 12) card_y = vp.y + 12;

        fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, title);
        int cur_y = card_y + rib_h + 14;
        int inner_x = card_x + 14;
        int inner_w = card_w - 28;

        if (st->gs != 4) {
            fe_fill_rect(ren, inner_x, cur_y, inner_w, 92, 255, 255, 255, 224);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, 92, 150, 180, 210, 220);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 18, tsc, 26, 36, 56, 255, "MULTI-PLAY RELAY");
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 52, 1, 56, 86, 122, 255, "USE MULTI-PLAY MODE TO FORM OR JOIN PARTIES.");
            const PszHintItem hints[2] = { { back_ic, "BACK" }, { PSZ_PROMPT_SELECT, "DS VIEW" } };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }

        if (lstate == 0) {
            /* Step 0: Form Party / Join Party */
            fe_draw_pill(ren, inner_x, cur_y, inner_w, 58, st->cursor == 0, tsc,
                         "FORM PARTY", "HOST", "OPEN A NEW MULTI-PLAY ROOM (UP TO 4 PLAYERS)");
            cur_y += 68;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, 58, st->cursor != 0, tsc,
                         "JOIN PARTY", "SEARCH", "BROWSE AND JOIN OPEN ROOMS ON THE RELAY");
            cur_y += 74;
        } else if (lstate == 1) {
            /* Step 1: Hosting Party */
            char sbuf[64];
            snprintf(sbuf, sizeof(sbuf), "ROOM OPEN  |  PLAYERS: %d / 4", peers);
            fe_fill_rect(ren, inner_x, cur_y, inner_w, 86, 255, 255, 255, 228);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, 86, 150, 180, 210, 220);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 16, tsc, 20, 48, 92, 255, sbuf);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 50, 1, 56, 86, 122, 255,
                             peers >= 2 ? "PARTY READY! CONFIRM TO LOCK ENTRY."
                                        : "WAITING FOR OTHER HUNTERS TO JOIN...");
            cur_y += 98;
            if (peers >= 2) {
                fe_draw_pill(ren, inner_x, cur_y, inner_w, 50, 1, tsc,
                             "LOCK PARTY & PREPARE", "READY", "PRESS CONFIRM TO PROCEED");
                cur_y += 62;
            }
        } else if (lstate == 2) {
            /* Step 2: Scanning / Room List */
            int rcnt = st->item_count;
            if (rcnt <= 0) {
                const char *dots = ((st->frame_tick / 18) % 4 == 0) ? "" :
                                   ((st->frame_tick / 18) % 4 == 1) ? "." :
                                   ((st->frame_tick / 18) % 4 == 2) ? ".." : "...";
                char sbuf[64];
                snprintf(sbuf, sizeof(sbuf), "SCANNING FOR OPEN PARTIES%s", dots);
                fe_fill_rect(ren, inner_x, cur_y, inner_w, 86, 255, 255, 255, 228);
                fe_draw_rect(ren, inner_x, cur_y, inner_w, 86, 150, 180, 210, 220);
                psz_ui_draw_text(ren, inner_x + 14, cur_y + 18, tsc, 20, 48, 92, 255, sbuf);
                psz_ui_draw_text(ren, inner_x + 14, cur_y + 52, 1, 56, 86, 122, 255,
                                 "OPEN ROOMS ON THE RELAY APPEAR HERE AUTOMATICALLY.");
                cur_y += 98;
            } else {
                for (int i = 0; i < rcnt && i < 4; i++) {
                    const char *rname = (i < 3) ? st->party[i].name : st->target_name;
                    char row_lbl[48];
                    snprintf(row_lbl, sizeof(row_lbl), "%d. %s", i + 1, (rname && rname[0]) ? rname : "OPEN PARTY");
                    fe_draw_pill(ren, inner_x, cur_y, inner_w, 46, st->cursor == i, tsc,
                                 row_lbl, "JOIN", NULL);
                    cur_y += 52;
                }
            }
        } else if (lstate == 3) {
            /* Step 3: Joined Room (Guest) */
            char sbuf[64];
            snprintf(sbuf, sizeof(sbuf), "JOINED PARTY  |  PLAYERS: %d / 4", peers);
            fe_fill_rect(ren, inner_x, cur_y, inner_w, 86, 255, 255, 255, 228);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, 86, 150, 180, 210, 220);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 16, tsc, 20, 48, 92, 255, sbuf);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 50, 1, 56, 86, 122, 255,
                             "WAITING FOR THE PARTY LEADER TO LOCK ENTRY...");
            cur_y += 98;
        } else if (lstate == 4) {
            /* Step 4: Party Locked / Ready to Depart */
            char sbuf[64];
            snprintf(sbuf, sizeof(sbuf), "PARTY LOCKED  |  %d / 4 HUNTERS", peers);
            fe_fill_rect(ren, inner_x, cur_y, inner_w, 78, 255, 255, 255, 228);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, 78, 150, 180, 210, 220);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 14, tsc, 20, 48, 92, 255, sbuf);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 46, 1, 56, 86, 122, 255,
                             (rstat == 2) ? "DEPARTING TO DAIRON CITY..."
                                          : (lmode == 0 ? "PRESS CONFIRM TO DEPART TO DAIRON CITY!"
                                                        : "WAITING FOR LEADER TO DEPART..."));
            cur_y += 90;
            if (lmode == 0 && rstat != 2 && peers >= 2) {
                fe_draw_pill(ren, inner_x, cur_y, inner_w, 50, 1, tsc,
                             "DEPART TO DAIRON CITY", "GO!", NULL);
                cur_y += 62;
            }
        } else {
            /* Step 5: Disconnected */
            fe_fill_rect(ren, inner_x, cur_y, inner_w, 72, 255, 244, 240, 234);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, 72, 208, 96, 72, 230);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 16, tsc, 178, 42, 32, 255, "CONNECTION LOST");
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 44, 1, 96, 48, 40, 255, "THE MULTI-PLAY SESSION ENDED.");
            cur_y += 84;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, 46, 1, tsc, "RETURN TO LOBBY MENU", NULL, NULL);
            cur_y += 56;
        }

        /* Active Hunter summary footer inside the glass card */
        if (st->active_slot >= 0 && st->active_slot < 3 && st->slots[st->active_slot].occupied) {
            const PszFrontendSlot *sl = &st->slots[st->active_slot];
            int fy = card_y + card_h - 60;
            if (fy > cur_y) {
                char cbuf[64], sbuf[64];
                snprintf(cbuf, sizeof(cbuf), "%s   (%s)", sl->name[0] ? sl->name : "HUNTER", psz_class_name_safe(sl->class_id));
                snprintf(sbuf, sizeof(sbuf), "LV.%d   |   %d MESETA", sl->level > 0 ? sl->level : 1, sl->meseta);
                fe_fill_rect(ren, inner_x, fy, inner_w, 46, 255, 255, 255, 204);
                fe_draw_rect(ren, inner_x, fy, inner_w, 46, 150, 180, 210, 210);
                psz_ui_draw_text(ren, inner_x + 12, fy + 8, 1, 26, 36, 56, 255, cbuf);
                psz_ui_draw_text(ren, inner_x + 12, fy + 26, 1, 56, 86, 122, 255, sbuf);
            }
        }

        const PszHintItem hints[3] = {
            { ok_ic, "SELECT" },
            { back_ic, "BACK" },
            { PSZ_PROMPT_SELECT, "PICTOCHAT / DS VIEW" }
        };
        fe_draw_hint_bar(ren, vp, prompts, plat, hints, 3);
        return 1;
    }

    return 0;
}

/* ============================================================================
 * Desktop PSO L-Shaped Start Menu (HUD[1]), Submenu Chrome (HUD[2..18]),
 * Action Palette Positional Badges (HUD[0]), and Custom Options Screen (GS 10).
 * Proportional 960x544 virtual layout for full parity with Vita, Android, and Web.
 * ============================================================================ */

static const char *psz_sm_item_name(int id) {
    switch (id) {
        case 0:  return "Equip";
        case 1:  return "Items";
        case 2:  return "Action Palette";
        case 3:  return "Mags";
        case 4:  return "Techniques";
        case 5:  return "Quest";
        case 6:  return "Quest Info";
        case 7:  return "Abandon Quest";
        case 8:  return "Event";
        case 9:  return "Party";
        case 10: return "System";
        case 11: return "Save";
        case 12: return "Title";
        case 13: return "Port Options";
        default: return "Menu";
    }
}

static const char *psz_sm_item_desc(int id) {
    switch (id) {
        case 0:  return "Equip weapons, armor, and units.";
        case 1:  return "Use, drop, or inspect items in your pack.";
        case 2:  return "Customize your 6-slot Action Palette.";
        case 3:  return "Feed and inspect your equipped Mag.";
        case 4:  return "Cast or check learned Photon Techniques.";
        case 5:  return "View active quest info or abandon quest.";
        case 6:  return "Check current mission objectives and rank.";
        case 7:  return "Cancel your current quest and return.";
        case 8:  return "Check story events and mission log.";
        case 9:  return "View party members and partner AI orders.";
        case 10: return "Save data, Port Options, or return to Title.";
        case 11: return "Save your game data.";
        case 12: return "Return to the Title Screen.";
        case 13: return "Configure resolution, FPS, layout & controls.";
        default: return "Select an option.";
    }
}

static const char *psz_hud_sub_label(int hud) {
    switch (hud) {
        case 3:  return "Action Palette";
        case 4:  return "Items";
        case 5:  return "Equip";
        case 6:  return "Mags";
        case 7:  return "Revive";
        case 8:  return "Quest Info";
        case 9:  return "Quest";
        case 11: return "Techniques";
        case 12: return "Save";
        case 13: return "System";
        case 17: return "Party";
        case 18: return "Event";
        default: return "Menu";
    }
}

static inline int fe_vx(SDL_Rect vp, int vx) { return vp.x + (vp.w * vx) / 960; }
static inline int fe_vy(SDL_Rect vp, int vy) { return vp.y + (vp.h * vy) / 544; }
static inline int fe_vw(SDL_Rect vp, int vw) { return (vp.w * vw) / 960; }
static inline int fe_vh(SDL_Rect vp, int vh) { return (vp.h * vh) / 544; }

/* ============================================================================
 * Authentic PSZ Light Icy-Blue Chamfered Window Design System (#102)
 * Crisp 45-deg chamfered icy-blue steel frames, clean ice-white inner cards,
 * warm PSZ orange selection bars, royal-blue angled section ribbons, circular
 * Photon Blast orb + outlined HP/PP gauges, and batched SDL_RenderFillRects!
 * ============================================================================ */

static void psz_fill_chamfer(SDL_Renderer *ren, int x, int y, int w, int h, int cut,
                             uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (w <= 0 || h <= 0) return;
    if (cut < 0) cut = 0;
    if (cut * 2 > w) cut = w / 2;
    if (cut * 2 > h) cut = h / 2;
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    SDL_Rect rects[128];
    int n = 0;
    for (int i = 0; i < cut; i++) {
        int inset = cut - i;
        int rw = w - inset * 2;
        if (rw <= 0) continue;
        rects[n++] = (SDL_Rect){ x + inset, y + i, rw, 1 };
        rects[n++] = (SDL_Rect){ x + inset, y + h - 1 - i, rw, 1 };
        if (n >= 124) {
            SDL_RenderFillRects(ren, rects, n);
            n = 0;
        }
    }
    if (h > cut * 2) {
        rects[n++] = (SDL_Rect){ x, y + cut, w, h - cut * 2 };
    }
    if (n > 0) SDL_RenderFillRects(ren, rects, n);
}

static void psz_draw_chamfer_border(SDL_Renderer *ren, int x, int y, int w, int h, int cut,
                                    uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (w <= 1 || h <= 1) return;
    if (cut < 0) cut = 0;
    if (cut * 2 > w) cut = w / 2;
    if (cut * 2 > h) cut = h / 2;
    int x0 = x, y0 = y, x1 = x + w - 1, y1 = y + h - 1;
    SDL_Point pts[9] = {
        { x0 + cut, y0 },
        { x1 - cut, y0 },
        { x1,       y0 + cut },
        { x1,       y1 - cut },
        { x1 - cut, y1 },
        { x0 + cut, y1 },
        { x0,       y1 - cut },
        { x0,       y0 + cut },
        { x0 + cut, y0 }
    };
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    SDL_RenderDrawLines(ren, pts, 9);
}

/* Authentic PSZ light icy-blue chamfered window frame (SVG 9-slice skin with scanlines!) */
static void psz_draw_glass_panel(SDL_Renderer *ren, int x, int y, int w, int h, int cut) {
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->desc_box && w >= 48 && h >= 40) {
        int m = (cut >= 9) ? 20 : 14;
        psz_skin_draw_9slice(ren, sk->desc_box,
                             PSZ_SKIN_DESC_BOX_9SLICE_W, PSZ_SKIN_DESC_BOX_9SLICE_H,
                             28, 28, 28, 26,
                             x, y, w, h, m, m, m, m);
        return;
    }
    psz_fill_chamfer(ren, x + 3, y + 4, w, h, cut, 10, 18, 34, 92);
    psz_fill_chamfer(ren, x, y, w, h, cut, 162, 198, 230, 238);
    psz_draw_chamfer_border(ren, x, y, w, h, cut, 48, 66, 94, 255);
    if (w > 4 && h > 4) {
        psz_draw_chamfer_border(ren, x + 1, y + 1, w - 2, h - 2, cut > 1 ? cut - 1 : 0, 236, 246, 255, 240);
    }
}

/* Clean ice-white PSZ content box inset inside an icy-blue chamfered window */
static void psz_draw_psz_inner_box(SDL_Renderer *ren, int x, int y, int w, int h) {
    if (w <= 4 || h <= 4) return;
    fe_fill_rect(ren, x, y, w, h, 244, 249, 254, 246);
    fe_draw_rect(ren, x, y, w, h, 112, 148, 184, 235);
    fe_fill_rect(ren, x + 1, y + 1, w - 2, 2, 214, 230, 244, 150);
}

/* Top-right PSZ metallic royal/periwinkle-blue section ribbon (SVG texture + outlined bold title!) */
static void psz_draw_psz_section_banner(SDL_Renderer *ren, int x, int y, int w, int h, int cut,
                                        int ts, const char *title) {
    (void)cut;
    (void)ts;
    if (w <= 12 || h <= 8) return;
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->section_banner) {
        SDL_Rect dst = { x, y, w, h };
        SDL_RenderCopy(ren, sk->section_banner, NULL, &dst);
    } else {
        psz_fill_chamfer(ren, x, y, w, h, 8, 84, 114, 170, 246);
    }
    if (title && title[0]) {
        int th = (h * 72) / 100;
        if (th < 18) th = 18;
        int tw = psz_hd_title_width(th, title);
        int max_tw = (w * 78) / 100;
        if (tw > max_tw && tw > 0) {
            th = (th * max_tw) / tw;
            tw = psz_hd_title_width(th, title);
        }
        int tx = x + (w * 54) / 100 - tw / 2;
        int ty = y + (h - th) / 2 - 1;
        psz_hd_draw_title(ren, tx, ty, th, 255, 255, 255, 255, title);
    }
}

/* Signature PSZ diagonal royal-blue header tab flush with top-left chamfer (Shops/Options/Dialogs) */
static void psz_draw_diag_tab_hdr(SDL_Renderer *ren, int x, int y, int tab_w, int h, int cut,
                                  int ts, const char *title) {
    (void)ts;
    if (tab_w <= cut + 8 || h <= 6) return;
    int slant = h - 4;
    if (slant > tab_w / 3) slant = tab_w / 3;
    SDL_SetRenderDrawColor(ren, 74, 104, 160, 248);
    SDL_Rect rows[96];
    int nr = 0;
    for (int dy = 0; dy < h; dy++) {
        int lx = (dy < cut) ? (x + cut - dy) : x;
        int rx = x + tab_w - (dy * slant) / h;
        if (rx > lx) {
            rows[nr++] = (SDL_Rect){ lx, y + dy, rx - lx + 1, 1 };
            if (nr == 96) { SDL_RenderFillRects(ren, rows, nr); nr = 0; }
        }
    }
    if (nr > 0) SDL_RenderFillRects(ren, rows, nr);
    SDL_SetRenderDrawColor(ren, 228, 244, 255, 245);
    SDL_RenderDrawLine(ren, x + tab_w, y, x + tab_w - slant, y + h - 1);
    SDL_SetRenderDrawColor(ren, 48, 66, 94, 235);
    SDL_RenderDrawLine(ren, x + tab_w + 1, y, x + tab_w - slant + 1, y + h - 1);
    if (title && title[0]) {
        int th = (h * 68) / 100;
        if (th < 13) th = 13;
        int tx = x + cut + 8;
        int ty = y + (h - th) / 2;
        psz_hd_draw_text(ren, tx + 1, ty + 1, th, 16, 26, 44, 210, title);
        psz_hd_draw_text(ren, tx, ty, th, 252, 254, 255, 255, title);
    }
}

/* 6-Segment Mechanical PSZ Photon Blast Orb (SVG housing + dynamic glowing core!) */
static void psz_draw_psz_pb_orb(SDL_Renderer *ren, int cx, int cy, int r, int pb) {
    if (r < 10) r = 10;
    if (pb < 0) pb = 0; else if (pb > 100) pb = 100;
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->pb_orb) {
        SDL_Rect dst = { cx - r, cy - r, r * 2, r * 2 };
        SDL_RenderCopy(ren, sk->pb_orb, NULL, &dst);
    }
    /* Glowing crimson-ruby (or radiant gold at 100%) center core inside the socket */
    int max_core = (r * 44) / 100;
    if (max_core < 4) max_core = 4;
    int core_r = (pb >= 100) ? max_core : ((max_core * 48) / 100 + ((max_core * 52) * pb) / 10000);
    if (core_r < 3) core_r = 3;
    int c3 = (core_r * 58) / 100;
    uint8_t cr = (pb >= 100) ? 255 : 228;
    uint8_t cg = (pb >= 100) ? 204 : 40;
    uint8_t cb = (pb >= 100) ? 40  : 52;
    psz_fill_chamfer(ren, cx - core_r, cy - core_r, core_r * 2, core_r * 2, c3, cr, cg, cb, 255);
    if (core_r >= 5) {
        int hr = (core_r * 55) / 100;
        psz_fill_chamfer(ren, cx - hr, cy - hr, hr * 2, hr * 2, hr / 2,
                         255, (pb >= 100) ? 242 : 122, (pb >= 100) ? 150 : 128, 225);
    }
}

/* Crisp PSZ 2px-pure-black-outlined horizontal HP / PP / Enemy gauge (Mock 2 exact look) */
static void psz_draw_slanted_bar(SDL_Renderer *ren, int x, int y, int w, int h, int pct,
                                 uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (w <= 6 || h <= 4) return;
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    int bw = (h >= 12) ? 2 : 1;
    /* Solid pure-black outer border + Mock 2 cool medium-slate unfilled track */
    fe_fill_rect(ren, x, y, w, h, 14, 18, 26, 255);
    fe_fill_rect(ren, x + bw, y + bw, w - bw * 2, h - bw * 2, 84, 98, 116, 255);
    int inner_w = w - bw * 2;
    int inner_h = h - bw * 2;
    int fw = (inner_w * pct) / 100;
    if (fw > 0 && inner_h > 0) {
        fe_fill_rect(ren, x + bw, y + bw, fw, inner_h, r, g, b, a);
        int gloss_h = (inner_h >= 6) ? (inner_h / 3) : 1;
        if (gloss_h >= 1) {
            uint8_t rr = (r + 58 > 255) ? 255 : (uint8_t)(r + 58);
            uint8_t gg = (g + 58 > 255) ? 255 : (uint8_t)(g + 58);
            uint8_t bb = (b + 58 > 255) ? 255 : (uint8_t)(b + 58);
            fe_fill_rect(ren, x + bw, y + bw, fw, gloss_h, rr, gg, bb, a);
        }
        /* Subtle 1px divider separating filled bar from unfilled slate track */
        if (fw < inner_w) {
            fe_fill_rect(ren, x + bw + fw, y + bw, 1, inner_h, 24, 32, 44, 235);
        }
    }
}

/* Crisp black-outlined bold HUD label (Mock 2 exact green-HP / cyan-PP badge style!) */
static void psz_hd_draw_outlined_bold(SDL_Renderer *ren, int x, int y, int px_h,
                                      uint8_t r, uint8_t g, uint8_t b, const char *txt) {
    int th = (px_h >= 22) ? 2 : 1;
    for (int dy = -th; dy <= th; dy++) {
        for (int dx = -th; dx <= th + 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            psz_hd_draw_text(ren, x + dx, y + dy, px_h, 14, 18, 26, 255, txt);
        }
    }
    psz_hd_draw_text(ren, x, y, px_h, r, g, b, 255, txt);
    psz_hd_draw_text(ren, x + 1, y, px_h, r, g, b, 230, txt);
}

/* Authentic PSZ smooth orange-gradient active row / scanline-clean unselected row with HD font! */
static void psz_draw_glass_row(SDL_Renderer *ren, int x, int y, int w, int h, int cut, int sc,
                               int sel, int dim, const char *left, const char *right, int right_mode) {
    (void)cut;
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sel) {
        if (sk && sk->sel_bar) {
            SDL_Rect dst = { x, y + 1, w, h - 2 };
            SDL_RenderCopy(ren, sk->sel_bar, NULL, &dst);
        } else {
            fe_fill_rect(ren, x, y + 1, w, h - 2, 244, 152, 24, 255);
        }
    } else {
        fe_fill_rect(ren, x + 2, y + h - 1, w - 4, 1, 186, 208, 232, 185);
    }
    int px_h = (h * 60) / 100;
    if (px_h < 13) px_h = 13;
    int ty = y + (h - px_h) / 2;
    int pad_x = (h >= 50) ? 16 : 10;
    uint8_t ta = dim ? 130 : 255;
    if (left && left[0]) {
        if (sel) psz_hd_draw_text(ren, x + pad_x, ty, px_h, 18, 20, 28, 255, left);
        else     psz_hd_draw_text(ren, x + pad_x, ty, px_h, dim ? 116 : 20, dim ? 134 : 28, dim ? 156 : 42, ta, left);
    }
    if (right && right[0]) {
        int rw = psz_hd_text_width(px_h, right);
        int rx = x + w - rw - pad_x;
        if (sel)                  psz_hd_draw_text(ren, rx, ty, px_h, 18, 20, 28, 255, right);
        else if (right_mode == 2) psz_hd_draw_text(ren, rx, ty, px_h, 126, 62, 186, ta, right);
        else if (right_mode == 1) psz_hd_draw_text(ren, rx, ty, px_h, 168, 96, 12, ta, right);
        else                      psz_hd_draw_text(ren, rx, ty, px_h, 34, 52, 78, ta, right);
    }
}

/* Bottom-left PSZ angled "[START] Close" chamfered corner tab (SVG texture + crisp HD text!) */
static void psz_draw_start_close_tab(SDL_Renderer *ren, SDL_Rect vp) {
    int w = fe_vw(vp, 186);
    if (w < 146) w = 146;
    int th = fe_vh(vp, 36);
    if (th < 26) th = 26;
    int x = vp.x;
    int y = vp.y + vp.h - th;
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->start_tab) {
        SDL_Rect dst = { x, y, w, th };
        SDL_RenderCopy(ren, sk->start_tab, NULL, &dst);
    } else {
        fe_fill_rect(ren, x, y, w, th, 162, 198, 230, 240);
    }
    int px_h = (th * 56) / 100;
    if (px_h < 13) px_h = 13;
    int bw = psz_hd_text_width(px_h, "START") + 14;
    int bh = px_h + 4;
    int bx = x + fe_vw(vp, 32);
    int by = y + (th - bh) / 2;
    fe_fill_rect(ren, bx, by, bw, bh, 18, 22, 32, 255);
    fe_draw_rect(ren, bx, by, bw, bh, 220, 232, 248, 200);
    psz_hd_draw_text(ren, bx + 7, by + 2, px_h, 250, 252, 255, 255, "START");
    psz_hd_draw_text(ren, bx + bw + 8, y + (th - px_h) / 2, px_h, 18, 26, 40, 255, "Close");
}

/* Slim dark translucent bottom controller prompt bar with crisp mixed-case HD labels */
static void psz_draw_floating_prompt_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                         int plat, const PszHintItem *items, int count) {
    int ic = fe_spx(vp, 16);
    int px_h = fe_spx(vp, 14);
    int bar_h = ic + fe_spx(vp, 8);
    int pad_x = fe_spx(vp, 14);
    int gap = fe_spx(vp, 14);
    int ic_gap = fe_spx(vp, 5);
    int total_w = pad_x * 2;
    for (int i = 0; i < count; i++) {
        total_w += ic + ic_gap + psz_hd_text_width(px_h, items[i].label);
        if (i + 1 < count) total_w += gap;
    }
    int bar_w = total_w;
    if (bar_w > vp.w - 24) bar_w = vp.w - 24;
    int bx = vp.x + (vp.w - bar_w) / 2;
    int by = vp.y + vp.h - bar_h - fe_vh(vp, 3);
    int cut = 4;

    psz_fill_chamfer(ren, bx, by, bar_w, bar_h, cut, 10, 14, 22, 210);
    psz_draw_chamfer_border(ren, bx, by, bar_w, bar_h, cut, 76, 98, 128, 170);

    int cx = bx + pad_x;
    int cy = by + (bar_h - ic) / 2;
    int ty = by + (bar_h - px_h) / 2;
    for (int i = 0; i < count; i++) {
        if (cx + ic > bx + bar_w - pad_x) break;
        if (items[i].icon >= 0 && items[i].icon < 8) {
            psz_draw_prompt_icon(ren, prompts, plat, items[i].icon, cx, cy, ic);
        }
        cx += ic + ic_gap;
        psz_hd_draw_text(ren, cx, ty, px_h, 242, 246, 255, 255, items[i].label);
        cx += psz_hd_text_width(px_h, items[i].label) + gap;
    }
}

/* Live-cached authentic 128x58 DS pixel-art Player Status Card texture (set from host_mac.c) */
static SDL_Texture *g_psz_hud_hp_tex = NULL;
static void psz_set_desktop_status_card_tex(SDL_Texture *tex) { g_psz_hud_hp_tex = tex; }

/* Authentic PSZ Stepped Player Status Card:
 * Renders the crisp nearest-neighbor 128x58 authentic DS pixel-art HUD card (from Engine 1)
 * identically across live gameplay, Start Menu, submenus, and Revive; falls back to vector skin
 * only if the DS card hasn't been captured yet. */
static void psz_draw_desktop_status_card(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (g_psz_hud_hp_tex) {
        int x = fe_vx(vp, 6), y = fe_vy(vp, 6), w = fe_vw(vp, 218);
        if (w < 200) w = 200;
        int h = (w * 58) / 128;
        SDL_Rect dst = { x, y, w, h };
        SDL_RenderCopy(ren, g_psz_hud_hp_tex, NULL, &dst);
        return;
    }
    const char *pname = "HUNTER";
    if (fe->active_slot >= 0 && fe->active_slot < 3 && fe->slots[fe->active_slot].name[0]) {
        pname = fe->slots[fe->active_slot].name;
    }
    int x = fe_vx(vp, 6), y = fe_vy(vp, 6), w = fe_vw(vp, 226), h = fe_vh(vp, 94);
    if (w < 210) w = 210;
    if (h < 82) h = 82;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->status_card) {
        SDL_Rect dst = { x, y, w, h };
        SDL_RenderCopy(ren, sk->status_card, NULL, &dst);
    } else {
        psz_draw_glass_panel(ren, x, y, w, h, 8);
    }

    /* Top-left tall tab: red P1 square + crisp bold player name (Mock 2 exact!) */
    int hdr_px = (h * 21) / 100;
    if (hdr_px < 14) hdr_px = 14;
    int sq = (hdr_px * 52) / 100;
    if (sq < 6) sq = 6;
    int sq_x = x + (w * 18) / 460;
    int sq_y = y + (h * 27) / 184 - sq / 2;
    fe_fill_rect(ren, sq_x, sq_y, sq, sq, 224, 38, 48, 255);
    fe_draw_rect(ren, sq_x, sq_y, sq, sq, 38, 12, 16, 255);
    int name_x = sq_x + sq + 6;
    int name_y = y + (h * 26) / 184 - hdr_px / 2;
    psz_hd_draw_text(ren, name_x, name_y, hdr_px, 14, 18, 28, 255, pname);
    psz_hd_draw_text(ren, name_x + 1, name_y, hdr_px, 14, 18, 28, 175, pname);

    /* Top-right lower shoulder: crisp outlined golden star + bold "Lv N" */
    char lvbuf[20];
    snprintf(lvbuf, sizeof(lvbuf), "Lv %d", fe->play_lv > 0 ? fe->play_lv : 1);
    int lv_px = (h * 19) / 100;
    if (lv_px < 13) lv_px = 13;
    int lvw = psz_hd_text_width(lv_px, lvbuf);
    int lvx = x + w - lvw - (w * 20) / 460;
    int lvy = y + (h * 35) / 184 - lv_px / 2;
    int st_sz = (lv_px * 94) / 100;
    if (sk && sk->star_lv) {
        SDL_Rect sdst = { lvx - st_sz - 3, lvy + (lv_px - st_sz) / 2, st_sz, st_sz };
        SDL_RenderCopy(ren, sk->star_lv, NULL, &sdst);
    }
    psz_hd_draw_text(ren, lvx, lvy, lv_px, 14, 18, 28, 255, lvbuf);
    psz_hd_draw_text(ren, lvx + 1, lvy, lv_px, 14, 18, 28, 175, lvbuf);

    /* Body bounds inside the SVG white scanline area */
    int bx = x + (w * 16) / 460;
    int by = y + (h * 52) / 184;
    int bw = (w * 428) / 460;
    int bh = (h * 114) / 184;

    int hp = fe->play_hp < 0 ? 0 : (fe->play_hp > fe->play_max_hp ? fe->play_max_hp : fe->play_hp);
    int pp = fe->play_pp < 0 ? 0 : (fe->play_pp > fe->play_max_pp ? fe->play_max_pp : fe->play_pp);
    int pb = fe->play_pb < 0 ? 0 : (fe->play_pb > 100 ? 100 : fe->play_pb);
    int hp_pct = fe->play_max_hp > 0 ? (hp * 100) / fe->play_max_hp : 100;
    int pp_pct = fe->play_max_pp > 0 ? (pp * 100) / fe->play_max_pp : 100;

    /* 6-segment Mechanical Photon Blast Orb on the left */
    int orb_r = (bh * 49) / 100;
    if (orb_r < 15) orb_r = 15;
    int orb_cx = bx + orb_r + 4;
    int orb_cy = by + bh / 2;
    psz_draw_psz_pb_orb(ren, orb_cx, orb_cy, orb_r, pb);

    /* HP & PP stacked tightly on the right of the PB orb (Mock 2 exact geometry, bold outlined labels, thick bars!) */
    int gx = orb_cx + orb_r + 8;
    int gw = (bx + bw - 6) - gx;
    if (gw < 68) gw = 68;
    int half_h = (bh - 2) / 2;
    int lbl_px = (half_h * 58) / 100;
    if (lbl_px < 13) lbl_px = 13;
    int val_px = (half_h * 62) / 100;
    if (val_px < 14) val_px = 14;
    int bar_h = (half_h * 38) / 100;
    if (bar_h < 8) bar_h = 8;
    if (bar_h > 16) bar_h = 16;
    char vb[28];

    /* HP row */
    int r0y = by + 1;
    int bar0_y = r0y + half_h - bar_h - 1;
    psz_hd_draw_outlined_bold(ren, gx + 1, bar0_y - lbl_px - 1, lbl_px, 84, 246, 158, "HP");
    snprintf(vb, sizeof(vb), "%d/  %d", hp, fe->play_max_hp);
    int v0x = gx + gw - psz_hd_text_width(val_px, vb) - 1;
    int v0y = bar0_y - val_px - 1;
    psz_hd_draw_text(ren, v0x, v0y, val_px, 12, 16, 24, 255, vb);
    psz_hd_draw_text(ren, v0x + 1, v0y, val_px, 12, 16, 24, 170, vb);
    uint8_t hr = (hp_pct <= 25) ? 236 : (hp_pct <= 50 ? 244 : 62);
    uint8_t hg = (hp_pct <= 25) ? 62  : (hp_pct <= 50 ? 186 : 226);
    uint8_t hb = (hp_pct <= 25) ? 70  : (hp_pct <= 50 ? 48  : 146);
    psz_draw_slanted_bar(ren, gx, bar0_y, gw, bar_h, hp_pct, hr, hg, hb, 255);

    /* PP row */
    int r1y = by + half_h + 2;
    int bar1_y = r1y + half_h - bar_h - 1;
    psz_hd_draw_outlined_bold(ren, gx + 1, bar1_y - lbl_px - 1, lbl_px, 108, 214, 255, "PP");
    snprintf(vb, sizeof(vb), "%d/  %d", pp, fe->play_max_pp);
    int v1x = gx + gw - psz_hd_text_width(val_px, vb) - 1;
    int v1y = bar1_y - val_px - 1;
    psz_hd_draw_text(ren, v1x, v1y, val_px, 12, 16, 24, 255, vb);
    psz_hd_draw_text(ren, v1x + 1, v1y, val_px, 12, 16, 24, 170, vb);
    psz_draw_slanted_bar(ren, gx, bar1_y, gw, bar_h, pp_pct, 108, 206, 250, 255);
}

/* Authentic PSZ Asymmetric Bottom-Right Status Panel (SVG stepped bottom notch + ◄ [L] 1/4 [R] ►!) */
static void psz_draw_desktop_info_panel(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe,
                                        int info_page, int compact, int res_scale, int fps_mode,
                                        int confirm_south, const char *gpu_tag) {
    int w = fe_vw(vp, compact == 2 ? 316 : (compact ? 268 : 374));
    int h = fe_vh(vp, compact == 2 ? 226 : (compact ? 228 : 246));
    int x = vp.x + vp.w - w - fe_vw(vp, 10);
    int y = vp.y + vp.h - h - fe_vh(vp, 26);

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->status_panel) {
        SDL_Rect dst = { x, y, w, h };
        SDL_RenderCopy(ren, sk->status_panel, NULL, &dst);
    } else {
        psz_draw_glass_panel(ren, x, y, w, h, 10);
    }

    /* Authentic Concept header controls: ◄ [L] 1/4 [R] ► */
    int pg = info_page & 3;
    char pgtxt[16];
    snprintf(pgtxt, sizeof(pgtxt), "%d/4", pg + 1);
    int hdr_h = (h * 60) / 460;
    int px_h = (hdr_h * 64) / 100;
    if (px_h < 13) px_h = 13;
    int arr_sz = (px_h * 90) / 100;
    int cap_sz = px_h + 2;
    int pg_w = psz_hd_text_width(px_h, pgtxt);
    int total_ctrl_w = arr_sz + 4 + cap_sz + 8 + pg_w + 8 + cap_sz + 4 + arr_sz;
    int cx = x + (w - total_ctrl_w) / 2;
    int cy_mid = y + (h * 34) / 460;

    if (sk && sk->arrow_l) {
        SDL_Rect al = { cx, cy_mid - arr_sz / 2, arr_sz, arr_sz };
        SDL_RenderCopy(ren, sk->arrow_l, NULL, &al);
    }
    cx += arr_sz + 4;
    /* Solid black [L] keycap */
    fe_fill_rect(ren, cx, cy_mid - cap_sz / 2, cap_sz, cap_sz, 16, 20, 28, 255);
    fe_draw_rect(ren, cx, cy_mid - cap_sz / 2, cap_sz, cap_sz, 224, 236, 250, 210);
    psz_hd_draw_text(ren, cx + (cap_sz - psz_hd_text_width(px_h, "L")) / 2, cy_mid - px_h / 2, px_h, 252, 254, 255, 255, "L");
    cx += cap_sz + 8;
    /* Crisp white-with-shadow "1/4" */
    psz_hd_draw_text(ren, cx + 1, cy_mid - px_h / 2 + 1, px_h, 18, 28, 44, 220, pgtxt);
    psz_hd_draw_text(ren, cx, cy_mid - px_h / 2, px_h, 252, 254, 255, 255, pgtxt);
    cx += pg_w + 8;
    /* Solid black [R] keycap */
    fe_fill_rect(ren, cx, cy_mid - cap_sz / 2, cap_sz, cap_sz, 16, 20, 28, 255);
    fe_draw_rect(ren, cx, cy_mid - cap_sz / 2, cap_sz, cap_sz, 224, 236, 250, 210);
    psz_hd_draw_text(ren, cx + (cap_sz - psz_hd_text_width(px_h, "R")) / 2, cy_mid - px_h / 2, px_h, 252, 254, 255, 255, "R");
    cx += cap_sz + 4;
    if (sk && sk->arrow_r) {
        SDL_Rect ar = { cx, cy_mid - arr_sz / 2, arr_sz, arr_sz };
        SDL_RenderCopy(ren, sk->arrow_r, NULL, &ar);
    }

    const char *pcls = "HUNTER";
    if (fe->active_slot >= 0 && fe->active_slot < 3) {
        pcls = psz_class_name_safe(fe->slots[fe->active_slot].class_id);
    }
    const char *keys[5];
    char vals[5][32];
    if (pg == 0) {
        keys[0] = "Lv";         snprintf(vals[0], 32, "%d", fe->play_lv);
        keys[1] = "Type";       snprintf(vals[1], 32, "%s", pcls);
        keys[2] = "Exp Pts";    snprintf(vals[2], 32, "%d", fe->play_exp);
        keys[3] = "To Next Lv"; snprintf(vals[3], 32, "%d", fe->play_next_exp);
        keys[4] = "Meseta";     snprintf(vals[4], 32, "%d", fe->play_meseta);
    } else if (pg == 1) {
        keys[0] = "ATP";        snprintf(vals[0], 32, "%d", fe->play_atp);
        keys[1] = "ATA";        snprintf(vals[1], 32, "%d", fe->play_ata);
        keys[2] = "HP";         snprintf(vals[2], 32, "%d/%d", fe->play_hp, fe->play_max_hp);
        keys[3] = "PP";         snprintf(vals[3], 32, "%d/%d", fe->play_pp, fe->play_max_pp);
        keys[4] = "PB";         snprintf(vals[4], 32, "%d%%", fe->play_pb);
    } else if (pg == 2) {
        keys[0] = "DFP";        snprintf(vals[0], 32, "%d", fe->play_dfp);
        keys[1] = "EVP";        snprintf(vals[1], 32, "%d", fe->play_evp);
        keys[2] = "MST";        snprintf(vals[2], 32, "%d", fe->play_mst);
        keys[3] = "Type";       snprintf(vals[3], 32, "%s", pcls);
        keys[4] = "Status";     snprintf(vals[4], 32, "%s", fe->play_hp > 0 ? "Normal" : "KO");
    } else {
        keys[0] = "Res";        snprintf(vals[0], 32, "%dX HD", res_scale);
        keys[1] = "FPS";        snprintf(vals[1], 32, "%d FPS", fps_mode == 60 ? 60 : 30);
        keys[2] = "GPU";        snprintf(vals[2], 32, "%s", gpu_tag ? gpu_tag : "AUTO");
        keys[3] = "Confirm";    snprintf(vals[3], 32, "%s", confirm_south ? "South" : "East");
        keys[4] = "Options";    snprintf(vals[4], 32, "System / F1");
    }

    int bx = x + (w * 28) / 740;
    int bw = (w * 684) / 740;
    int by = y + (h * 64) / 460;
    int bh = (h * 350) / 460;
    int rh = bh / 5;
    int row_px = (rh * 56) / 100;
    if (row_px < 13) row_px = 13;
    for (int i = 0; i < 5; i++) {
        int ry = by + i * rh;
        int ty = ry + (rh - row_px) / 2;
        psz_hd_draw_text(ren, bx + 4, ty, row_px, 20, 28, 42, 255, keys[i]);
        psz_hd_draw_text(ren, bx + bw - psz_hd_text_width(row_px, vals[i]) - 4, ty, row_px, 16, 22, 34, 255, vals[i]);
        if (i < 4) {
            fe_fill_rect(ren, bx + 2, ry + rh - 1, bw - 4, 1, 156, 186, 216, 165);
        }
    }
}

/* Authentic PSZ Floating Start Menu matching Concept Reference:
 * Stepped top-left Status Card, 9-slice SVG chamfered scanline Menu Box with smooth orange selection,
 * top-right angled royal-blue Section Banner with bold outlined title, compact SVG Description Box,
 * asymmetric bottom-stepped Status Panel, angled [START] Close tab, and slim mixed-case prompt bar. */
static void psz_draw_desktop_start_menu(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                        int plat, int confirm_south, const PszFrontendUiState *fe,
                                        int info_page, int res_scale, int fps_mode, const char *gpu_tag) {
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    psz_draw_desktop_status_card(ren, vp, fe);

    int is_main = (fe->sm_state == 2);
    int cur = is_main ? fe->sm_cursor : fe->sm_sub_cursor;
    int cnt = fe->sm_count;
    if (cnt < 0) cnt = 0; else if (cnt > 9) cnt = 9;
    if (cur < 0) cur = 0; else if (cnt > 0 && cur >= cnt) cur = cnt - 1;

    const char *hdr_txt = "Main Menu";
    if (fe->sm_state == 5) hdr_txt = "Quest";
    else if (fe->sm_state == 9 || fe->sm_state == 10) hdr_txt = "System";

    /* Top-Right Angled Royal-Blue Section Banner (flush right!) */
    {
        int bw = fe_vw(vp, 272);
        if (bw < 216) bw = 216;
        int bh = fe_vh(vp, 48);
        if (bh < 36) bh = 36;
        int bx = vp.x + vp.w - bw;
        int by = fe_vy(vp, 6);
        psz_draw_psz_section_banner(ren, bx, by, bw, bh, 10, 2, hdr_txt);
    }

    /* Left PSZ Icy-Blue Menu Box below Status Card (SVG 9-slice with scanlines!) */
    int lx = fe_vx(vp, 6);
    int ly = fe_vy(vp, 108);
    int lw = fe_vw(vp, 218);
    if (lw < 200) lw = 200;
    int hdr_h = fe_vh(vp, 32);
    if (hdr_h < 26) hdr_h = 26;

    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (cnt > 0) {
        int row_h = fe_vh(vp, 32);
        if (row_h < 24) row_h = 24;
        int pad_b = fe_vh(vp, 14);
        int panel_h = hdr_h + cnt * row_h + pad_b + 8;
        int max_h = vp.y + vp.h - ly - fe_vh(vp, 44);
        if (panel_h > max_h && cnt > 0) {
            row_h = (max_h - hdr_h - pad_b - 8) / cnt;
            if (row_h < 20) row_h = 20;
            panel_h = hdr_h + cnt * row_h + pad_b + 8;
        }
        if (sk && sk->window_hdr) {
            int sm = (lw * 24) / 226;
            if (sm < 18) sm = 18;
            psz_skin_draw_9slice(ren, sk->window_hdr,
                                 PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H,
                                 30, 30, 50, 28,
                                 lx, ly, lw, panel_h,
                                 sm, sm, hdr_h, pad_b);
        } else {
            psz_draw_glass_panel(ren, lx, ly, lw, panel_h, 10);
        }
        int hdr_px = (hdr_h * 60) / 100;
        if (hdr_px < 13) hdr_px = 13;
        psz_hd_draw_text(ren, lx + fe_vw(vp, 16), ly + (hdr_h - hdr_px) / 2, hdr_px, 18, 26, 40, 255, hdr_txt);

        int ix = lx + (lw * 18) / 226;
        int iw = lw - ((lw * 36) / 226);
        int cy = ly + hdr_h + 3;
        for (int i = 0; i < cnt; i++) {
            int sel = (i == cur);
            int en = (fe->sm_enabled[i] != 0);
            psz_draw_glass_row(ren, ix, cy, iw, row_h, 3, 2,
                               sel, !en, psz_sm_item_name(fe->sm_ids[i]), "", 0);
            cy += row_h;
        }
    }

    /* Right-Middle Compact Description Box (matches "Save your game data." card!) */
    if (cnt > 0) {
        int dw = fe_vw(vp, 374);
        int dh = fe_vh(vp, 86);
        if (dh < 68) dh = 68;
        int dx = vp.x + vp.w - dw - fe_vw(vp, 10);
        int dy = fe_vy(vp, 104);
        psz_draw_glass_panel(ren, dx, dy, dw, dh, 10);

        const char *desc = psz_sm_item_desc(fe->sm_ids[cur]);
        int dpx = fe_vh(vp, 20);
        if (dpx < 14) dpx = 14;
        int pad_x = fe_vw(vp, 22);
        int max_w = dw - pad_x * 2;
        if (psz_hd_text_width(dpx, desc) <= max_w) {
            psz_hd_draw_text(ren, dx + pad_x, dy + (dh - dpx) / 2, dpx, 18, 24, 38, 255, desc);
        } else {
            /* Word wrap into 2 crisp lines */
            int len = (int)strlen(desc);
            int brk = len;
            for (int i = 1; i <= len; i++) {
                if (desc[i] == ' ' || desc[i] == '\0') {
                    char tmp[96];
                    int cp = i < 95 ? i : 95;
                    memcpy(tmp, desc, (size_t)cp); tmp[cp] = '\0';
                    if (psz_hd_text_width(dpx, tmp) > max_w) break;
                    brk = i;
                }
            }
            char l1[96], l2[96];
            int c1 = brk < 95 ? brk : 95;
            memcpy(l1, desc, (size_t)c1); l1[c1] = '\0';
            const char *rest = desc + brk;
            while (*rest == ' ') rest++;
            snprintf(l2, sizeof(l2), "%s", rest);
            int lgap = fe_vh(vp, 5);
            int ty0 = dy + (dh - (dpx * 2 + lgap)) / 2;
            psz_hd_draw_text(ren, dx + pad_x, ty0, dpx, 18, 24, 38, 255, l1);
            if (l2[0]) psz_hd_draw_text(ren, dx + pad_x, ty0 + dpx + lgap, dpx, 18, 24, 38, 255, l2);
        }
    }

    psz_draw_desktop_info_panel(ren, vp, fe, info_page, 0, res_scale, fps_mode, confirm_south, gpu_tag);
    psz_draw_start_close_tab(ren, vp);

    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    const PszHintItem items[4] = {
        { ok_ic, "Select" }, { back_ic, "Close" },
        { PSZ_PROMPT_L, "Info" }, { PSZ_PROMPT_NORTH, "Port Settings (F1)" }
    };
    psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 4);
}

/* Classic PSZ octagonal icon well + crisp nearest-neighbor original DS 24x24 pixel-art icon.
 * ring_mode: 0 = metallic icy-blue bevel, 1 = active golden-orange cursor, 2 = locked editing amber ring. */
static void psz_draw_act_icon_slot(SDL_Renderer *ren, SDL_Texture *act_icons[2],
                                   int x, int y, int sz, const PszSubIconCell *cell,
                                   int ring_mode, int dim) {
    if (!ren || sz < 12) return;
    int cut = (sz * 26) / 100;
    if (cut < 3) cut = 3;
    int pad = (sz >= 32) ? 3 : 2;
    int has_icon = (cell && cell->known && cell->icon_bank <= 1u && act_icons && act_icons[cell->icon_bank]);
    int is_del   = (cell && cell->known && cell->is_del);

    /* Outer bevel / selection ring */
    if (ring_mode == 1) {
        psz_fill_chamfer(ren, x - 2, y - 2, sz + 4, sz + 4, cut + 1, 255, 174, 24, 255);
        psz_draw_chamfer_border(ren, x - 2, y - 2, sz + 4, sz + 4, cut + 1, 180, 96, 8, 255);
    } else if (ring_mode == 2) {
        psz_fill_chamfer(ren, x - 2, y - 2, sz + 4, sz + 4, cut + 1, 244, 198, 114, 255);
        psz_draw_chamfer_border(ren, x - 2, y - 2, sz + 4, sz + 4, cut + 1, 168, 112, 32, 255);
    } else {
        psz_fill_chamfer(ren, x, y, sz, sz, cut, 134, 166, 200, dim ? 170 : 240);
        psz_draw_chamfer_border(ren, x, y, sz, sz, cut, 72, 102, 138, dim ? 160 : 240);
    }

    /* Inner octagonal well (classic PSZ black, or white for Del./Del. All) */
    int ix = x + pad, iy = y + pad, isz = sz - pad * 2;
    int icut = cut > 2 ? cut - 1 : 2;
    if (is_del) {
        psz_fill_chamfer(ren, ix, iy, isz, isz, icut, 244, 248, 252, dim ? 205 : 255);
    } else {
        psz_fill_chamfer(ren, ix, iy, isz, isz, icut, dim ? 28 : 10, dim ? 36 : 14, dim ? 48 : 20, dim ? 225 : 248);
    }

    /* Original retail DS 24x24 pixel-art icon centered inside the octagonal well */
    if (has_icon) {
        int ip = (isz >= 28) ? 2 : 1;
        SDL_Rect src = { (int)cell->icon_spr * 24, 0, 24, 24 };
        SDL_Rect dst = { ix + ip, iy + ip, isz - ip * 2, isz - ip * 2 };
        SDL_Texture *tex = act_icons[cell->icon_bank];
        if (dim) SDL_SetTextureAlphaMod(tex, 195);
        SDL_RenderCopy(ren, tex, &src, &dst);
        if (dim) SDL_SetTextureAlphaMod(tex, 255);
    }
}

/* Iconic PSZ coral-red downward Charge Evolution Arrow connecting Uncharged -> Charged techniques */
static void psz_draw_charge_arrow(SDL_Renderer *ren, int cx, int y0, int h) {
    if (!ren || h < 12) return;
    int shaft_w = (h >= 24) ? 8 : 6;
    int head_h  = (h * 45) / 100;
    if (head_h < 6) head_h = 6;
    int shaft_h = h - head_h;
    int head_hw = shaft_w + 4;

    /* Dark outline + bright coral-red interior */
    fe_fill_rect(ren, cx - shaft_w / 2 - 1, y0, shaft_w + 2, shaft_h + 1, 88, 26, 26, 240);
    fe_fill_rect(ren, cx - shaft_w / 2, y0 + 1, shaft_w, shaft_h, 248, 114, 102, 255);
    fe_fill_rect(ren, cx - shaft_w / 2 + 1, y0 + 1, shaft_w > 4 ? 2 : 1, shaft_h, 255, 168, 156, 240);

    for (int row = 0; row < head_h; row++) {
        int w = ((head_h - 1 - row) * head_hw) / (head_h > 1 ? head_h - 1 : 1);
        fe_fill_rect(ren, cx - w - 1, y0 + shaft_h + row, w * 2 + 3, 1, 88, 26, 26, 245);
        if (w > 0) {
            fe_fill_rect(ren, cx - w, y0 + shaft_h + row, w * 2 + 1, 1, 248, 108, 96, 255);
        }
    }
}

static void psz_draw_menu_icon(SDL_Renderer *ren, SDL_Texture *menu_icons, int slot,
                               int x, int y, int dw, int dh, uint8_t alpha) {
    if (!ren || !menu_icons || slot < 0 || slot >= 27 || dw <= 0 || dh <= 0) return;
    int sw = 10, sh = 10;
    if (slot >= 15 && slot <= 17) { sw = 7; sh = 10; }
    else if (slot >= 18)          { sw = 12; sh = 12; }
    SDL_Rect src = { slot * 16, 0, sw, sh };
    SDL_Rect dst = { x, y, dw, dh };
    SDL_SetTextureAlphaMod(menu_icons, alpha);
    SDL_RenderCopy(ren, menu_icons, &src, &dst);
    if (alpha != 255) SDL_SetTextureAlphaMod(menu_icons, 255);
}

static void psz_draw_glass_row_icons(SDL_Renderer *ren, int x, int y, int w, int h,
                                     int sel, int dim, const char *left, const char *right, int right_mode,
                                     SDL_Texture *menu_icons, int item_slot, int badge_slot, int reserve_badge) {
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sel) {
        if (sk && sk->sel_bar) {
            SDL_Rect dst = { x, y + 1, w, h - 2 };
            SDL_RenderCopy(ren, sk->sel_bar, NULL, &dst);
        } else {
            fe_fill_rect(ren, x, y + 1, w, h - 2, 244, 152, 24, 255);
        }
    } else {
        fe_fill_rect(ren, x + 2, y + h - 1, w - 4, 1, 186, 208, 232, 185);
    }
    int px_h = (h * 60) / 100;
    if (px_h < 13) px_h = 13;
    int ty = y + (h - px_h) / 2;
    int pad_x = (h >= 50) ? 14 : 9;
    uint8_t ta = dim ? 135 : 255;

    int tx = x + pad_x;
    if (menu_icons && (item_slot >= 0 || badge_slot >= 0 || reserve_badge)) {
        int ic_sz = (h * 62) / 100;
        if (ic_sz < 14) ic_sz = 14;
        int ic_y = y + (h - ic_sz) / 2;
        int gap = (ic_sz >= 28) ? 6 : 4;
        if (reserve_badge || badge_slot >= 0) {
            if (badge_slot >= 0) {
                psz_draw_menu_icon(ren, menu_icons, badge_slot, tx, ic_y, ic_sz, ic_sz, 255);
            }
            tx += ic_sz + gap;
        }
        if (item_slot >= 0) {
            psz_draw_menu_icon(ren, menu_icons, item_slot, tx, ic_y, ic_sz, ic_sz, dim ? 165 : 255);
            tx += ic_sz + gap + 2;
        }
    }

    if (left && left[0]) {
        if (sel) psz_hd_draw_text(ren, tx, ty, px_h, 18, 20, 28, 255, left);
        else     psz_hd_draw_text(ren, tx, ty, px_h, dim ? 116 : 20, dim ? 134 : 28, dim ? 156 : 42, ta, left);
    }
    if (right && right[0]) {
        int rw = psz_hd_text_width(px_h, right);
        int rx = x + w - rw - pad_x;
        if (sel)                  psz_hd_draw_text(ren, rx, ty, px_h, 18, 20, 28, 255, right);
        else if (right_mode == 2) psz_hd_draw_text(ren, rx, ty, px_h, 126, 62, 186, ta, right);
        else if (right_mode == 1) psz_hd_draw_text(ren, rx, ty, px_h, 168, 96, 12, ta, right);
        else                      psz_hd_draw_text(ren, rx, ty, px_h, 34, 52, 78, ta, right);
    }
}

/* Native Mock 2 Single-Screen Submenus: Action Palette (HUD[3]), Items (HUD[4]), Equip (HUD[5]),
 * Mags (HUD[6]), Techniques (HUD[11]), Save (HUD[12]).
 * Uses the exact same 9-slice icy-blue chamfered PSZ windows, smooth orange selection bars,
 * authentic DS pixel-art top-left Status Card, angled royal-blue Section Banner, original DS icons,
 * and 1/4 Info Panel while keeping the live 3D character completely unobstructed in the center! */
static void psz_draw_desktop_native_submenu(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                            SDL_Texture *act_icons[2], SDL_Texture *menu_icons,
                                            int plat, int confirm_south, const PszFrontendUiState *fe,
                                            const PszSubmenuUiState *sub, int info_page,
                                            int res_scale, int fps_mode, const char *gpu_tag) {
    if (!ren || !fe || !sub || !sub->active) return;
    (void)info_page; (void)res_scale; (void)fps_mode; (void)gpu_tag;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    PszUiSkin *sk = psz_ui_skin_get(ren);
    int cut = (vp.h >= 620) ? 10 : 7;

    /* 1. Top-Left Authentic DS Pixel-Art Player Status Card */
    psz_draw_desktop_status_card(ren, vp, fe);

    /* 2. Top-Right Angled Royal-Blue Section Banner */
    {
        int bw = fe_vw(vp, 272);
        if (bw < 216) bw = 216;
        int bh = fe_vh(vp, 48);
        if (bh < 36) bh = 36;
        psz_draw_psz_section_banner(ren, vp.x + vp.w - bw, fe_vy(vp, 6), bw, bh, cut, 2,
                                    sub->title[0] ? sub->title : psz_hud_sub_label(sub->hud_id));
    }

    /* ---- ACTION PALETTE SUBMENU (HUD[3]) ---- */
    if (sub->hud_id == 3) {
        int lx = fe_vx(vp, 6);
        int ly = fe_vy(vp, 108);
        int lw = fe_vw(vp, 308);
        if (lw < 252) lw = 252;
        int total_h = vp.y + vp.h - ly - fe_vh(vp, 44);
        if (total_h > fe_vh(vp, 386)) total_h = fe_vh(vp, 386);
        int gap_y = fe_vh(vp, 8);
        int set_h = (total_h - gap_y) / 2 + fe_vh(vp, 10);
        int lst_h = total_h - gap_y - set_h;
        int hdr_h = fe_vh(vp, 30);
        if (hdr_h < 24) hdr_h = 24;
        int hdr_px = (hdr_h * 60) / 100;
        if (hdr_px < 13) hdr_px = 13;

        /* 1. Top-Left Card: Set Actions (2 staggered 3-slot palettes with original DS icons) */
        if (sk && sk->window_hdr) {
            int sm = (lw * 24) / 308;
            if (sm < 18) sm = 18;
            psz_skin_draw_9slice(ren, sk->window_hdr,
                                 PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H,
                                 30, 30, 50, 28,
                                 lx, ly, lw, set_h,
                                 sm, sm, hdr_h, fe_vh(vp, 12));
        } else {
            psz_draw_glass_panel(ren, lx, ly, lw, set_h, cut);
        }
        psz_hd_draw_text(ren, lx + fe_vw(vp, 16), ly + (hdr_h - hdr_px) / 2, hdr_px, 18, 26, 40, 255, "Set Actions");
        {
            const char *mode_lbl = sub->pal_in_list ? "Editing" : "Select Slot";
            int mlw = psz_hd_text_width(hdr_px - 3, mode_lbl);
            psz_hd_draw_text(ren, lx + lw - mlw - fe_vw(vp, 16), ly + (hdr_h - (hdr_px - 3)) / 2,
                             hdr_px - 3, sub->pal_in_list ? 176 : 48, sub->pal_in_list ? 96 : 74,
                             sub->pal_in_list ? 12 : 108, 255, mode_lbl);
        }

        {
            int ix = lx + fe_vw(vp, 16);
            int iw = lw - fe_vw(vp, 32);
            int body_y = ly + hdr_h + fe_vh(vp, 6);
            int body_h = set_h - hdr_h - fe_vh(vp, 16);
            int tray_gap = fe_vh(vp, 6);
            int tray_h = (body_h - tray_gap) / 2;
            int icon_sz = (tray_h * 68) / 100;
            if (icon_sz > fe_vw(vp, 44)) icon_sz = fe_vw(vp, 44);
            if (icon_sz < 28) icon_sz = 28;
            int stag = (tray_h - icon_sz) / 2;
            if (stag > 10) stag = 10;
            if (stag < 4)  stag = 4;

            for (int grp = 0; grp < 2; grp++) {
                int ty = body_y + grp * (tray_h + tray_gap);
                int grp_active = (!sub->pal_in_list && (sub->pal_slot_cur / 3) == grp) ||
                                 (sub->pal_in_list && (sub->pal_slot_cur / 3) == grp);
                psz_fill_chamfer(ren, ix, ty, iw, tray_h, 6,
                                 grp_active ? 222 : 210, grp_active ? 238 : 228, grp_active ? 252 : 244, 232);
                psz_draw_chamfer_border(ren, ix, ty, iw, tray_h, 6,
                                        grp_active ? 104 : 134, grp_active ? 148 : 164, grp_active ? 196 : 196, 235);

                char glbl[12];
                snprintf(glbl, sizeof(glbl), "SET %d", grp + 1);
                int gpx = fe_spx(vp, 11);
                psz_hd_draw_text(ren, ix + 10, ty + (tray_h - gpx) / 2, gpx, 44, 68, 102, 255, glbl);

                int slots_x0 = ix + fe_vw(vp, 56);
                int slots_w  = iw - fe_vw(vp, 64);
                int step_x   = (slots_w - icon_sz * 3) / 2;
                int max_sx   = fe_spx(vp, 18);
                if (step_x > max_sx) step_x = max_sx;
                if (step_x < 6)      step_x = 6;
                int total_sw = icon_sz * 3 + step_x * 2;
                int sx0 = slots_x0 + (slots_w - total_sw) / 2;

                for (int s = 0; s < 3; s++) {
                    int idx = grp * 3 + s;
                    int sx = sx0 + s * (icon_sz + step_x);
                    int sy = ty + (s == 1 ? (tray_h - icon_sz - 3) : 3);
                    int ring = 0;
                    if (idx == sub->pal_slot_cur) ring = sub->pal_in_list ? 2 : 1;
                    psz_draw_act_icon_slot(ren, act_icons, sx, sy, icon_sz,
                                           &sub->pal_equipped[idx], ring, 0);
                }
            }
        }

        /* 2. Bottom-Left Card: Action List (exact 2x4 visible grid + vertical scrollbar) */
        int lst_y = ly + set_h + gap_y;
        if (sk && sk->window_hdr) {
            int sm = (lw * 24) / 308;
            if (sm < 18) sm = 18;
            psz_skin_draw_9slice(ren, sk->window_hdr,
                                 PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H,
                                 30, 30, 50, 28,
                                 lx, lst_y, lw, lst_h,
                                 sm, sm, hdr_h, fe_vh(vp, 12));
        } else {
            psz_draw_glass_panel(ren, lx, lst_y, lw, lst_h, cut);
        }
        psz_hd_draw_text(ren, lx + fe_vw(vp, 16), lst_y + (hdr_h - hdr_px) / 2, hdr_px, 18, 26, 40, 255, "Action List");
        {
            int total_rows = (sub->pal_list_count + 3) / 4;
            if (total_rows < 1) total_rows = 1;
            int cur_row = (sub->pal_list_cur / 4) + 1;
            char rbuf[20];
            snprintf(rbuf, sizeof(rbuf), "Row %d / %d", cur_row, total_rows);
            int rw = psz_hd_text_width(hdr_px - 3, rbuf);
            psz_hd_draw_text(ren, lx + lw - rw - fe_vw(vp, 16), lst_y + (hdr_h - (hdr_px - 3)) / 2,
                             hdr_px - 3, 48, 74, 108, 255, rbuf);
        }

        {
            int ix = lx + fe_vw(vp, 16);
            int iw = lw - fe_vw(vp, 32);
            int body_y = lst_y + hdr_h + fe_vh(vp, 8);
            int body_h = lst_h - hdr_h - fe_vh(vp, 20);
            int sb_w = fe_spx(vp, 12);
            int grid_w = iw - sb_w - fe_spx(vp, 10);
            int cell_gap_x = fe_vw(vp, 10);
            int cell_gap_y = fe_vh(vp, 10);
            int icon_sz_w = (grid_w - cell_gap_x * 3) / 4;
            int icon_sz_h = (body_h - cell_gap_y) / 2;
            int icon_sz = (icon_sz_w < icon_sz_h) ? icon_sz_w : icon_sz_h;
            if (icon_sz > fe_spx(vp, 52)) icon_sz = fe_spx(vp, 52);
            if (icon_sz < 28) icon_sz = 28;
            int gw_used = icon_sz * 4 + cell_gap_x * 3;
            int gh_used = icon_sz * 2 + cell_gap_y;
            int gx0 = ix + (grid_w - gw_used) / 2;
            int gy0 = body_y + (body_h - gh_used) / 2;

            int scroll = sub->pal_list_scroll;
            int total_rows = (sub->pal_list_count + 3) / 4;
            if (total_rows < 2) total_rows = 2;
            if (scroll < 0) scroll = 0;
            if (scroll > total_rows - 2) scroll = total_rows - 2;

            for (int r = 0; r < 2; r++) {
                for (int c = 0; c < 4; c++) {
                    int idx = (scroll + r) * 4 + c;
                    int cx = gx0 + c * (icon_sz + cell_gap_x);
                    int cy = gy0 + r * (icon_sz + cell_gap_y);
                    if (idx < sub->pal_list_count) {
                        int ring = (sub->pal_in_list && idx == sub->pal_list_cur) ? 1 : 0;
                        psz_draw_act_icon_slot(ren, act_icons, cx, cy, icon_sz,
                                               &sub->pal_list[idx], ring, !sub->pal_in_list);
                    }
                }
            }

            /* Vertical PSZ scrollbar synced to scroll row */
            int sbx = ix + iw - sb_w;
            int sbh = gh_used;
            int sby = gy0;
            psz_fill_chamfer(ren, sbx, sby, sb_w, sbh, 3, 212, 230, 246, 220);
            psz_draw_chamfer_border(ren, sbx, sby, sb_w, sbh, 3, 114, 148, 184, 230);
            int th = (sbh * 2) / total_rows;
            if (th < 22) th = 22;
            int max_sc = total_rows - 2;
            int ty = sby + 2 + ((sbh - th - 4) * scroll) / (max_sc > 0 ? max_sc : 1);
            psz_fill_chamfer(ren, sbx + 2, ty, sb_w - 4, th, 2,
                             sub->pal_in_list ? 242 : 118,
                             sub->pal_in_list ? 166 : 158,
                             sub->pal_in_list ? 28  : 198, 248);
        }

        /* 3. Bottom-Right Action Detail Card (replaces the Start Menu stats panel) */
        if (sub->detail_valid) {
            int dw = fe_vw(vp, 360);
            int dh = fe_vh(vp, 246);
            int dx = vp.x + vp.w - dw - fe_vw(vp, 10);
            int dy = vp.y + vp.h - dh - fe_vh(vp, 26);
            psz_draw_glass_panel(ren, dx, dy, dw, dh, cut);

            int d_ix = dx + fe_vw(vp, 16);
            int d_iw = dw - fe_vw(vp, 32);
            int d_y  = dy + fe_vh(vp, 12);

            int big_ic = fe_vh(vp, 44);
            if (big_ic < 36) big_ic = 36;
            if (big_ic > fe_spx(vp, 52)) big_ic = fe_spx(vp, 52);
            psz_draw_act_icon_slot(ren, act_icons, d_ix, d_y, big_ic, &sub->pal_detail_icon, 0, 0);

            int tx = d_ix + big_ic + 12;
            int npx = fe_spx(vp, 16);
            int spx = fe_spx(vp, 11);
            if (sub->detail_name[0]) {
                psz_hd_draw_text(ren, tx, d_y + 2, npx, 16, 24, 38, 255, sub->detail_name);
                psz_hd_draw_text(ren, tx + 1, d_y + 2, npx, 16, 24, 38, 165, sub->detail_name);
            }
            if (sub->detail_subtitle[0]) {
                psz_hd_draw_text(ren, tx, d_y + npx + 7, spx, 56, 86, 122, 255, sub->detail_subtitle);
            }
            d_y += big_ic + 8;

            fe_fill_rect(ren, d_ix, d_y, d_iw, 1, 146, 178, 210, 190);
            d_y += 8;

            int desc_px = fe_spx(vp, 13);
            if (sub->detail_desc[0]) {
                fe_draw_hd_wrapped(ren, d_ix, d_y, d_iw, desc_px, 3, 3, 24, 38, 58, 255, sub->detail_desc);
                d_y += (desc_px + 3) * 3 + 4;
            }

            if (sub->stat_count > 0) {
                int avail_sh = (dy + dh - fe_vh(vp, 12)) - d_y;
                if (avail_sh > 16) {
                    int srh = avail_sh / sub->stat_count;
                    if (srh > fe_vh(vp, 24)) srh = fe_vh(vp, 24);
                    if (srh < 16) srh = 16;
                    int st_px = (srh * 66) / 100;
                    if (st_px < 11) st_px = 11;
                    if (st_px > fe_spx(vp, 15)) st_px = fe_spx(vp, 15);
                    for (int si = 0; si < sub->stat_count; si++) {
                        const PszSubmenuStat *st = &sub->stats[si];
                        int ry = d_y + si * srh;
                        int ty2 = ry + (srh - st_px) / 2;
                        psz_hd_draw_text(ren, d_ix + 2, ty2, st_px, 34, 52, 78, 255, st->label);
                        int vw = psz_hd_text_width(st_px, st->value);
                        psz_hd_draw_text(ren, d_ix + d_iw - vw - 2, ty2, st_px, 18, 26, 40, 255, st->value);
                        if (si + 1 < sub->stat_count) {
                            fe_fill_rect(ren, d_ix + 2, ry + srh - 1, d_iw - 4, 1, 162, 190, 218, 150);
                        }
                    }
                }
            }
        }

        /* 4. Bottom Chrome */
        psz_draw_start_close_tab(ren, vp);
        int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
        int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
        const PszHintItem items[3] = {
            { ok_ic, sub->pal_in_list ? "Assign" : "Edit Slot" },
            { back_ic, sub->pal_in_list ? "Cancel" : "Back" },
            { PSZ_PROMPT_START, "Close" }
        };
        psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 3);
        return;
    }

    /* ---- TECHNIQUES SUBMENU (HUD[11]) ---- */
    if (sub->hud_id == 11) {
        int lx = fe_vx(vp, 6);
        int ly = fe_vy(vp, 108);
        int lw = fe_vw(vp, 308);
        if (lw < 248) lw = 248;
        int lh = fe_vh(vp, 386);
        int max_lh = vp.y + vp.h - ly - fe_vh(vp, 44);
        if (lh > max_lh) lh = max_lh;
        if (lh < 220) lh = 220;
        int hdr_h = fe_vh(vp, 32);
        if (hdr_h < 26) hdr_h = 26;

        /* 1. Left 9-Slice PSZ Window (Categories or Element/Effect List with original DS icons) */
        if (sk && sk->window_hdr) {
            int sm = (lw * 24) / 308;
            if (sm < 18) sm = 18;
            psz_skin_draw_9slice(ren, sk->window_hdr,
                                 PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H,
                                 30, 30, 50, 28,
                                 lx, ly, lw, lh,
                                 sm, sm, hdr_h, fe_vh(vp, 14));
        } else {
            psz_draw_glass_panel(ren, lx, ly, lw, lh, cut);
        }
        int hdr_px = (hdr_h * 60) / 100;
        if (hdr_px < 13) hdr_px = 13;
        psz_hd_draw_text(ren, lx + fe_vw(vp, 16), ly + (hdr_h - hdr_px) / 2, hdr_px, 18, 26, 40, 255,
                         sub->list_title[0] ? sub->list_title : "Techniques");

        int ix = lx + fe_vw(vp, 16);
        int iw = lw - fe_vw(vp, 32);
        int cy = ly + hdr_h + fe_vh(vp, 8);
        int row_h = fe_vh(vp, 36);
        if (row_h < 28) row_h = 28;
        int show_icons = (sub->sub_state >= 2);
        int mini_ic = row_h - 8;
        if (mini_ic > fe_spx(vp, 26)) mini_ic = fe_spx(vp, 26);
        if (mini_ic < 18) mini_ic = 18;

        for (int i = 0; i < sub->row_count && i < PSZ_SUB_MAX_ROWS; i++) {
            const PszSubmenuRow *r = &sub->rows[i];
            int ry = cy + i * row_h;
            int is_sel = (i == sub->sel);
            if (!show_icons) {
                psz_draw_glass_row(ren, ix, ry, iw, row_h, 3, 2, is_sel, r->dim, r->name, r->right_tag, 0);
            } else {
                /* Draw row highlight + mini original DS icon + label + Lv badge */
                psz_draw_glass_row(ren, ix, ry, iw, row_h, 3, 2, is_sel, r->dim, "", r->right_tag, 0);
                PszSubIconCell ic;
                memset(&ic, 0, sizeof(ic));
                ic.act_id    = (r->icon_bank <= 1u) ? 1 : -1;
                ic.icon_bank = r->icon_bank;
                ic.icon_spr  = r->icon_spr;
                ic.known     = (r->icon_bank <= 1u) ? 1 : 0;
                psz_draw_act_icon_slot(ren, act_icons, ix + 8, ry + (row_h - mini_ic) / 2, mini_ic,
                                       &ic, 0, r->dim);
                int rpx = (row_h * 52) / 100;
                if (rpx < 13) rpx = 13;
                if (rpx > fe_spx(vp, 17)) rpx = fe_spx(vp, 17);
                uint8_t tr = is_sel ? 16 : (r->dim ? 112 : 24);
                uint8_t tg = is_sel ? 20 : (r->dim ? 132 : 34);
                uint8_t tb = is_sel ? 30 : (r->dim ? 156 : 52);
                psz_hd_draw_text(ren, ix + 8 + mini_ic + 10, ry + (row_h - rpx) / 2, rpx, tr, tg, tb, 255, r->name);
            }
        }

        /* 2. Bottom-Right Technique Evolution Card (replaces the Start Menu stats panel) */
        if (sub->detail_valid) {
            int dw = fe_vw(vp, 360);
            int dh = fe_vh(vp, 246);
            int dx = vp.x + vp.w - dw - fe_vw(vp, 10);
            int dy = vp.y + vp.h - dh - fe_vh(vp, 26);
            psz_draw_glass_panel(ren, dx, dy, dw, dh, cut);

            int d_ix = dx + fe_vw(vp, 14);
            int d_iw = dw - fe_vw(vp, 28);
            int d_y  = dy + fe_vh(vp, 10);

            /* Header row: Element/Category name + Lv N / Status pill */
            int npx = fe_spx(vp, 15);
            if (sub->detail_name[0]) {
                psz_hd_draw_text(ren, d_ix, d_y + 1, npx, 16, 24, 38, 255, sub->detail_name);
                psz_hd_draw_text(ren, d_ix + 1, d_y + 1, npx, 16, 24, 38, 160, sub->detail_name);
            }
            {
                char badge[24];
                int b_learned = (sub->tech_mode == 1 && sub->tech_level > 0);
                if (b_learned) snprintf(badge, sizeof(badge), "Lv %d", sub->tech_level);
                else if (sub->tech_mode == 2) snprintf(badge, sizeof(badge), "Not Learned");
                else snprintf(badge, sizeof(badge), "Tap -> Hold");
                int bpx = fe_spx(vp, 12);
                int bw_b = psz_hd_text_width(bpx, badge) + 16;
                int bh_b = bpx + 8;
                int bx_b = d_ix + d_iw - bw_b;
                psz_fill_chamfer(ren, bx_b, d_y - 1, bw_b, bh_b, 4,
                                 b_learned ? 246 : 210, b_learned ? 176 : 228, b_learned ? 34 : 244, 245);
                psz_draw_chamfer_border(ren, bx_b, d_y - 1, bw_b, bh_b, 4,
                                        b_learned ? 176 : 122, b_learned ? 102 : 154, b_learned ? 14 : 188, 240);
                psz_hd_draw_text(ren, bx_b + 8, d_y + 3, bpx,
                                 b_learned ? 20 : 48, b_learned ? 24 : 70, b_learned ? 36 : 98, 255, badge);
            }
            d_y += npx + 8;
            fe_fill_rect(ren, d_ix, d_y, d_iw, 1, 146, 178, 210, 190);
            d_y += 8;

            int ic_sz = fe_vh(vp, 42);
            if (ic_sz < 34) ic_sz = 34;
            if (ic_sz > fe_spx(vp, 48)) ic_sz = fe_spx(vp, 48);
            int arr_h = fe_vh(vp, 22);
            if (arr_h < 16) arr_h = 16;
            int tx = d_ix + ic_sz + 12;
            int tw = d_iw - ic_sz - 12;
            int tname_px = fe_spx(vp, 14);
            int tdesc_px = fe_spx(vp, 11);

            /* Top Form (Uncharged) */
            int y_top = d_y;
            psz_draw_act_icon_slot(ren, act_icons, d_ix, y_top, ic_sz, &sub->tech_icon_norm, 0, 0);
            if (sub->tech_mode == 1) {
                psz_hd_draw_text(ren, tx, y_top, tname_px, 16, 24, 38, 255, sub->tech_name_norm);
                psz_hd_draw_text(ren, tx + 1, y_top, tname_px, 16, 24, 38, 155, sub->tech_name_norm);
                char pp1[20];
                snprintf(pp1, sizeof(pp1), "PP Use  %d", sub->tech_pp_norm);
                int ppw = psz_hd_text_width(tdesc_px, pp1);
                psz_hd_draw_text(ren, d_ix + d_iw - ppw, y_top + 2, tdesc_px, 32, 92, 166, 255, pp1);
                fe_draw_hd_wrapped(ren, tx, y_top + tname_px + 4, tw, tdesc_px, 2, 3,
                                   30, 46, 68, 255, sub->tech_desc_norm);
            } else if (sub->tech_mode == 0) {
                psz_hd_draw_text(ren, tx, y_top, tname_px, 24, 42, 68, 255, "Normal Cast");
                fe_draw_hd_wrapped(ren, tx, y_top + tname_px + 4, tw, tdesc_px, 2, 3,
                                   34, 52, 76, 255, sub->tech_desc_norm);
            } else {
                psz_hd_draw_text(ren, tx, y_top + 2, tname_px, 92, 112, 136, 255, "Uncharged");
                fe_draw_hd_wrapped(ren, tx, y_top + tname_px + 6, tw, tdesc_px, 2, 2,
                                   64, 84, 110, 255, sub->tech_desc_norm);
            }

            /* Downward Charge Arrow + subtle divider */
            int y_arr = y_top + ic_sz + 8;
            psz_draw_charge_arrow(ren, d_ix + ic_sz / 2, y_arr, arr_h);
            fe_fill_rect(ren, tx, y_arr + arr_h / 2, tw, 1, 164, 192, 220, 150);

            /* Bottom Form (Charged) */
            int y_bot = y_arr + arr_h + 8;
            psz_draw_act_icon_slot(ren, act_icons, d_ix, y_bot, ic_sz, &sub->tech_icon_chg, 0, 0);
            if (sub->tech_mode == 1) {
                psz_hd_draw_text(ren, tx, y_bot, tname_px, 16, 24, 38, 255, sub->tech_name_chg);
                psz_hd_draw_text(ren, tx + 1, y_bot, tname_px, 16, 24, 38, 155, sub->tech_name_chg);
                char pp2[20];
                snprintf(pp2, sizeof(pp2), "PP Use  %d", sub->tech_pp_chg);
                int ppw = psz_hd_text_width(tdesc_px, pp2);
                psz_hd_draw_text(ren, d_ix + d_iw - ppw, y_bot + 2, tdesc_px, 32, 92, 166, 255, pp2);
                fe_draw_hd_wrapped(ren, tx, y_bot + tname_px + 4, tw, tdesc_px, 2, 3,
                                   30, 46, 68, 255, sub->tech_desc_chg);
            } else if (sub->tech_mode == 0) {
                psz_hd_draw_text(ren, tx, y_bot, tname_px, 24, 42, 68, 255, "Charged Cast");
                fe_draw_hd_wrapped(ren, tx, y_bot + tname_px + 4, tw, tdesc_px, 2, 3,
                                   34, 52, 76, 255, sub->tech_desc_chg);
            } else {
                psz_hd_draw_text(ren, tx, y_bot + 2, tname_px, 92, 112, 136, 255, "Charged");
                fe_draw_hd_wrapped(ren, tx, y_bot + tname_px + 6, tw, tdesc_px, 2, 2,
                                   64, 84, 110, 255, sub->tech_desc_chg);
            }
        }

        /* 3. Bottom Chrome */
        psz_draw_start_close_tab(ren, vp);
        int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
        int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
        if (sub->sub_state == 1) {
            const PszHintItem items[3] = {
                { ok_ic, "Select" }, { back_ic, "Back" }, { PSZ_PROMPT_START, "Close" }
            };
            psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 3);
        } else {
            const PszHintItem items[2] = {
                { back_ic, "Categories" }, { PSZ_PROMPT_START, "Close" }
            };
            psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 2);
        }
        return;
    }

    /* ---- SAVE SUBMENU (HUD[12]) ---- */
    if (sub->hud_id == 12) {
        int lx = fe_vx(vp, 6);
        int ly = fe_vy(vp, 108);
        int lw = fe_vw(vp, 344);
        if (lw < 280) lw = 280;
        int lh = fe_vh(vp, sub->popup_mode == 3 ? 286 : 210);
        if (lh < 180) lh = 180;
        int hdr_h = fe_vh(vp, 32);
        if (hdr_h < 26) hdr_h = 26;

        if (sk && sk->window_hdr) {
            int sm = (lw * 24) / 344;
            if (sm < 18) sm = 18;
            psz_skin_draw_9slice(ren, sk->window_hdr,
                                 PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H,
                                 30, 30, 50, 28,
                                 lx, ly, lw, lh,
                                 sm, sm, hdr_h, fe_vh(vp, 14));
        } else {
            psz_draw_glass_panel(ren, lx, ly, lw, lh, cut);
        }
        int hdr_px = (hdr_h * 60) / 100;
        if (hdr_px < 13) hdr_px = 13;
        psz_hd_draw_text(ren, lx + fe_vw(vp, 16), ly + (hdr_h - hdr_px) / 2, hdr_px, 18, 26, 40, 255, "Save Game");

        int ix = lx + fe_vw(vp, 16);
        int iw = lw - fe_vw(vp, 32);
        int cy = ly + hdr_h + fe_vh(vp, 8);

        /* Character save metadata summary card */
        int mh = fe_vh(vp, 68);
        psz_draw_psz_inner_box(ren, ix, cy, iw, mh);
        int mpx1 = fe_spx(vp, 14);
        int mpx2 = fe_spx(vp, 12);
        if (sub->save_meta_1[0]) {
            psz_hd_draw_text(ren, ix + 10, cy + 7, mpx1, 18, 26, 42, 255, sub->save_meta_1);
            psz_hd_draw_text(ren, ix + 11, cy + 7, mpx1, 18, 26, 42, 160, sub->save_meta_1);
        }
        if (sub->save_meta_2[0]) {
            psz_hd_draw_text(ren, ix + 10, cy + 7 + mpx1 + 5, mpx2, 48, 70, 100, 255, sub->save_meta_2);
        }
        if (sub->save_meta_3[0]) {
            psz_hd_draw_text(ren, ix + 10, cy + 7 + mpx1 + mpx2 + 9, mpx2, 48, 70, 100, 255, sub->save_meta_3);
        }
        cy += mh + fe_vh(vp, 10);

        /* Prompt text */
        int ppx = fe_spx(vp, 14);
        fe_draw_hd_wrapped(ren, ix + 4, cy, iw - 8, ppx, 4, 3, 20, 30, 46, 255,
                           sub->popup_msg[0] ? sub->popup_msg : "Would you like to save?");
        cy += (ppx + 4) * 2 + fe_vh(vp, 12);

        /* Yes / No smooth orange rows */
        if (sub->popup_mode == 3) {
            int row_h = fe_vh(vp, 34);
            if (row_h < 26) row_h = 26;
            for (int i = 0; i < 2; i++) {
                psz_draw_glass_row(ren, ix, cy, iw, row_h, 3, 2,
                                   sub->popup_cursor == i, 0,
                                   sub->popup_labels[i][0] ? sub->popup_labels[i] : (i == 0 ? "Yes" : "No"),
                                   "", 0);
                cy += row_h;
            }
        }

        psz_draw_start_close_tab(ren, vp);
        int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
        int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
        const PszHintItem items[3] = {
            { ok_ic, "Confirm" }, { back_ic, "Back" }, { PSZ_PROMPT_START, "Close" }
        };
        psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 3);
        return;
    }

    /* ---- ITEMS (4) / EQUIP (5) / MAGS (6) ---- */
    int lx = fe_vx(vp, 6);
    int ly = fe_vy(vp, 108);
    int lw = fe_vw(vp, 308);
    if (lw < 248) lw = 248;
    int lh = fe_vh(vp, 386);
    int max_lh = vp.y + vp.h - ly - fe_vh(vp, 44);
    if (lh > max_lh) lh = max_lh;
    if (lh < 220) lh = 220;
    int hdr_h = fe_vh(vp, 32);
    if (hdr_h < 26) hdr_h = 26;

    /* Left 9-Slice PSZ Window (exact Mock 2 Main Menu / System skin!) */
    if (sk && sk->window_hdr) {
        int sm = (lw * 24) / 308;
        if (sm < 18) sm = 18;
        psz_skin_draw_9slice(ren, sk->window_hdr,
                             PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H,
                             30, 30, 50, 28,
                             lx, ly, lw, lh,
                             sm, sm, hdr_h, fe_vh(vp, 14));
    } else {
        psz_draw_glass_panel(ren, lx, ly, lw, lh, cut);
    }

    int hdr_px = (hdr_h * 60) / 100;
    if (hdr_px < 13) hdr_px = 13;
    psz_hd_draw_text(ren, lx + fe_vw(vp, 16), ly + (hdr_h - hdr_px) / 2, hdr_px, 18, 26, 40, 255,
                     sub->list_title[0] ? sub->list_title : sub->title);

    /* Pack count right-aligned inside header on Items */
    if (sub->hud_id == 4 && sub->bag_cap > 0) {
        char capbuf[24];
        snprintf(capbuf, sizeof(capbuf), "%d / %d", sub->bag_used, sub->bag_cap);
        int cw_t = psz_hd_text_width(hdr_px - 2, capbuf);
        psz_hd_draw_text(ren, lx + lw - cw_t - fe_vw(vp, 18), ly + (hdr_h - (hdr_px - 2)) / 2,
                         hdr_px - 2, 36, 56, 84, 255, capbuf);
    }

    int ix = lx + fe_vw(vp, 16);
    int iw = lw - fe_vw(vp, 32);
    int cy = ly + hdr_h + fe_vh(vp, 6);

    /* Optional 4-Tab Bar (Items / Mag Feed) */
    if (sub->tab_count > 0) {
        int tab_h = fe_vh(vp, 26);
        if (tab_h < 22) tab_h = 22;
        int gap = 4;
        int tw = (iw - gap * (sub->tab_count - 1)) / sub->tab_count;
        int tpx = (tab_h * 56) / 100;
        if (tpx < 11) tpx = 11;
        for (int ti = 0; ti < sub->tab_count; ti++) {
            int tx = ix + ti * (tw + gap);
            int act = (ti == sub->active_tab);
            if (act) {
                psz_fill_chamfer(ren, tx, cy, tw, tab_h, 4, 246, 172, 24, 255);
                psz_draw_chamfer_border(ren, tx, cy, tw, tab_h, 4, 184, 106, 12, 255);
            } else {
                psz_fill_chamfer(ren, tx, cy, tw, tab_h, 4, 212, 230, 246, 235);
                psz_draw_chamfer_border(ren, tx, cy, tw, tab_h, 4, 118, 152, 188, 230);
            }
            const char *tl = sub->tab_labels[ti];
            int lw_t = psz_hd_text_width(tpx, tl);
            psz_hd_draw_text(ren, tx + (tw - lw_t) / 2, cy + (tab_h - tpx) / 2, tpx,
                             act ? 20 : 38, act ? 24 : 58, act ? 36 : 86, 255, tl);
        }
        cy += tab_h + fe_vh(vp, 6);
    }

    /* Scrollable Item / Equip / Mag List */
    int list_bottom = ly + lh - fe_vh(vp, 16);
    int list_h = list_bottom - cy;
    int row_h = fe_vh(vp, 32);
    if (row_h < 25) row_h = 25;
    int max_vis = list_h / row_h;
    if (max_vis < 4) max_vis = 4;
    if (max_vis > 10) max_vis = 10;

    int need_sb = (sub->item_count > max_vis);
    int sb_w = need_sb ? 12 : 0;
    int list_w = iw - (need_sb ? (sb_w + 6) : 0);

    if (sub->item_count <= 0) {
        int epx = fe_spx(vp, 14);
        psz_hd_draw_text(ren, ix + 10, cy + 12, epx, 92, 114, 140, 255, "No items in this category.");
    } else {
        int top = 0;
        if (sub->sel >= max_vis) top = sub->sel - max_vis + 1;
        if (top > sub->item_count - max_vis) top = sub->item_count - max_vis;
        if (top < 0) top = 0;

        /* Check if any visible row has a status badge so icons line up cleanly */
        int any_badge = (sub->hud_id == 5 && sub->sub_state != 4) ? 1 : 0;
        for (int vi = 0; !any_badge && vi < max_vis && (top + vi) < sub->item_count; vi++) {
            int ri = (top + vi) - sub->row_base;
            if (ri >= 0 && ri < sub->row_count && sub->rows[ri].status_badge != 0) any_badge = 1;
        }

        for (int vi = 0; vi < max_vis && (top + vi) < sub->item_count; vi++) {
            int idx = top + vi;
            int ri = idx - sub->row_base;
            if (ri < 0 || ri >= sub->row_count) continue;
            const PszSubmenuRow *r = &sub->rows[ri];
            int is_sel = (idx == sub->sel);
            int rmode = r->equipped ? 1 : (r->is_special ? 2 : 0);
            int item_slot = -1;
            if (r->icon_bank == 0 && r->icon_spr < 9)      item_slot = (int)r->icon_spr;
            else if (r->icon_bank == 1 && r->icon_spr < 4) item_slot = 9 + (int)r->icon_spr;
            int badge_slot = (r->status_badge == 1) ? 13 : ((r->status_badge == 2) ? 14 : -1);
            psz_draw_glass_row_icons(ren, ix, cy + vi * row_h, list_w, row_h,
                                     is_sel, r->dim, r->name, r->right_tag, rmode,
                                     menu_icons, item_slot, badge_slot, any_badge);
        }

        /* Crisp slim PSZ vertical scrollbar when list overflows */
        if (need_sb) {
            int sbx = ix + list_w + 6;
            int sbh = max_vis * row_h;
            psz_fill_chamfer(ren, sbx, cy, sb_w, sbh, 3, 212, 230, 246, 220);
            psz_draw_chamfer_border(ren, sbx, cy, sb_w, sbh, 3, 114, 148, 184, 230);
            int th = (sbh * max_vis) / sub->item_count;
            if (th < 22) th = 22;
            int max_top = sub->item_count - max_vis;
            int ty = cy + 2 + ((sbh - th - 4) * top) / (max_top > 0 ? max_top : 1);
            psz_fill_chamfer(ren, sbx + 2, ty, sb_w - 4, th, 2, 118, 158, 198, 248);
        }
    }

    /* Bottom-Right Detail Card (replaces the Start Menu 1/4 stats panel!) */
    if (sub->detail_valid) {
        int dw = fe_vw(vp, 360);
        int dh = fe_vh(vp, 246);
        int dx = vp.x + vp.w - dw - fe_vw(vp, 10);
        int dy = vp.y + vp.h - dh - fe_vh(vp, 26);
        psz_draw_glass_panel(ren, dx, dy, dw, dh, cut);

        int d_ix = dx + fe_vw(vp, 16);
        int d_iw = dw - fe_vw(vp, 32);
        int d_y  = dy + fe_vh(vp, 12);

        /* Name + Authentic Original DS Rarity Stars (5 or 7 stars, gold/red filled + dark empty!) */
        int npx = fe_spx(vp, 16);
        if (sub->detail_name[0]) {
            psz_hd_draw_text(ren, d_ix, d_y, npx, 16, 24, 38, 255, sub->detail_name);
            psz_hd_draw_text(ren, d_ix + 1, d_y, npx, 16, 24, 38, 165, sub->detail_name);
        }
        if (sub->detail_rarity > 0 && sub->detail_rarity <= 7) {
            int total_st = (sub->detail_rarity > 5) ? 7 : 5;
            int st_h = fe_spx(vp, 14);
            int st_w = (st_h * 7 + 5) / 10;
            int st_gap = (st_h >= 20) ? 2 : 1;
            int sx0 = d_ix + d_iw - (total_st * (st_w + st_gap) - st_gap);
            int fill_slot = (sub->detail_rarity >= 6) ? 17 : 15; /* Red stars for 6-7*, Gold for 1-5* */
            for (int si = 0; si < total_st; si++) {
                int sx = sx0 + si * (st_w + st_gap);
                int sy = d_y + (npx - st_h) / 2;
                if (menu_icons) {
                    psz_draw_menu_icon(ren, menu_icons, (si < sub->detail_rarity) ? fill_slot : 16,
                                       sx, sy, st_w, st_h, 255);
                } else if (sk && sk->star_lv && si < sub->detail_rarity) {
                    SDL_Rect sr = { sx, sy, st_h, st_h };
                    SDL_RenderCopy(ren, sk->star_lv, NULL, &sr);
                }
            }
        }
        d_y += npx + 3;

        /* Subtitle + Authentic DS Class Compatibility Badges (HH NH CH HR CR HF NF) right-aligned! */
        int spx = fe_spx(vp, 11);
        int cls_h = (menu_icons && sub->detail_class_mask != 0) ? fe_spx(vp, 16) : 0;
        int row2_h = (cls_h > spx) ? cls_h : spx;
        if (sub->detail_subtitle[0]) {
            psz_hd_draw_text(ren, d_ix, d_y + (row2_h - spx) / 2, spx, 56, 86, 122, 255, sub->detail_subtitle);
        }
        if (cls_h > 0) {
            int cgap = (cls_h >= 24) ? 2 : 1;
            int bx0 = d_ix + d_iw - (7 * (cls_h + cgap) - cgap);
            int by0 = d_y + (row2_h - cls_h) / 2;
            for (int ci = 0; ci < 7; ci++) {
                int bx = bx0 + ci * (cls_h + cgap);
                if (ci == sub->detail_player_cls_grp) {
                    psz_draw_menu_icon(ren, menu_icons, 26, bx, by0, cls_h, cls_h, 255);
                }
                int ok = ((sub->detail_class_mask & (1u << ci)) != 0);
                psz_draw_menu_icon(ren, menu_icons, ok ? (19 + ci) : 18, bx, by0, cls_h, cls_h, 255);
            }
        }
        if (row2_h > 0) d_y += row2_h + 4;

        /* Hairline divider */
        fe_fill_rect(ren, d_ix, d_y, d_iw, 1, 146, 178, 210, 190);
        d_y += 6;

        /* Description */
        int desc_px = fe_spx(vp, 12);
        if (sub->detail_desc[0]) {
            fe_draw_hd_wrapped(ren, d_ix, d_y, d_iw, desc_px, 2, 2, 26, 40, 62, 255, sub->detail_desc);
            d_y += (desc_px + 2) * 2 + 4;
        }

        /* Live Stats + Green/Red Upgrade Deltas */
        if (sub->stat_count > 0) {
            int avail_sh = (dy + dh - fe_vh(vp, 12)) - d_y;
            int srh = avail_sh / sub->stat_count;
            if (srh > fe_vh(vp, 24)) srh = fe_vh(vp, 24);
            if (srh < 16) srh = 16;
            int st_px = (srh * 66) / 100;
            if (st_px < 11) st_px = 11;
            if (st_px > fe_spx(vp, 16)) st_px = fe_spx(vp, 16);
            for (int si = 0; si < sub->stat_count; si++) {
                const PszSubmenuStat *st = &sub->stats[si];
                int ry = d_y + si * srh;
                int ty = ry + (srh - st_px) / 2;
                psz_hd_draw_text(ren, d_ix + 2, ty, st_px, 34, 52, 78, 255, st->label);
                uint8_t vr = (st->delta > 0) ? 18  : (st->delta < 0 ? 196 : 18);
                uint8_t vg = (st->delta > 0) ? 136 : (st->delta < 0 ? 38  : 26);
                uint8_t vb = (st->delta > 0) ? 68  : (st->delta < 0 ? 44  : 40);
                int vw = psz_hd_text_width(st_px, st->value);
                psz_hd_draw_text(ren, d_ix + d_iw - vw - 2, ty, st_px, vr, vg, vb, 255, st->value);
                if (si + 1 < sub->stat_count) {
                    fe_fill_rect(ren, d_ix + 2, ry + srh - 1, d_iw - 4, 1, 162, 190, 218, 150);
                }
            }
        }
    }

    /* Floating Action Popup (Use/Drop, Equip/Unequip, Feed/Equip) or Drop Quantity Stepper */
    if (sub->popup_mode == 1 || sub->popup_mode == 2) {
        int pw = fe_vw(vp, sub->popup_mode == 2 ? 210 : 176);
        if (pw < 156) pw = 156;
        int phdr = fe_vh(vp, 28);
        if (phdr < 24) phdr = 24;
        int prow_h = fe_vh(vp, 32);
        if (prow_h < 26) prow_h = 26;
        int ph = (sub->popup_mode == 1) ? (phdr + sub->popup_count * prow_h + fe_vh(vp, 18))
                                        : (phdr + fe_vh(vp, 76));
        int px = lx + lw + fe_vw(vp, 10);
        int py = ly + hdr_h + fe_vh(vp, 24);
        if (sk && sk->window_hdr) {
            psz_skin_draw_9slice(ren, sk->window_hdr,
                                 PSZ_SKIN_WINDOW_HDR_9SLICE_W, PSZ_SKIN_WINDOW_HDR_9SLICE_H,
                                 30, 30, 50, 28,
                                 px, py, pw, ph,
                                 16, 16, phdr, 12);
        } else {
            psz_draw_glass_panel(ren, px, py, pw, ph, 8);
        }
        int p_hpx = (phdr * 58) / 100;
        if (p_hpx < 12) p_hpx = 12;
        psz_hd_draw_text(ren, px + 14, py + (phdr - p_hpx) / 2, p_hpx, 18, 26, 40, 255,
                         sub->popup_title[0] ? sub->popup_title : "Action");
        int p_ix = px + 12;
        int p_iw = pw - 24;
        int p_cy = py + phdr + 5;
        if (sub->popup_mode == 1) {
            for (int pi = 0; pi < sub->popup_count; pi++) {
                psz_draw_glass_row(ren, p_ix, p_cy + pi * prow_h, p_iw, prow_h, 3, 2,
                                   sub->popup_cursor == pi, !sub->popup_enabled[pi],
                                   sub->popup_labels[pi], "", 0);
            }
        } else {
            char qtxt[32];
            snprintf(qtxt, sizeof(qtxt), "<  %d / %d  >", sub->popup_qty, sub->popup_max_qty);
            int qpx = fe_spx(vp, 16);
            int qw = psz_hd_text_width(qpx, qtxt);
            psz_hd_draw_text(ren, p_ix + (p_iw - qw) / 2, p_cy + 10, qpx, 18, 26, 42, 255, qtxt);
            char stxt[32];
            snprintf(stxt, sizeof(stxt), "Step: %d  (L/R: x1/x10)", sub->popup_step);
            int spx2 = fe_spx(vp, 11);
            int sw2 = psz_hd_text_width(spx2, stxt);
            psz_hd_draw_text(ren, p_ix + (p_iw - sw2) / 2, p_cy + fe_spx(vp, 14) + qpx + fe_spx(vp, 6), spx2, 56, 82, 114, 255, stxt);
        }
    }

    /* Bottom Chrome: Angled [START] Close tab + slim prompt bar */
    psz_draw_start_close_tab(ren, vp);
    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    if (sub->tab_count > 0) {
        const PszHintItem items[4] = {
            { ok_ic, "Select" }, { back_ic, "Back" },
            { PSZ_PROMPT_L, "Tab" }, { PSZ_PROMPT_START, "Close" }
        };
        psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 4);
    } else {
        const PszHintItem items[3] = {
            { ok_ic, "Select" }, { back_ic, "Back" }, { PSZ_PROMPT_START, "Close" }
        };
        psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 3);
    }
}

/* Authentic PSZ Floating Submenu Chrome (Items/Equip/Palette/Mags/Techs/Quest/Save, #102) */
static void psz_draw_desktop_start_submenu_chrome(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                                  int plat, int confirm_south, const PszFrontendUiState *fe,
                                                  int info_page, int res_scale, int fps_mode, const char *gpu_tag) {
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    psz_draw_desktop_status_card(ren, vp, fe);

    int cut = (vp.h >= 620) ? 10 : 7;

    /* Top-Right Angled Royal-Blue Section Banner */
    {
        int bw = fe_vw(vp, 272);
        if (bw < 216) bw = 216;
        int bh = fe_vh(vp, 48);
        if (bh < 36) bh = 36;
        int bx = vp.x + vp.w - bw;
        int by = fe_vy(vp, 6);
        psz_draw_psz_section_banner(ren, bx, by, bw, bh, cut, 2, psz_hud_sub_label(fe->hud_id));
    }

    /* Sleek PSZ icy-blue chamfered container behind extracted DS submenu cards */
    int bx = fe_vx(vp, fe->hud_id == 3 ? 10 : 226);
    int by = fe_vy(vp, fe->hud_id == 3 ? 148 : 246);
    int bw = fe_vw(vp, fe->hud_id == 3 ? 940 : 458);
    int bh = fe_vh(vp, fe->hud_id == 3 ? 350 : 256);
    psz_draw_glass_panel(ren, bx, by, bw, bh, cut);

    (void)info_page; (void)res_scale; (void)fps_mode; (void)gpu_tag;
    psz_draw_start_close_tab(ren, vp);
    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    const PszHintItem items[3] = {
        { ok_ic, "Select" }, { back_ic, "Back" }, { PSZ_PROMPT_START, "Close" }
    };
    psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 3);
}

/* Native Single-Screen Message Pack / Info Dialog card (HUD[15] & HUD[16], #83/#102) */
static void psz_draw_desktop_msg_dialog(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                        int plat, int confirm_south, const PszFrontendUiState *fe) {
    int cw = fe_vw(vp, 620);
    int ch = fe_vh(vp, 210);
    int cx = vp.x + (vp.w - cw) / 2;
    int cy = vp.y + vp.h - ch - fe_vh(vp, 44);
    int tsc = (vp.h >= 600) ? 2 : 1;
    int cut = (vp.h >= 600) ? 10 : 7;
    int hdr_h = 7 * tsc + ((tsc >= 2) ? 14 : 10);
    const char *hdr = (fe->hud_id == 16) ? "QUEST NOTICE" : "MESSAGE PACK";

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    psz_draw_glass_panel(ren, cx, cy, cw, ch, cut);
    psz_draw_diag_tab_hdr(ren, cx, cy, (cw * 46) / 100, hdr_h, cut, tsc, hdr);

    int pad = fe_vw(vp, 12);
    int bx = cx + pad;
    int by = cy + hdr_h + fe_vh(vp, 6);
    int bw = cw - pad * 2;
    int bh = ch - (by - cy) - fe_vh(vp, 36);
    psz_draw_psz_inner_box(ren, bx, by, bw, bh);

    const char *src = fe->msg_text[0] ? fe->msg_text : "READING DATA...";
    int fsc = (vp.h >= 700) ? 2 : 1;
    int char_w = 6 * fsc;
    int max_cols = (bw - 24) / (char_w > 0 ? char_w : 6);
    if (max_cols < 16) max_cols = 16;
    if (max_cols > 72) max_cols = 72;
    int line_h = 10 * fsc + 4;
    int ly = by + 12;
    int max_y = by + bh - line_h;

    const char *p = src;
    while (*p && ly <= max_y) {
        char line[80];
        int len = 0, last_sp = -1;
        while (p[len] && p[len] != '\n' && len < max_cols) {
            if (p[len] == ' ') last_sp = len;
            len++;
        }
        int take = len;
        if (p[len] && p[len] != '\n' && last_sp > 0) take = last_sp;
        memcpy(line, p, (size_t)take);
        line[take] = '\0';
        psz_ui_draw_text(ren, bx + 12, ly, fsc, 20, 30, 48, 255, line);
        ly += line_h;
        p += take;
        if (*p == '\n' || *p == ' ') p++;
    }

    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    int ic = (vp.h >= 620) ? 18 : 14;
    int fy = cy + ch - ic - fe_vh(vp, 10);
    int fx = cx + cw - fe_vw(vp, 156);
    psz_draw_prompt_icon(ren, prompts, plat, ok_ic, fx, fy, ic);
    fx += ic + 4;
    psz_draw_prompt_icon(ren, prompts, plat, back_ic, fx, fy, ic);
    fx += ic + 6;
    psz_ui_draw_text(ren, fx, fy + (ic - 7) / 2, 1, 22, 34, 52, 255, "CLOSE");
}

/* Native Single-Screen Game Over / Revive Dialog (HUD[7]) */
static void psz_draw_desktop_death_dialog(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                          int plat, int confirm_south, const PszFrontendUiState *fe) {
    if (!ren || !fe) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    /* Keep top-left Status Card & top-right Revive banner visible */
    psz_draw_desktop_status_card(ren, vp, fe);
    int cut = (vp.h >= 620) ? 10 : 7;
    {
        int bw = fe_vw(vp, 272);
        if (bw < 216) bw = 216;
        int bh = fe_vh(vp, 48);
        if (bh < 36) bh = 36;
        int bx = vp.x + vp.w - bw;
        int by = fe_vy(vp, 6);
        psz_draw_psz_section_banner(ren, bx, by, bw, bh, cut, 2, "Revive");
    }

    int is_choice = (fe->page_id == 2);
    int cw = fe_vw(vp, 520);
    if (cw < 360) cw = 360;
    int ch = fe_vh(vp, is_choice ? 236 : 168);
    if (ch < (is_choice ? 190 : 136)) ch = is_choice ? 190 : 136;
    int cx = vp.x + (vp.w - cw) / 2;
    int cy = vp.y + (vp.h - ch) / 2 + fe_vh(vp, 28);
    int tsc = (vp.h >= 600) ? 2 : 1;
    int hdr_h = 7 * tsc + ((tsc >= 2) ? 14 : 10);

    psz_draw_glass_panel(ren, cx, cy, cw, ch, cut);
    psz_draw_diag_tab_hdr(ren, cx, cy, (cw * 44) / 100, hdr_h, cut, tsc, is_choice ? "RETURN TO CITY" : "INCAPACITATED");

    int pad = fe_vw(vp, 14);
    int bx = cx + pad;
    int by = cy + hdr_h + fe_vh(vp, 8);
    int bw = cw - pad * 2;
    int bh = ch - (by - cy) - fe_vh(vp, 14);
    psz_draw_psz_inner_box(ren, bx, by, bw, bh);

    /* Render live message text (word-wrapped inside inner box) */
    const char *src = fe->msg_text[0] ? fe->msg_text
                                      : (is_choice ? "Return to the city?" : "You have fallen!");
    int px_h = (vp.h >= 720) ? 18 : 14;
    int max_w = bw - 28;
    int ly = by + fe_vh(vp, 14);
    int line_h = px_h + 6;
    int max_msg_y = is_choice ? (by + bh - fe_vh(vp, 84)) : (by + bh - line_h - 8);
    const char *p = src;
    while (*p && ly <= max_msg_y) {
        char line[96];
        int len = 0, last_sp = -1;
        while (p[len] && p[len] != '\n' && len < 90) {
            line[len] = p[len];
            line[len + 1] = '\0';
            if (p[len] == ' ') last_sp = len;
            if (psz_hd_text_width(px_h, line) > max_w && len > 0) break;
            len++;
        }
        int take = len;
        if (p[len] && p[len] != '\n' && last_sp > 0) take = last_sp;
        memcpy(line, p, (size_t)take);
        line[take] = '\0';
        psz_hd_draw_text(ren, bx + 14, ly, px_h, 20, 30, 48, 255, line);
        ly += line_h;
        p += take;
        if (*p == '\n' || *p == ' ') p++;
    }

    /* Yes / No selectable rows when in Return-to-City confirmation state (page_id == 2) */
    if (is_choice) {
        char c0[64], c1[64];
        c0[0] = '\0'; c1[0] = '\0';
        const char *nl = strchr(fe->story_choices, '\n');
        if (nl) {
            size_t n0 = (size_t)(nl - fe->story_choices);
            if (n0 >= sizeof(c0)) n0 = sizeof(c0) - 1;
            memcpy(c0, fe->story_choices, n0); c0[n0] = '\0';
            snprintf(c1, sizeof(c1), "%s", nl + 1);
        }
        if (!c0[0]) snprintf(c0, sizeof(c0), "Yes");
        if (!c1[0]) snprintf(c1, sizeof(c1), "No");
        const char *labels[2] = { c0, c1 };
        int row_h = fe_vh(vp, 30);
        if (row_h < 24) row_h = 24;
        int row_gap = 6;
        int total_rows_h = row_h * 2 + row_gap;
        int ry0 = by + bh - total_rows_h - 10;
        int rx = bx + 12;
        int rw = bw - 24;
        int sel = (fe->cursor == 1) ? 1 : 0;
        for (int i = 0; i < 2; i++) {
            int ry = ry0 + i * (row_h + row_gap);
            if (i == sel) {
                fe_fill_rect(ren, rx, ry, rw, row_h, 248, 166, 26, 255);
                fe_fill_rect(ren, rx + 2, ry + 2, rw - 4, row_h / 3, 255, 198, 64, 180);
                fe_draw_rect(ren, rx, ry, rw, row_h, 196, 112, 12, 255);
            } else {
                fe_fill_rect(ren, rx, ry, rw, row_h, 242, 247, 252, 235);
                fe_draw_rect(ren, rx, ry, rw, row_h, 150, 178, 206, 220);
            }
            int ty = ry + (row_h - px_h) / 2;
            psz_hd_draw_text(ren, rx + 14, ty, px_h, 20, 28, 44, 255, labels[i]);
        }
    }

    int eff_south = (plat == PSZ_PROMPT_PLAT_KB) ? 1 : confirm_south;
    int ok_ic = eff_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    const PszHintItem items[1] = { { ok_ic, is_choice ? "Select" : "Continue" } };
    psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 1);
}

/* Draw positional button badges (West / South / East) + active Flip key badge anchored to dst_pal (#102). */
static void psz_draw_desktop_palette_badges(SDL_Renderer *ren, SDL_Rect vp, SDL_Rect dst_pal,
                                            SDL_Texture *prompts[4][8], int plat, int pal_page, int ctx_active) {
    static const int k_slot_icons[3] = { PSZ_PROMPT_WEST, PSZ_PROMPT_SOUTH, PSZ_PROMPT_EAST };
    /* Exact centers inside the 128x58 DS Action Palette slice (per-mille of dst_pal.w / dst_pal.h) */
    static const int k_rx[3] = { 125, 376, 627 };
    static const int k_ry[3] = { 602, 846, 602 };
    int sz = (dst_pal.h * 20) / 100;
    if (sz < 14) sz = 14;
    if (sz > 22) sz = 22;
    uint8_t br = pal_page == 1 ? 236 : 48;
    uint8_t bg = pal_page == 1 ? 142 : 66;
    uint8_t bb = pal_page == 1 ? 22  : 94;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    for (int i = 0; i < 3; i++) {
        int cx = dst_pal.x + (dst_pal.w * k_rx[i]) / 1000;
        int cy = dst_pal.y + (dst_pal.h * k_ry[i]) / 1000;
        int bx = cx - sz / 2;
        int by = cy - sz / 2;
        psz_fill_chamfer(ren, bx - 2, by - 2, sz + 4, sz + 4, 3, 20, 30, 48, 215);
        psz_draw_chamfer_border(ren, bx - 2, by - 2, sz + 4, sz + 4, 3, br, bg, bb, 240);
        psz_draw_prompt_icon(ren, prompts, plat, k_slot_icons[i], bx, by, sz);
    }

    /* Overlay actual R-flip button badge ([W] on KB, [R1]/[RB]/[R] on gamepad) over baked DS 'R' corner */
    {
        int fsz = sz;
        int fcx = dst_pal.x + (dst_pal.w * 914) / 1000;
        int fcy = dst_pal.y + (dst_pal.h * 795) / 1000;
        int fbx = fcx - fsz / 2;
        int fby = fcy - fsz / 2;
        uint8_t fr = pal_page == 1 ? 248 : 20;
        uint8_t fg = pal_page == 1 ? 156 : 30;
        uint8_t fb = pal_page == 1 ? 24  : 48;
        psz_fill_chamfer(ren, fbx - 2, fby - 2, fsz + 4, fsz + 4, 3, fr, fg, fb, 235);
        psz_draw_chamfer_border(ren, fbx - 2, fby - 2, fsz + 4, fsz + 4, 3,
                                pal_page == 1 ? 255 : 96, pal_page == 1 ? 220 : 148, pal_page == 1 ? 120 : 196, 250);
        psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_R, fbx, fby, fsz);
    }

    if (ctx_active && plat == PSZ_PROMPT_PLAT_KB) {
        const char *msg = "[E] Interact";
        int px_h = (vp.h >= 720) ? 14 : 12;
        int tw = psz_hd_text_width(px_h, msg);
        int pw = tw + 14;
        int ph = px_h + 6;
        int cx_pal = dst_pal.x + (dst_pal.w * 376) / 1000;
        int px = cx_pal - pw / 2;
        int py = dst_pal.y - ph - 4;
        psz_fill_chamfer(ren, px, py, pw, ph, 4, 162, 198, 230, 236);
        psz_draw_chamfer_border(ren, px, py, pw, ph, 4, 48, 66, 94, 255);
        psz_hd_draw_text(ren, px + 7, py + 3, px_h, 18, 26, 40, 255, msg);
    }
}

/* Subtle Map Toggle key badge tucked cleanly on the top-right radar corner */
static void psz_draw_desktop_radar_badge(SDL_Renderer *ren, SDL_Rect dst_rad,
                                         SDL_Texture *prompts[4][8], int plat) {
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    if (plat == PSZ_PROMPT_PLAT_KB) {
        const char *lbl = "M";
        int bw = 18, bh = 16;
        int bx = dst_rad.x + 6;
        int by = dst_rad.y + dst_rad.h - bh - 5;
        psz_fill_chamfer(ren, bx, by, bw, bh, 3, 20, 30, 48, 225);
        psz_draw_chamfer_border(ren, bx, by, bw, bh, 3, 96, 148, 196, 240);
        psz_ui_draw_text(ren, bx + (bw - 5) / 2, by + (bh - 7) / 2, 1, 232, 242, 255, 255, lbl);
    } else {
        int sz = 16;
        int bx = dst_rad.x + 6;
        int by = dst_rad.y + dst_rad.h - sz - 5;
        psz_fill_chamfer(ren, bx - 2, by - 2, sz + 4, sz + 4, 3, 20, 30, 48, 220);
        psz_draw_chamfer_border(ren, bx - 2, by - 2, sz + 4, sz + 4, 3, 96, 148, 196, 240);
        psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_SELECT, bx, by, sz);
    }
}

/* Native PSZ-Style Light Icy-Blue Party Member HP Cards (Kai, Sarisa, Ogi, Reve, Co-op allies) */
static void psz_draw_desktop_party_hud(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (!fe || fe->party_count <= 0) return;
    int cnt = fe->party_count;
    if (cnt > 3) cnt = 3;
    int x0 = fe_vx(vp, 10);
    int st_h = fe_vh(vp, 92);
    if (st_h < 76) st_h = 76;
    int y0 = fe_vy(vp, 8) + st_h + fe_vh(vp, 6);
    int card_w = fe_vw(vp, 196);
    if (card_w < 168) card_w = 168;
    int ts = (vp.w >= 1400) ? 2 : 1;
    int row_h = (ts == 2) ? 40 : 28;
    int row_gap = (ts == 2) ? 6 : 5;
    int cut = (ts == 2) ? 7 : 5;

    static const uint8_t k_ally_acc[3][3] = {
        {  52, 174, 242 }, /* P2 blue */
        { 244, 174,  38 }, /* P3 amber */
        {  76, 208, 126 }  /* P4 green */
    };

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    for (int i = 0; i < cnt; i++) {
        const PszPartyMember *pm = &fe->party[i];
        int ry = y0 + i * (row_h + row_gap);
        int hp = pm->hp < 0 ? 0 : pm->hp;
        int mhp = pm->max_hp > 0 ? pm->max_hp : 1;
        if (hp > mhp) hp = mhp;
        int pct = (hp * 100) / mhp;
        int is_ko = (hp == 0 && pm->max_hp > 0);
        int is_away = (pm->flags != 0 && !is_ko);
        const char *nm = pm->name[0] ? pm->name : "ALLY";

        psz_fill_chamfer(ren, x0, ry, card_w, row_h, cut, 162, 198, 230, is_away ? 176 : 232);
        psz_draw_chamfer_border(ren, x0, ry, card_w, row_h, cut,
                                is_ko ? 196 : 48, is_ko ? 42 : 66, is_ko ? 52 : 94, 248);
        fe_fill_rect(ren, x0 + cut + 2, ry + 5, 5, row_h - 10,
                     k_ally_acc[i][0], k_ally_acc[i][1], k_ally_acc[i][2], is_away ? 150 : 255);

        int tx = x0 + cut + 11;
        int npx = (ts == 2) ? 14 : 12;
        int ty = ry + ((ts == 2) ? 4 : 3);
        psz_hd_draw_text(ren, tx, ty, npx,
                         is_ko ? 186 : (is_away ? 84 : 20),
                         is_ko ? 32  : (is_away ? 102 : 30),
                         is_ko ? 40  : (is_away ? 124 : 48), 255, nm);

        char val[24];
        if (is_ko) snprintf(val, sizeof(val), "KO");
        else if (is_away) snprintf(val, sizeof(val), "AWAY");
        else snprintf(val, sizeof(val), "%d/%d", hp, pm->max_hp);
        int vpx = (ts == 2) ? 12 : 11;
        int vw = psz_hd_text_width(vpx, val);
        psz_hd_draw_text(ren, x0 + card_w - vw - cut - 4, ry + ((ts == 2) ? 6 : 4), vpx,
                         is_ko ? 186 : (pct <= 25 ? 196 : 26),
                         is_ko ? 32  : (pct <= 25 ? 42  : 42),
                         is_ko ? 40  : (pct <= 25 ? 46  : 64), 255, val);

        int bx = x0 + cut + 11;
        int bw = card_w - cut * 2 - 16;
        int bh = (ts == 2) ? 8 : 6;
        int by = ry + row_h - bh - ((ts == 2) ? 5 : 4);
        uint8_t hr = (pct <= 25) ? 236 : (pct <= 50 ? 244 : 66);
        uint8_t hg = (pct <= 25) ? 68  : (pct <= 50 ? 186 : 216);
        uint8_t hb = (pct <= 25) ? 74  : (pct <= 50 ? 52  : 132);
        psz_draw_slanted_bar(ren, bx, by, bw, bh, pct, hr, hg, hb, is_away ? 165 : 255);
    }
}

/* Native PSZ-Style Target Info Card — unified Bottom-Left placement for Enemies, Items, Objects, and NPCs */
static void psz_draw_desktop_target_hud(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (!fe || fe->target_mode <= 0 || !fe->target_name[0]) return;
    int mode = fe->target_mode;
    int ts = (vp.w >= 1400) ? 2 : 1;

    int pad = fe_vw(vp, 14);
    int card_w = fe_vw(vp, 304);
    if (card_w < 236) card_w = 236;
    int has_desc = (mode != 1 && fe->target_desc[0] != '\0');
    int hdr_h = (ts == 2) ? 24 : 18;
    int body_h = (mode == 1)
                 ? ((ts == 2) ? 46 : 34)
                 : ((ts == 2) ? (has_desc ? 66 : 36) : (has_desc ? 50 : 28));
    int card_h = hdr_h + body_h;
    int x0 = vp.x + pad;
    int y0 = vp.y + vp.h - card_h - pad;
    int cut = (ts == 2) ? 8 : 6;

    const char *tag = "TARGET";
    const char *sub_pill = NULL;
    uint8_t pr = 244, pg = 152, pb = 24;
    uint8_t ptext_r = 20, ptext_g = 24, ptext_b = 36;
    char extra_pill[20];
    extra_pill[0] = '\0';

    if (mode == 1) {
        tag = "ENEMY";
        ptext_r = 252; ptext_g = 254; ptext_b = 255;
        if (fe->target_attr == 0)      { sub_pill = "NATIVE";  pr = 34;  pg = 148; pb = 74; }
        else if (fe->target_attr == 1) { sub_pill = "BEAST";   pr = 212; pg = 122; pb = 14; }
        else if (fe->target_attr == 2) { sub_pill = "MACHINE"; pr = 36;  pg = 126; pb = 198; }
        else if (fe->target_attr == 3) { sub_pill = "DARK";    pr = 138; pg = 58;  pb = 204; }
    } else if (mode == 3) {
        if (fe->target_attr == 4) {
            tag = "MESETA";
        } else {
            if (fe->target_attr == 0)      tag = "WEAPON";
            else if (fe->target_attr == 1) tag = "ARMOR";
            else if (fe->target_attr == 2) tag = "UNIT";
            else                           tag = "ITEM";
            if (fe->target_extra > 1) {
                snprintf(extra_pill, sizeof(extra_pill), "x%d", fe->target_extra);
                sub_pill = extra_pill;
            }
        }
    } else if (mode == 2) {
        tag = "OBJECT";
    } else if (mode == 4) {
        tag = "INTERACT";
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    psz_draw_glass_panel(ren, x0, y0, card_w, card_h, cut);
    psz_draw_diag_tab_hdr(ren, x0, y0, (card_w * 42) / 100, hdr_h, cut, 1, tag);

    if (sub_pill && sub_pill[0]) {
        int pw = psz_ui_text_width(sub_pill, 1) + 10;
        int px = x0 + card_w - pw - cut - 4;
        int py = y0 + 3;
        int ph = hdr_h - 6;
        psz_fill_chamfer(ren, px, py, pw, ph, 3, pr, pg, pb, 245);
        psz_ui_draw_text(ren, px + 5, py + (ph - 7) / 2, 1, ptext_r, ptext_g, ptext_b, 255, sub_pill);
    }

    psz_draw_psz_inner_box(ren, x0 + 6, y0 + hdr_h + 2, card_w - 12, body_h - 8);

    int nx = x0 + 14;
    int ny = y0 + hdr_h + ((ts == 2) ? 8 : 6);
    psz_ui_draw_text(ren, nx, ny, ts, 20, 30, 48, 255, fe->target_name);

    if (mode == 1) {
        int bx = x0 + 14;
        int bw = card_w - 28;
        int bh = (ts == 2) ? 8 : 6;
        int by = y0 + card_h - bh - ((ts == 2) ? 10 : 8);
        psz_draw_slanted_bar(ren, bx, by, bw, bh, 100, 226, 62, 70, 255);
        return;
    }

    if (has_desc) {
        int dy = ny + 7 * ts + ((ts == 2) ? 7 : 5);
        int max_chars = (card_w - 28) / 6;
        if (max_chars < 20) max_chars = 20;
        char l1[64], l2[64];
        const char *src = fe->target_desc;
        int len = (int)strlen(src);
        l1[0] = '\0'; l2[0] = '\0';
        if (len <= max_chars) {
            snprintf(l1, sizeof(l1), "%s", src);
        } else {
            int brk = max_chars;
            while (brk > 8 && src[brk] != ' ') brk--;
            if (brk <= 8) brk = max_chars;
            if (brk > 62) brk = 62;
            memcpy(l1, src, (size_t)brk);
            l1[brk] = '\0';
            const char *rest = src + brk;
            while (*rest == ' ') rest++;
            int rlen = (int)strlen(rest);
            if (rlen > max_chars) {
                int cut_i = max_chars - 3;
                if (cut_i < 1) cut_i = 1;
                if (cut_i > 58) cut_i = 58;
                memcpy(l2, rest, (size_t)cut_i);
                l2[cut_i] = '.'; l2[cut_i + 1] = '.'; l2[cut_i + 2] = '.'; l2[cut_i + 3] = '\0';
            } else {
                snprintf(l2, sizeof(l2), "%s", rest);
            }
        }
        psz_ui_draw_text(ren, nx, dy, 1, 46, 66, 94, 255, l1);
        if (l2[0]) {
            psz_ui_draw_text(ren, nx, dy + 11, 1, 46, 66, 94, 255, l2);
        }
    }
}

/* Adapted SELECT Map Overlay:
 * - In Single-Screen mode, replaces the compact corner radar cleanly when toggled ON
 * - Multi-room dungeons: connected PSO holographic room grid + live side-by-side Room Radar inset
 * - Single-zone areas (Dairon City / Boss Arena): 2.1x enlarged live Room Radar in a sleek PSO frame */
static void psz_draw_desktop_field_map(SDL_Renderer *ren, SDL_Rect area, const PszFieldMapState *fm,
                                       SDL_Texture *tex_eng1_alpha, int in_single_mode) {
    if (!fm || !fm->visible || area.w <= 0 || area.h <= 0) return;

    int pad = (area.w * 12) / 960;
    if (pad < 8) pad = 8;
    int hdr_h = (area.h * 26) / 544; if (hdr_h < 20) hdr_h = 20;
    int ftr_h = (area.h * 20) / 544; if (ftr_h < 16) ftr_h = 16;
    int ts = (area.h >= 480) ? 2 : 1;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    if (!fm->is_grid && in_single_mode && tex_eng1_alpha) {
        /* Single-zone (Dairon City / Boss Arena): centered enlarged live Room Radar */
        int rw = (area.w * 216) / 960;
        int rh = (rw * 96) / 98;
        int inner = (area.w * 10) / 960; if (inner < 6) inner = 6;
        int pw = rw + inner * 2;
        int ph = hdr_h + rh + ftr_h + inner * 2;
        int px = area.x + (area.w - pw) / 2;
        int py = area.y + (area.h - ph) / 2;

        fe_fill_rect(ren, px, py, pw, ph, 8, 22, 48, 178);
        fe_fill_rect(ren, px + 1, py + 1, pw - 2, hdr_h, 16, 44, 88, 205);
        fe_draw_rect(ren, px, py, pw, ph, 108, 208, 255, 220);
        fe_fill_rect(ren, px + 1, py + 1, pw - 2, 2, 132, 226, 255, 220);

        psz_ui_draw_text(ren, px + 8, py + (hdr_h - 7) / 2, 1, 228, 246, 255, 250, "ZONE RADAR");
        psz_ui_draw_text(ren, px + pw - 16, py + (hdr_h - 7) / 2, 1, 255, 224, 112, 245, "N");

        SDL_Rect src_rad = { 128, 96, 98, 96 };
        SDL_Rect dst_rad = { px + inner, py + hdr_h + inner, rw, rh };
        SDL_RenderCopy(ren, tex_eng1_alpha, &src_rad, &dst_rad);

        const char *hint = "SELECT: COMPACT";
        int hw = psz_ui_text_width(hint, 1);
        psz_ui_draw_text(ren, px + pw - hw - 8, py + ph - ftr_h + (ftr_h - 7) / 2, 1,
                         178, 224, 255, 235, hint);
        return;
    }

    /* Multi-room dungeon grid (with live side-by-side Room Radar inset in Single-Screen mode) */
    int cols = fm->is_grid ? (fm->max_col - fm->min_col + 1) : 1;
    int rows = fm->is_grid ? (fm->max_row - fm->min_row + 1) : 1;
    if (cols < 1) cols = 1;
    if (rows < 1) rows = 1;

    int show_radar = (in_single_mode && tex_eng1_alpha != NULL);
    int rad_w = show_radar ? ((area.w * 154) / 960) : 0;
    int rad_h = show_radar ? ((rad_w * 96) / 98) : 0;
    int pad_x = (area.w * 14) / 960; if (pad_x < 8) pad_x = 8;
    int div_gap = show_radar ? pad_x : 0;

    int max_gw = (area.w * (show_radar ? 42 : 52)) / 100;
    int max_gh = (area.h * 56) / 100;
    int cell = (area.h * 38) / 544; if (cell < 18) cell = 18;
    int gap  = (cell * 28) / 100;   if (gap < 5) gap = 5;
    while (cell > 14) {
        int gw = cols * cell + (cols - 1) * gap;
        int gh = rows * cell + (rows - 1) * gap;
        if (gw <= max_gw && gh <= max_gh) break;
        cell -= 2;
        gap = (cell * 28) / 100; if (gap < 4) gap = 4;
    }

    int grid_w = cols * cell + (cols - 1) * gap;
    int grid_h = rows * cell + (rows - 1) * gap;
    int content_h = (grid_h > rad_h) ? grid_h : rad_h;
    int min_gw = (area.w * 156) / 960; if (min_gw < 120) min_gw = 120;
    int pane_gw = (grid_w > min_gw) ? grid_w : min_gw;
    int pw = pad_x + pane_gw + (show_radar ? (div_gap + rad_w) : 0) + pad_x;
    int ph = hdr_h + pad_x + content_h + pad_x + ftr_h;

    /* Open SELECT Area Map cleanly centered on screen */
    int px = area.x + (area.w - pw) / 2;
    int py = area.y + (area.h - ph) / 2;
    int gx0 = px + pad_x + (pane_gw - grid_w) / 2;
    int gy0 = py + hdr_h + pad_x + (content_h - grid_h) / 2;

    fe_fill_rect(ren, px, py, pw, ph, 8, 20, 44, 172);
    fe_fill_rect(ren, px + 1, py + 1, pw - 2, hdr_h, 16, 42, 84, 202);
    fe_draw_rect(ren, px, py, pw, ph, 108, 208, 255, 215);
    fe_fill_rect(ren, px + 1, py + 1, pw - 2, 2, 132, 226, 255, 220);

    char hdr_buf[48];
    if (fm->is_grid) snprintf(hdr_buf, sizeof(hdr_buf), "AREA MAP (%d)", fm->room_count);
    else             snprintf(hdr_buf, sizeof(hdr_buf), "ZONE MAP");
    psz_ui_draw_text(ren, px + 8, py + (hdr_h - 7 * (ts > 1 ? 1 : 1)) / 2, 1, 228, 246, 255, 250, hdr_buf);

    /* Legend & SELECT hint in footer */
    int fy = py + ph - ftr_h + (ftr_h - 7) / 2;
    int lx = px + 8;
    fe_fill_rect(ren, lx, fy + 1, 5, 5, 72, 245, 168, 235);
    psz_ui_draw_text(ren, lx + 7, fy, 1, 178, 224, 255, 220, "OPEN");
    lx += 38;
    fe_fill_rect(ren, lx, fy + 1, 5, 5, 255, 76, 92, 240);
    psz_ui_draw_text(ren, lx + 7, fy, 1, 178, 224, 255, 220, "LOCK");
    lx += 38;
    fe_fill_rect(ren, lx, fy + 1, 5, 5, 255, 210, 76, 240);
    psz_ui_draw_text(ren, lx + 7, fy, 1, 178, 224, 255, 220, "KEY");

    const char *hint = "SELECT: COMPACT";
    int hw = psz_ui_text_width(hint, 1);
    if (px + pw - hw - 8 > lx + 30) {
        psz_ui_draw_text(ren, px + pw - hw - 8, fy, 1, 178, 224, 255, 235, hint);
    }

    /* Draw corridor connectors & rooms */
    static const uint8_t kPartyCol[4][3] = {
        { 255, 255, 255 }, { 255, 120, 184 }, { 255, 228, 94 }, { 92, 255, 141 }
    };
    int dw = (cell * 30) / 100; if (dw < 4) dw = 4;
    int bridge = gap + 2;

    for (int ri = 0; ri < fm->room_count && ri < PSZ_MAP_MAX_ROOMS; ri++) {
        const PszMapRoom *rm = &fm->rooms[ri];
        int rx = gx0 + (rm->col - fm->min_col) * (cell + gap);
        int ry = gy0 + (rm->row - fm->min_row) * (cell + gap);
        int is_cur = (rm->flags & PSZ_MAP_FLAG_CURRENT) != 0;

        /* Corridor bridges spanning the full gap cleanly */
        for (int d = 0; d < 4; d++) {
            uint8_t ds = (rm->doors >> (d * 2)) & 3u;
            if (ds == PSZ_MAP_DOOR_NONE) continue;
            uint8_t cr = 72, cg = 245, cb = 168;
            if (ds == PSZ_MAP_DOOR_LOCKED)   { cr = 255; cg = 76;  cb = 92; }
            else if (ds == PSZ_MAP_DOOR_KEY) { cr = 255; cg = 210; cb = 76; }
            int bhalf = (bridge / 2) + 1;
            if (d == 0)      fe_fill_rect(ren, rx + (cell - dw) / 2, ry - bhalf, dw, bhalf + 1, cr, cg, cb, 235);
            else if (d == 1) fe_fill_rect(ren, rx + cell - 1, ry + (cell - dw) / 2, bhalf + 1, dw, cr, cg, cb, 235);
            else if (d == 2) fe_fill_rect(ren, rx + (cell - dw) / 2, ry + cell - 1, dw, bhalf + 1, cr, cg, cb, 235);
            else             fe_fill_rect(ren, rx - bhalf, ry + (cell - dw) / 2, bhalf + 1, dw, cr, cg, cb, 235);
        }

        if (is_cur) {
            fe_fill_rect(ren, rx, ry, cell, cell, 56, 178, 255, 205);
            fe_draw_rect(ren, rx, ry, cell, cell, 240, 252, 255, 250);
            if (cell >= 16) fe_draw_rect(ren, rx + 1, ry + 1, cell - 2, cell - 2, 160, 236, 255, 230);
        } else {
            fe_fill_rect(ren, rx, ry, cell, cell, 26, 94, 168, 152);
            fe_draw_rect(ren, rx, ry, cell, cell, 114, 208, 255, 215);
        }

        int mk = (cell * 26) / 100; if (mk < 4) mk = 4;
        if (rm->flags & PSZ_MAP_FLAG_WARP_NEXT) {
            fe_fill_rect(ren, rx + cell - mk - 3, ry + 3, mk, mk, 255, 186, 66, 245);
        }
        if (rm->flags & PSZ_MAP_FLAG_WARP_BACK) {
            fe_draw_rect(ren, rx + 3, ry + 3, mk, mk, 88, 255, 178, 240);
        }
        if (rm->flags & (PSZ_MAP_FLAG_ARROW_BOSS | PSZ_MAP_FLAG_ARROW_EXIT)) {
            uint8_t cr = (rm->flags & PSZ_MAP_FLAG_ARROW_BOSS) ? 255 : 96;
            uint8_t cg = (rm->flags & PSZ_MAP_FLAG_ARROW_BOSS) ? 118 : 242;
            uint8_t cb = (rm->flags & PSZ_MAP_FLAG_ARROW_BOSS) ? 56  : 255;
            int aw = mk + 2;
            if (rm->arrow_dir == 0)      fe_fill_rect(ren, rx + (cell - aw) / 2, ry + 2, aw, 4, cr, cg, cb, 250);
            else if (rm->arrow_dir == 1) fe_fill_rect(ren, rx + cell - 6, ry + (cell - aw) / 2, 4, aw, cr, cg, cb, 250);
            else if (rm->arrow_dir == 2) fe_fill_rect(ren, rx + (cell - aw) / 2, ry + cell - 6, aw, 4, cr, cg, cb, 250);
            else                         fe_fill_rect(ren, rx + 2, ry + (cell - aw) / 2, 4, aw, cr, cg, cb, 250);
        }
        if (rm->flags & PSZ_MAP_FLAG_STATE_HEAL) {
            fe_fill_rect(ren, rx + 3, ry + cell - mk - 2, mk, mk, 96, 255, 148, 245);
        }

        int dot = (cell * 20) / 100; if (dot < 4) dot = 4;
        if (is_cur) {
            int cx = rx + cell / 2, cy = ry + cell / 2;
            double rad = (double)(fm->player_yaw & 0xffff) * (6.28318530718 / 65536.0);
            double sx = sin(rad), sy = -cos(rad);
            /* Directional player heading pointer (nose + core) */
            int tipx = cx + (int)(sx * (double)(dot + 4));
            int tipy = cy + (int)(sy * (double)(dot + 4));
            int midx = cx + (int)(sx * (double)(dot));
            int midy = cy + (int)(sy * (double)(dot));
            fe_fill_rect(ren, cx - dot / 2, cy - dot / 2, dot, dot, 255, 255, 255, 255);
            fe_fill_rect(ren, midx - 2, midy - 2, 4, 4, 255, 234, 96, 255);
            fe_fill_rect(ren, tipx - 1, tipy - 1, 3, 3, 255, 210, 64, 255);
        }
        int pslot = 0;
        for (int p = 1; p < 4; p++) {
            if (!(rm->party_mask & (1u << p))) continue;
            fe_fill_rect(ren, rx + 4 + pslot * (dot + 2), ry + cell - dot - 3, dot, dot,
                         kPartyCol[p][0], kPartyCol[p][1], kPartyCol[p][2], 250);
            pslot++;
        }
    }

    /* Side-by-side live Room Radar inset inside the unified SELECT Map Overlay */
    if (show_radar) {
        int rx0 = px + pad_x + pane_gw + div_gap;
        int ry0 = py + hdr_h + pad_x + (content_h - rad_h) / 2;
        fe_fill_rect(ren, rx0 - div_gap / 2, py + hdr_h + 6, 1, content_h + pad_x * 2 - 12, 92, 178, 232, 140);
        SDL_Rect src_rad = { 128, 96, 98, 96 };
        SDL_Rect dst_rad = { rx0, ry0, rad_w, rad_h };
        SDL_RenderCopy(ren, tex_eng1_alpha, &src_rad, &dst_rad);
        psz_ui_draw_text(ren, rx0 + rad_w - 10, ry0 + 2, 1, 255, 224, 112, 245, "N");
    }
}

/* Native psz-godot ShopColumns Glass UI for Desktop (GS == 8, matching tools/shop-3d/item):
 *   - view_mode == 1 or 2: Translucent icy-blue glass LIST panel (far-left) + DETAIL card (middle)
 *     with slanted #2a3448/#1e2838 headers, orange-gold #f0a020->#f8c840 highlights, live stats/deltas,
 *     currency footer, clerk SpeechBubble, and Yes/No confirm modal — keeping Shopkeeper unobstructed on right!
 *   - view_mode == 0 (Guild Counter, Password Machine, Title Collector): Fallback slanted header + hint bar. */
static void psz_draw_shop_glass_panel(SDL_Renderer *ren, int x, int y, int w, int h) {
    fe_fill_rect(ren, x, y, w, h, 168, 204, 232, 198);
    for (int sy = y + 2; sy < y + h; sy += 4) {
        fe_fill_rect(ren, x, sy, w, 2, 120, 160, 200, 22);
    }
    fe_draw_rect(ren, x, y, w, h, 122, 160, 192, 235);
}

static void psz_draw_shop_slanted_hdr(SDL_Renderer *ren, int x, int y, int w, int h, int sc,
                                      const char *title, const char *badge) {
    fe_fill_rect(ren, x, y, w, h, 42, 52, 72, 255);
    int sx = x + (w * 74) / 100;
    fe_fill_rect(ren, sx, y, w - (w * 74) / 100, h, 30, 40, 56, 255);
    fe_fill_rect(ren, x, y + h - 2, w, 2, 20, 28, 42, 255);
    int tsc = (h >= 7 * (sc + 1) + 10) ? (sc + 1) : sc;
    if (tsc < 1) tsc = 1;
    psz_ui_draw_text(ren, x + 8 * sc, y + (h - 7 * tsc) / 2, tsc, 255, 255, 255, 255, title);
    if (badge && badge[0]) {
        int bsc = (h >= 7 * sc + 12) ? sc : 1;
        int bw = psz_ui_text_width(badge, bsc) + 10 * bsc;
        int bh = (h >= 7 * bsc + 10) ? (h - 8 * bsc) : (h - 6);
        if (bh < 7 * bsc + 4) bh = 7 * bsc + 4;
        int bx = x + w - bw - 6 * sc;
        int by = y + (h - bh) / 2;
        fe_fill_rect(ren, bx, by, bw, bh, 22, 38, 62, 225);
        fe_draw_rect(ren, bx, by, bw, bh, 118, 156, 190, 215);
        psz_ui_draw_text(ren, bx + 5 * bsc, by + (bh - 7 * bsc) / 2, bsc, 218, 236, 252, 255, badge);
    }
}

static void psz_draw_shop_pill(SDL_Renderer *ren, int x, int y, int w, int h, int sc,
                               int sel, int dim, const char *left, const char *right, int right_pd) {
    if (sel) {
        fe_fill_rect(ren, x, y, w, h, 240, 164, 34, 246);
        fe_fill_rect(ren, x + w / 2, y, w - w / 2, h, 248, 198, 62, 246);
        fe_draw_rect(ren, x, y, w, h, 208, 128, 16, 255);
        fe_draw_rect(ren, x + 1, y + 1, w - 2, h - 2, 208, 128, 16, 255);
    } else {
        fe_fill_rect(ren, x, y, w, h, 255, 255, 255, dim ? 150 : 220);
        fe_draw_rect(ren, x, y, w, h, 138, 168, 200, dim ? 160 : 225);
    }
    int ty = y + (h - 7 * sc) / 2;
    uint8_t ta = dim ? 140 : 255;
    int px = 7 * sc;
    if (left && left[0]) {
        char clipped[40];
        int rw_pad = (right && right[0]) ? (psz_ui_text_width(right, sc) + px * 3) : (px * 2);
        int max_ch = (w - rw_pad) / (6 * sc);
        if (max_ch < 4) max_ch = 4;
        if (max_ch > 39) max_ch = 39;
        snprintf(clipped, (size_t)max_ch + 1, "%s", left);
        psz_ui_draw_text(ren, x + px, ty, sc, 26, 26, 42, ta, clipped);
    }
    if (right && right[0]) {
        int rw = psz_ui_text_width(right, sc);
        if (sel) psz_ui_draw_text(ren, x + w - rw - px, ty, sc, 61, 36, 0, ta, right);
        else if (right_pd) psz_ui_draw_text(ren, x + w - rw - px, ty, sc, 119, 51, 187, ta, right);
        else psz_ui_draw_text(ren, x + w - rw - px, ty, sc, 136, 102, 0, ta, right);
    }
}

static void psz_draw_shop_wrapped(SDL_Renderer *ren, int x, int y, int max_w, int max_lines, int sc,
                                  uint8_t r, uint8_t g, uint8_t b, const char *text) {
    if (!text || !text[0] || max_w < 24) return;
    int max_ch = max_w / (6 * sc);
    if (max_ch < 6) max_ch = 6;
    int lh = 10 * sc + 1;
    const char *p = text;
    int line = 0;
    while (*p && line < max_lines) {
        while (*p == ' ') p++;
        if (!*p) break;
        int len = 0, last_sp = -1;
        while (p[len] && p[len] != '\n' && len < max_ch) {
            if (p[len] == ' ') last_sp = len;
            len++;
        }
        if (p[len] && p[len] != '\n' && last_sp > 0) len = last_sp;
        char buf[96];
        int cpy = (len < (int)sizeof(buf) - 1) ? len : (int)sizeof(buf) - 1;
        memcpy(buf, p, (size_t)cpy);
        buf[cpy] = '\0';
        psz_ui_draw_text(ren, x, y + line * lh, sc, r, g, b, 255, buf);
        p += len;
        if (*p == '\n') p++;
        line++;
    }
}

static void psz_draw_desktop_shop_chrome(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                         int plat, int confirm_south, const PszFrontendUiState *fe,
                                         const PszShopUiState *sh) {
    if (!fe || vp.w <= 0 || vp.h <= 0) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;

    /* Native transition frame (Root <-> List or exiting shop): keep 3D backdrop clean, ZERO DS flash! */
    if (sh && sh->active && sh->view_mode == 3) return;

    /* Native psz-godot ShopColumns Glass UI (view_mode == 1 Root Menu or view_mode == 2 List + Detail)
     * #71: Scale font & row heights proportionally with viewport height so 1080p/1440p/4K/ultrawide stay crisp! */
    if (sh && sh->active && sh->view_mode > 0) {
        int sc = (vp.h >= 1200 && vp.w >= 2100) ? 3 : ((vp.h >= 680 && vp.w >= 1100) ? 2 : 1);
        int lx = vp.x + (vp.w * 18) / 960;
        int ly = vp.y + (vp.h * 24) / 544;
        int lw = (vp.w * 320) / 960;
        int lh = (sh->view_mode == 1) ? ((vp.h * 300) / 544) : ((vp.h * 496) / 544);
        int hdr_h = (vp.h * 34) / 544;
        if (hdr_h < 7 * sc + 14) hdr_h = 7 * sc + 14;
        int hint_h = (vp.h * 30) / 544;
        if (hint_h < 7 * sc + 12) hint_h = 7 * sc + 12;
        int is_pd = (sh->currency_type == 1);
        char bag_b[24] = "";
        if (sh->bag_cap > 0) snprintf(bag_b, sizeof(bag_b), "BAG %d/%d", sh->bag_used, sh->bag_cap);
        char wal_v[32];
        if (is_pd) snprintf(wal_v, sizeof(wal_v), "%d PD", sh->photon_drops);
        else snprintf(wal_v, sizeof(wal_v), "%d M", sh->meseta);

        /* Left Glass Panel (Root Menu or Item List) */
        psz_draw_shop_glass_panel(ren, lx, ly, lw, lh);
        psz_draw_shop_slanted_hdr(ren, lx, ly, lw, hdr_h, sc, sh->title[0] ? sh->title : "SHOP", bag_b);

        int pad = 6 * sc + 2;
        int cy = ly + hdr_h + pad;
        int footer_h = 7 * sc + 14;
        int footer_y = ly + lh - hint_h - footer_h;

        if (sh->view_mode == 1) {
            int rh = 7 * sc + 16;
            int gap = 4 * sc + 2;
            for (int i = 0; i < sh->root_count && i < PSZ_SHOP_MAX_ROOT; i++) {
                psz_draw_shop_pill(ren, lx + pad, cy, lw - pad * 2, rh, sc,
                                   i == sh->root_cursor, 0, sh->root_labels[i],
                                   i == sh->root_cursor ? ">" : "", 0);
                cy += rh + gap;
            }
        } else {
            /* Category Tabs */
            if (sh->tab_count > 1) {
                int tab_h = 7 * sc + 12;
                int tab_gap = 3 * sc;
                int tw = (lw - pad * 2 - (sh->tab_count - 1) * tab_gap) / sh->tab_count;
                int tab_sc = sc;
                for (int t = 0; t < sh->tab_count && t < PSZ_SHOP_MAX_TABS; t++) {
                    if (psz_ui_text_width(sh->tab_labels[t], tab_sc) + 6 > tw && tab_sc > 1) tab_sc--;
                }
                for (int t = 0; t < sh->tab_count && t < PSZ_SHOP_MAX_TABS; t++) {
                    int tx = lx + pad + t * (tw + tab_gap);
                    int act = (t == sh->active_tab);
                    if (act) {
                        fe_fill_rect(ren, tx, cy, tw, tab_h, 244, 180, 44, 245);
                        fe_draw_rect(ren, tx, cy, tw, tab_h, 208, 128, 16, 255);
                    } else {
                        fe_fill_rect(ren, tx, cy, tw, tab_h, 255, 255, 255, 195);
                        fe_draw_rect(ren, tx, cy, tw, tab_h, 138, 168, 200, 215);
                    }
                    int tlw = psz_ui_text_width(sh->tab_labels[t], tab_sc);
                    psz_ui_draw_text(ren, tx + (tw - tlw) / 2, cy + (tab_h - 7 * tab_sc) / 2,
                                     tab_sc, 26, 26, 42, 255, sh->tab_labels[t]);
                }
                cy += tab_h + 4 * sc;
            }

            /* Scrollable PillRow Item List */
            int avail_h = footer_y - cy - 4 * sc;
            int row_h = 7 * sc + 14, gap = 3 * sc + 1;
            int vis = avail_h / (row_h + gap);
            if (vis < 3) vis = 3;
            int rel_sel = sh->sel - sh->row_base;
            int win_start = 0;
            if (sh->row_count > vis) {
                win_start = rel_sel - vis / 2;
                if (win_start < 0) win_start = 0;
                if (win_start + vis > sh->row_count) win_start = sh->row_count - vis;
            }
            if (sh->row_count == 0) {
                psz_draw_shop_pill(ren, lx + pad, cy, lw - pad * 2, row_h, sc, 0, 1, "No items", "", 0);
            } else {
                for (int r = 0; r < vis && (win_start + r) < sh->row_count; r++) {
                    const PszShopItemRow *it = &sh->items[win_start + r];
                    int abs_i = sh->row_base + win_start + r;
                    char left[40], right[20] = "";
                    if (it->equipped) snprintf(left, sizeof(left), "[E] %s", it->name);
                    else snprintf(left, sizeof(left), "%s", it->name);
                    if (it->price > 0) snprintf(right, sizeof(right), is_pd ? "%d PD" : "%d M", it->price);
                    else if (it->qty > 0) snprintf(right, sizeof(right), "x%d", it->qty);
                    psz_draw_shop_pill(ren, lx + pad, cy + r * (row_h + gap), lw - pad * 2, row_h, sc,
                                       abs_i == sh->sel, !it->affordable, left, right, is_pd);
                }
            }
        }

        /* Divider + Wallet Footer */
        fe_fill_rect(ren, lx + pad, footer_y - 2, lw - pad * 2, 1, 108, 146, 180, 220);
        {
            int fy_txt = footer_y + (footer_h - 7 * sc) / 2;
            psz_ui_draw_text(ren, lx + pad + 2, fy_txt, sc, 42, 52, 72, 255,
                             is_pd ? "Photon Drops:" : "Your Meseta:");
            int wvw = psz_ui_text_width(wal_v, sc);
            if (is_pd) psz_ui_draw_text(ren, lx + lw - pad - wvw - 2, fy_txt, sc, 119, 51, 187, 255, wal_v);
            else       psz_ui_draw_text(ren, lx + lw - pad - wvw - 2, fy_txt, sc, 122, 88, 0, 255, wal_v);
        }

        /* Rounded Hint Bar */
        {
            int hy = ly + lh - hint_h;
            int hsc = (lw >= 360 * sc) ? sc : (sc > 1 ? sc - 1 : 1);
            int ic_sz = (hint_h >= 24) ? (hint_h - 8) : 13;
            if (ic_sz > 28) ic_sz = 28;
            fe_fill_rect(ren, lx + 1, hy, lw - 2, hint_h - 1, 255, 255, 255, 196);
            fe_fill_rect(ren, lx + 1, hy, lw - 2, 1, 138, 168, 200, 225);
            int fx = lx + pad, iy = hy + (hint_h - ic_sz) / 2, tyh = hy + (hint_h - 7 * hsc) / 2;
            psz_draw_prompt_icon(ren, prompts, plat, ok_ic, fx, iy, ic_sz);
            fx += ic_sz + 4 * hsc;
            const char *albl = (sh->view_mode == 2 && sh->action_label[0]) ? sh->action_label : "SELECT";
            psz_ui_draw_text(ren, fx, tyh, hsc, 26, 36, 56, 255, albl);
            fx += psz_ui_text_width(albl, hsc) + 10 * hsc;
            psz_draw_prompt_icon(ren, prompts, plat, back_ic, fx, iy, ic_sz);
            fx += ic_sz + 4 * hsc;
            psz_ui_draw_text(ren, fx, tyh, hsc, 26, 36, 56, 255, "BACK");
            if (sh->view_mode == 2 && sh->tab_count > 1) {
                const char *tl = "L/R:TABS";
                int tlw = psz_ui_text_width(tl, hsc);
                psz_ui_draw_text(ren, lx + lw - tlw - pad, tyh, hsc, 48, 72, 104, 255, tl);
            }
        }

        /* Middle Glass Panel: DETAIL CARD (view_mode == 2) */
        if (sh->view_mode == 2 && sh->item_count > 0 && sh->sel_name[0]) {
            int dx = lx + lw + (vp.w * 12) / 960;
            int dw = (vp.w * 264) / 960;
            int dh = (vp.h * 392) / 544;
            int btn_h = 7 * sc + 14;
            psz_draw_shop_glass_panel(ren, dx, ly, dw, dh);
            psz_draw_shop_slanted_hdr(ren, dx, ly, dw, hdr_h, sc, "DETAIL", "");

            int cx = dx + pad, cy0 = ly + hdr_h + pad, cw = dw - pad * 2;
            int ch = dh - hdr_h - btn_h - pad * 3;
            fe_fill_rect(ren, cx, cy0, cw, ch, 255, 255, 255, 236);
            fe_draw_rect(ren, cx, cy0, cw, ch, 150, 178, 204, 235);

            int iy = cy0 + pad;
            int line_step = 10 * sc + 2;
            psz_ui_draw_text(ren, cx + pad, iy, sc, 26, 26, 42, 255, sh->sel_name);
            iy += line_step;
            psz_ui_draw_text(ren, cx + pad, iy, sc, 70, 90, 112, 255, sh->sel_subtitle);
            iy += line_step;
            fe_fill_rect(ren, cx + pad, iy, cw - pad * 2, 1, 140, 168, 196, 200);
            iy += 5 * sc;

            for (int s = 0; s < sh->stat_count && s < PSZ_SHOP_MAX_STATS; s++) {
                const PszShopStatRow *sr = &sh->stats[s];
                psz_ui_draw_text(ren, cx + pad, iy, sc, 68, 88, 108, 255, sr->label);
                int vw = psz_ui_text_width(sr->value, sc);
                if (sr->delta > 0)      psz_ui_draw_text(ren, cx + cw - pad - vw, iy, sc, 22, 122, 56, 255, sr->value);
                else if (sr->delta < 0) psz_ui_draw_text(ren, cx + cw - pad - vw, iy, sc, 196, 36, 36, 255, sr->value);
                else                    psz_ui_draw_text(ren, cx + cw - pad - vw, iy, sc, 26, 26, 42, 255, sr->value);
                iy += line_step;
            }
            fe_fill_rect(ren, cx + pad, iy + 2, cw - pad * 2, 1, 140, 168, 196, 200);
            iy += 6 * sc;
            psz_draw_shop_wrapped(ren, cx + pad, iy, cw - pad * 2, 5, sc, 38, 52, 68,
                                  sh->sel_desc[0] ? sh->sel_desc : "No description.");

            /* Pinned Orange ActionButton */
            char btxt[40];
            if (sh->sel_price > 0) snprintf(btxt, sizeof(btxt), "%s - %d %s",
                                            sh->action_label[0] ? sh->action_label : "Buy",
                                            sh->sel_price, is_pd ? "PD" : "M");
            else snprintf(btxt, sizeof(btxt), "%s", sh->action_label[0] ? sh->action_label : "Select");
            int by = ly + dh - btn_h - pad;
            psz_draw_shop_pill(ren, dx + pad, by, dw - pad * 2, btn_h, sc, sh->sel_can_act, !sh->sel_can_act, btxt, "", 0);
        }

        /* Clerk SpeechBubble (Root Menu greeting, bottom-right) */
        if (sh->view_mode == 1 && !sh->dialog_active && sh->dialog_text[0]) {
            int bx = vp.x + (vp.w * 560) / 960;
            int bw = (vp.w * 378) / 960;
            int bh = (vp.h * 92) / 544;
            int by = vp.y + vp.h - bh - (vp.h * 22) / 544;
            fe_fill_rect(ren, bx, by, bw, bh, 248, 252, 255, 240);
            fe_draw_rect(ren, bx, by, bw, bh, 42, 52, 72, 255);
            fe_draw_rect(ren, bx + 1, by + 1, bw - 2, bh - 2, 42, 52, 72, 255);
            psz_ui_draw_text(ren, bx + pad, by + pad, sc, 42, 52, 72, 255, sh->title);
            psz_draw_shop_wrapped(ren, bx + pad, by + pad + 10 * sc + 2, bw - pad * 2, 4, sc, 26, 26, 42, sh->dialog_text);
        }

        /* Confirm / Info Modal (over left columns, keeps Shopkeeper unobstructed!) */
        if (sh->dialog_active > 0) {
            int mw = (vp.w * 340) / 960;
            int mh = (vp.h * 170) / 544;
            int mhdr = 7 * sc + 14;
            int btn_h = 7 * sc + 14;
            int mx = lx + ((vp.w * 596) / 960 - mw) / 2;
            int my = ly + (lh - mh) / 2;
            fe_fill_rect(ren, lx, ly, (vp.w * 596) / 960, (vp.h * 496) / 544, 14, 24, 42, 96);
            psz_draw_shop_glass_panel(ren, mx, my, mw, mh);
            psz_draw_shop_slanted_hdr(ren, mx, my, mw, mhdr, sc, sh->title[0] ? sh->title : "CONFIRM", "");
            fe_fill_rect(ren, mx + pad, my + mhdr + pad, mw - pad * 2, mh - mhdr - btn_h - pad * 3, 255, 255, 255, 232);
            fe_draw_rect(ren, mx + pad, my + mhdr + pad, mw - pad * 2, mh - mhdr - btn_h - pad * 3, 150, 178, 204, 230);
            psz_draw_shop_wrapped(ren, mx + pad * 2, my + mhdr + pad * 2, mw - pad * 4, 4, sc, 26, 26, 42,
                                  sh->dialog_text[0] ? sh->dialog_text : "Confirm?");
            int by = my + mh - btn_h - pad;
            if (sh->dialog_active == 2) {
                int bw = (mw - pad * 3) / 2;
                psz_draw_shop_pill(ren, mx + pad, by, bw, btn_h, sc, sh->dialog_cursor == 0, 0, "Yes", "", 0);
                psz_draw_shop_pill(ren, mx + pad * 2 + bw, by, bw, btn_h, sc, sh->dialog_cursor == 1, 0, "No", "", 0);
            } else {
                psz_draw_shop_pill(ren, mx + pad, by, mw - pad * 2, btn_h, sc, 1, 0, "OK", "", 0);
            }
        }
        return;
    }

    /* Fallback Chrome (view_mode == 0: Guild Counter, Password Machine, Title Collector) */
    int lx = vp.x + (vp.w * 16) / 960;
    int lw = (vp.w * 560) / 960;
    int ty = vp.y + (vp.h * 14) / 544;
    int th = (vp.h * 36) / 544;
    if (th < 24) th = 24;

    fe_fill_rect(ren, lx, ty, lw, th, 42, 52, 72, 255);
    int slant_x = lx + (lw * 80) / 100;
    fe_fill_rect(ren, slant_x, ty, lw - (lw * 80) / 100, th, 30, 40, 56, 255);
    fe_fill_rect(ren, lx, ty, lw, 2, 94, 128, 166, 200);
    fe_fill_rect(ren, lx, ty + th - 2, lw, 2, 20, 28, 42, 255);

    int tsc = (vp.h >= 620) ? 2 : 1;
    const char *title = psz_facility_title(fe->page_id);
    psz_ui_draw_text(ren, lx + 12, ty + (th - 7 * tsc) / 2, tsc, 255, 255, 255, 255, title);

    int rx = lx + lw - 8;
    if (fe->play_meseta >= 0) {
        char mbuf[32];
        snprintf(mbuf, sizeof(mbuf), "%d M", fe->play_meseta);
        int mw = psz_ui_text_width(mbuf, 1) + 14;
        int mh = th - 10;
        if (mh < 14) mh = 14;
        rx -= mw;
        fe_fill_rect(ren, rx, ty + (th - mh) / 2, mw, mh, 240, 246, 252, 238);
        fe_draw_rect(ren, rx, ty + (th - mh) / 2, mw, mh, 138, 168, 200, 220);
        psz_ui_draw_text(ren, rx + 7, ty + (th - 7) / 2, 1, 26, 26, 42, 255, mbuf);
        rx -= 6;
    }
    if (fe->sub_cursor > 0) {
        char bbuf[24];
        snprintf(bbuf, sizeof(bbuf), "BAG %d/%d", fe->item_count, fe->sub_cursor);
        int bw = psz_ui_text_width(bbuf, 1) + 12;
        int mh = th - 10;
        if (mh < 14) mh = 14;
        rx -= bw;
        fe_fill_rect(ren, rx, ty + (th - mh) / 2, bw, mh, 26, 46, 74, 225);
        fe_draw_rect(ren, rx, ty + (th - mh) / 2, bw, mh, 122, 160, 192, 200);
        psz_ui_draw_text(ren, rx + 6, ty + (th - 7) / 2, 1, 214, 234, 252, 250, bbuf);
    }

    int hy = vp.y + (vp.h * 496) / 544;
    int hh = (vp.h * 34) / 544;
    if (hh < 22) hh = 22;
    fe_fill_rect(ren, lx, hy, lw, hh, 240, 247, 253, 218);
    fe_draw_rect(ren, lx, hy, lw, hh, 138, 168, 200, 235);

    int ic_sz = (hh >= 30) ? 18 : 14;
    int fx = lx + 14;
    int iy = hy + (hh - ic_sz) / 2;
    int ty_h = hy + (hh - 7) / 2;
    struct { int ic; const char *lbl; } hints[4] = {
        { ok_ic,        "SELECT" },
        { back_ic,      "BACK" },
        { PSZ_PROMPT_L, "PREV TAB" },
        { PSZ_PROMPT_R, "NEXT TAB" }
    };
    for (int i = 0; i < 4; i++) {
        psz_draw_prompt_icon(ren, prompts, plat, hints[i].ic, fx, iy, ic_sz);
        fx += ic_sz + 5;
        psz_ui_draw_text(ren, fx, ty_h, 1, 26, 36, 56, 255, hints[i].lbl);
        fx += psz_ui_text_width(hints[i].lbl, 1) + 18;
    }
}

/* Custom Desktop Single-Screen Options Menu (GS 10 / Title -> Select File -> Options) */
static void psz_draw_desktop_options(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                     int plat, int confirm_south, int live_menu_walk, int cursor,
                                     int screen_mode, int aspect_mode, int ctrl_style,
                                     int res_scale, int fps_mode, int show_fps, int gpu_backend,
                                     int font_mode, int skip_intro, int cam_auto_follow,
                                     int cam_rstick_sens, const char *gpu_tag) {
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    int tsc = (vp.h >= 1200) ? 3 : ((vp.h >= 620) ? 2 : 1);
    int margin = (vp.w >= 900) ? ((vp.w * 26) / 960) : 14;
    int card_w = (vp.w * 64) / 100;
    if (card_w < 430) card_w = 430;
    if (card_w > vp.w - margin * 2) card_w = vp.w - margin * 2;
    int card_x = vp.x + margin;
    int card_y = vp.y + margin;
    int card_h = vp.h - margin * 2 - fe_vh(vp, 46);
    if (card_h < 340) card_h = 340;
    int cut = (tsc >= 2) ? 10 : 7;
    int rib_h = 7 * tsc + ((tsc >= 2) ? 16 : 12);
    psz_draw_glass_panel(ren, card_x, card_y, card_w, card_h, cut);
    psz_draw_diag_tab_hdr(ren, card_x, card_y, (card_w * 70) / 100, rib_h, cut, tsc, "PORT OPTIONS");

    const char *labels[14] = {
        "BUTTON PROMPTS",
        "CONFIRM & INTERACT",
        "LIVE MENU WALK",
        "CAMERA AUTO-FOLLOW",
        "RIGHT-STICK CAMERA",
        "SKIP INTRO LOGOS",
        "3D RESOLUTION",
        "FRAME RATE",
        "FPS COUNTER",
        "GRAPHICS API",
        "TEXT FONT",
        "SCREEN LAYOUT",
        "ASPECT RATIO",
        "RETURN TO SELECT FILE"
    };
    char vals[14][64];
    snprintf(vals[0], 64, "< %s >", psz_ctrl_label(ctrl_style));
    snprintf(vals[1], 64, "< %s >", confirm_south ? "WESTERN (SOUTH = OK/INTERACT)" : "JAPANESE (EAST = OK/INTERACT)");
    snprintf(vals[2], 64, "< %s >", live_menu_walk ? "ON (ANALOG WALK + D-PAD MENU)" : "OFF (CLASSIC)");
    snprintf(vals[3], 64, "< %s >", cam_auto_follow ? "ON (CLASSIC)" : "OFF (FREE CAMERA)");
    snprintf(vals[4], 64, "< %d%% SPEED >", cam_rstick_sens > 0 ? cam_rstick_sens : 100);
    snprintf(vals[5], 64, "< %s >", skip_intro ? "ON" : "OFF");
    snprintf(vals[6], 64, "< %s >", psz_res_scale_label(res_scale));
    snprintf(vals[7], 64, "< %d FPS >", fps_mode == 60 ? 60 : 30);
    snprintf(vals[8], 64, "< %s >", show_fps ? "ON" : "OFF");
    snprintf(vals[9], 64, "< %s [%s] >", psz_gpu_label(gpu_backend), gpu_tag ? gpu_tag : "AUTO");
    snprintf(vals[10], 64, "< %s >", font_mode ? "CLEAN SANS (OCR)" : "CLASSIC DS");
    snprintf(vals[11], 64, "< %s >", psz_layout_label(screen_mode));
    snprintf(vals[12], 64, "< %s >", psz_aspect_label(aspect_mode));
    snprintf(vals[13], 64, "SAVE & BACK");

    int inner_x = card_x + 14;
    int inner_w = card_w - 28;
    int cur_y = card_y + rib_h + 10;
    int avail_h = card_h - rib_h - 20;
    int gap = (tsc >= 2) ? 4 : 3;
    int row_h = (avail_h - 13 * gap) / 14;
    if (row_h < 18) row_h = 18;
    int rsc = (row_h >= 7 * tsc + 10) ? tsc : ((row_h >= 24 && tsc > 1) ? (tsc - 1) : 1);
    int rcut = (row_h >= 26) ? 6 : 4;

    for (int i = 0; i < 14; i++) {
        psz_draw_glass_row(ren, inner_x, cur_y, inner_w, row_h, rcut, rsc,
                           cursor == i, 0, labels[i], vals[i], 0);
        cur_y += row_h + gap;
    }

    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    const PszHintItem hints[3] = {
        { ok_ic, "CHANGE / SELECT" }, { back_ic, "BACK" }, { PSZ_PROMPT_START, "F1 FULL SETUP" }
    };
    psz_draw_floating_prompt_bar(ren, vp, prompts, plat, hints, 3);
}

#endif /* PSZ_FRONTEND_UI_H */
