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
#include "psz_quick_menu_state.h"
#include "psz_friends.h"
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
static void psz_draw_dc_stepped_window(SDL_Renderer *ren, int x, int y, int w, int h,
                                       int tab_w, int tab_h, int cut, const char *title);
static void psz_fmt_commas(char *dst, size_t cap, int val);

/* Exact metallic sky-blue vertical frame gradient from port/ui_svg/window_hdr_9slice.svg:
 *   0% #96bce2 -> 28% #bfd8f2 -> 72% #8cb4dc -> 100% #769ec8 */
static inline void psz_frame_grad_rgb(int dy, int h, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (h <= 1) { *r = 166; *g = 198; *b = 232; return; }
    int t = (dy * 100) / (h - 1);
    if (t < 0) t = 0; else if (t > 100) t = 100;
    int r0, g0, b0, r1, g1, b1, p, span;
    if (t <= 28)      { r0=150; g0=188; b0=226; r1=191; g1=216; b1=242; p=t;      span=28; }
    else if (t <= 72) { r0=191; g0=216; b0=242; r1=140; g1=180; b1=220; p=t-28;   span=44; }
    else              { r0=140; g0=180; b0=220; r1=118; g1=158; b1=200; p=t-72;   span=28; }
    *r = (uint8_t)(r0 + ((r1 - r0) * p) / span);
    *g = (uint8_t)(g0 + ((g1 - g0) * p) / span);
    *b = (uint8_t)(b0 + ((b1 - b0) * p) / span);
}

/* Exact inset crisp white-ice scanline content box from window_hdr_9slice.svg & desc_box_9slice.svg:
 *   2px alternating #f6fafe / #dfecf8 scanlines inside a #5b7ea4 chamfered border + #b6cde4 top sheen */
static void psz_fill_scanline_inset(SDL_Renderer *ren, int x, int y, int w, int h, int cut_top, int cut_bot) {
    if (w < 8 || h < 8) return;
    if (cut_top < 0) cut_top = 0;
    if (cut_bot < 0) cut_bot = 0;
    if (cut_top * 2 > w) cut_top = w / 2;
    if (cut_bot * 2 > w) cut_bot = w / 2;
    for (int dy = 0; dy < h; dy++) {
        int c = 0;
        if (dy < cut_top) c = cut_top - dy;
        else if (dy >= h - cut_bot) c = dy - (h - cut_bot - 1);
        int lx = x + c;
        int rw = w - c * 2;
        if (rw <= 0) continue;
        /* Steel-blue #5b7ea4 outer 1px border (2px on top/bottom edges) */
        if (dy == 0 || dy == h - 1) {
            SDL_SetRenderDrawColor(ren, 91, 126, 164, 245);
            SDL_Rect r = { lx, y + dy, rw, 1 };
            SDL_RenderFillRect(ren, &r);
            continue;
        }
        /* Crisp alternating 2px white/ice scanlines (#f6fafe / #dfecf8) */
        if ((dy & 2) == 0) SDL_SetRenderDrawColor(ren, 246, 250, 254, 244);
        else               SDL_SetRenderDrawColor(ren, 223, 236, 248, 244);
        if (rw > 2) {
            SDL_Rect fill = { lx + 1, y + dy, rw - 2, 1 };
            SDL_RenderFillRect(ren, &fill);
        }
        SDL_SetRenderDrawColor(ren, 91, 126, 164, 245);
        SDL_RenderDrawPoint(ren, lx, y + dy);
        SDL_RenderDrawPoint(ren, lx + rw - 1, y + dy);
    }
    if (w > cut_top * 2 + 4 && h > 4) {
        SDL_SetRenderDrawColor(ren, 182, 205, 228, 220);
        SDL_RenderDrawLine(ren, x + cut_top + 2, y + 1, x + w - cut_top - 3, y + 1);
    }
}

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

/* Draw authentic PSZ chamfered metallic sky-blue window with inset crisp white scanlines & header tab */
static void fe_draw_psz_window(SDL_Renderer *ren, int x, int y, int w, int h,
                               int text_sc, const char *title) {
    int cut = (h >= 720) ? 14 : ((text_sc >= 2) ? 10 : 7);
    int rib_h = fe_window_rib_h(h, text_sc);
    /* Drop shadow + bold #1a2638 outline + crisp #ffffff inner bevel + metallic sky-blue gradient */
    psz_fill_chamfer(ren, x + 4, y + 5, w, h, cut, 12, 22, 38, 84);
    psz_fill_chamfer(ren, x, y, w, h, cut, 26, 38, 56, 255);
    psz_fill_chamfer(ren, x + 2, y + 2, w - 4, h - 4, cut > 2 ? cut - 2 : 1, 255, 255, 255, 238);
    int gi = 4;
    for (int dy = gi; dy < h - gi; dy++) {
        int c = 0;
        if (dy < cut + gi) c = (cut + gi) - dy;
        else if (dy >= h - cut - gi) c = dy - (h - cut - gi - 1);
        int lx = x + gi + c, rw = w - (gi + c) * 2;
        if (rw <= 0) continue;
        uint8_t fr, fg, fb;
        psz_frame_grad_rgb(dy, h, &fr, &fg, &fb);
        SDL_SetRenderDrawColor(ren, fr, fg, fb, 248);
        SDL_Rect row = { lx, y + dy, rw, 1 };
        SDL_RenderFillRect(ren, &row);
    }
    /* Inset crisp white scanline content well below header band (matches window_hdr_9slice.svg!) */
    int pad_in = (w >= 400) ? 10 : 8;
    int well_y = y + 6 + rib_h + 4;
    int well_h = (y + h - pad_in) - well_y;
    if (well_h > 16) {
        psz_fill_scanline_inset(ren, x + pad_in, well_y, w - pad_in * 2, well_h, 0, cut > 4 ? cut - 3 : 4);
    }

    /* Angled steel-blue PSZ header tab flush inside top-left chamfer */
    int tab_x = x + 6;
    int tab_y = y + 6;
    int tab_w = (w * 82) / 100;
    int slant = (rib_h * 56) / 100;
    if (slant < 16) slant = 16;
    for (int dy = 0; dy < rib_h; dy++) {
        int lx = tab_x + ((dy < 4) ? (4 - dy) : 0);
        int rx = tab_x + tab_w - (dy * slant) / rib_h;
        int rr = 68 + (dy * 18) / rib_h;
        int gg = 98 + (dy * 22) / rib_h;
        int bb = 148 + (dy * 26) / rib_h;
        SDL_SetRenderDrawColor(ren, (uint8_t)rr, (uint8_t)gg, (uint8_t)bb, 252);
        if (rx > lx) {
            SDL_Rect r1 = { lx, tab_y + dy, rx - lx, 1 };
            SDL_RenderFillRect(ren, &r1);
        }
    }
    SDL_SetRenderDrawColor(ren, 232, 244, 255, 225);
    SDL_RenderDrawLine(ren, tab_x + 4, tab_y, tab_x + tab_w, tab_y);
    SDL_RenderDrawLine(ren, tab_x + tab_w, tab_y, tab_x + tab_w - slant, tab_y + rib_h - 1);
    SDL_SetRenderDrawColor(ren, 34, 54, 82, 235);
    SDL_RenderDrawLine(ren, tab_x + 2, tab_y + rib_h, tab_x + tab_w - slant, tab_y + rib_h);

    if (title && title[0]) {
        int px_h = (rib_h * 60) / 100;
        if (px_h < 13) px_h = 13;
        int tx = tab_x + 12 + (rib_h > 36 ? 4 : 0);
        int ty = tab_y + (rib_h - px_h) / 2;
        psz_hd_draw_text(ren, tx + 1, ty + 1, px_h, 16, 26, 44, 215, title);
        psz_hd_draw_text(ren, tx, ty, px_h, 250, 253, 255, 255, title);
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

/* Unified frosted icy-blue chamfered PSZ bottom controller prompt bar (HD font everywhere) */
static void fe_draw_psz_pill_hint_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                      int plat, const PszHintItem *items, int count);

static void fe_draw_hint_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                             int plat, const PszHintItem *items, int count) {
    fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, items, count);
}

/* Mock 1 authentic chamfered metallic icy-blue centered bottom prompt bar */
static void fe_draw_psz_pill_hint_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                      int plat, const PszHintItem *items, int count) {
    int ic = fe_spx(vp, 18);
    int px_h = fe_spx(vp, 14);
    int bar_h = ic + fe_spx(vp, 12);
    int pad_x = fe_spx(vp, 22);
    int gap = fe_spx(vp, 20);
    int ic_gap = fe_spx(vp, 6);
    int total_w = pad_x * 2;
    for (int i = 0; i < count; i++) {
        if (items[i].icon >= 0 && items[i].icon < 8) total_w += ic + ic_gap;
        total_w += psz_hd_text_width(px_h, items[i].label);
        if (i + 1 < count) total_w += gap;
    }
    int min_w = (vp.w * 24) / 100;
    if (total_w < min_w) total_w = min_w;
    if (total_w > vp.w - 28) total_w = vp.w - 28;
    int bx = vp.x + (vp.w - total_w) / 2;
    int by = vp.y + vp.h - bar_h - fe_spx(vp, 10);
    int cut = bar_h / 2 - 2;
    if (cut > fe_spx(vp, 10)) cut = fe_spx(vp, 10);

    /* Authentic PSZ metallic sky-blue chamfered pill shell + crisp white scanlined inset */
    psz_fill_chamfer(ren, bx + 2, by + 3, total_w, bar_h, cut, 12, 22, 38, 86);
    psz_fill_chamfer(ren, bx, by, total_w, bar_h, cut, 26, 38, 56, 255);
    psz_fill_chamfer(ren, bx + 2, by + 2, total_w - 4, bar_h - 4, cut > 2 ? cut - 2 : 1, 255, 255, 255, 236);
    psz_fill_chamfer(ren, bx + 3, by + 3, total_w - 6, bar_h - 6, cut > 3 ? cut - 3 : 1, 152, 190, 226, 245);
    psz_fill_scanline_inset(ren, bx + 6, by + 5, total_w - 12, bar_h - 10, cut > 5 ? cut - 4 : 2, cut > 5 ? cut - 4 : 2);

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
                                           const PszFrontendUiState *st,
                                           const PszFriendsState *friends) {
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
        int ppx = fe_spx(vp, 22);
        int ic = fe_spx(vp, 24);
        int pw = psz_hd_text_width(ppx, prompt);
        int pill_w = pw + ic + fe_spx(vp, 46);
        int pill_h = ic + fe_spx(vp, 20);
        int px = vp.x + (vp.w - pill_w) / 2;
        int py = vp.y + vp.h - pill_h - fe_spx(vp, 46);
        int pcut = pill_h / 2 - 2;
        if (pcut > fe_spx(vp, 12)) pcut = fe_spx(vp, 12);

        psz_fill_chamfer(ren, px + 2, py + 3, pill_w, pill_h, pcut, 8, 18, 34, 110);
        psz_fill_chamfer(ren, px, py, pill_w, pill_h, pcut,
                         blink_gold ? 186 : 34, blink_gold ? 114 : 58, blink_gold ? 14 : 92, 255);
        psz_fill_chamfer(ren, px + 2, py + 2, pill_w - 4, pill_h - 4, pcut > 2 ? pcut - 2 : 1,
                         244, 251, 255, 245);
        psz_fill_chamfer(ren, px + 3, py + 3, pill_w - 6, pill_h - 6, pcut > 3 ? pcut - 3 : 1,
                         blink_gold ? 248 : 218, blink_gold ? 184 : 236, blink_gold ? 38 : 250, 242);

        psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_START, px + fe_spx(vp, 16), py + (pill_h - ic) / 2, ic);
        int tx = px + fe_spx(vp, 16) + ic + fe_spx(vp, 12);
        int ty = py + (pill_h - ppx) / 2;
        psz_hd_draw_text(ren, tx, ty, ppx, 18, 26, 40, 255, prompt);
        psz_hd_draw_text(ren, tx + 1, ty, ppx, 18, 26, 40, 165, prompt);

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
            /* High-contrast PSZ Steel-Sapphire Active Character Nameplate (distinct from clickable mode pills!) */
            int as = (st->active_slot >= 0 && st->active_slot < 3) ? st->active_slot : 0;
            const PszFrontendSlot *sl = &st->slots[as];
            int sum_h = fe_spx(vp, 58);
            int scut = 6;
            psz_fill_chamfer(ren, inner_x, cur_y, inner_w, sum_h, scut, 34, 58, 92, 248);
            psz_fill_chamfer(ren, inner_x + 2, cur_y + 2, inner_w - 4, (sum_h * 46) / 100, scut > 2 ? scut - 2 : 1, 52, 86, 132, 215);
            psz_draw_chamfer_border(ren, inner_x, cur_y, inner_w, sum_h, scut, 20, 36, 62, 255);
            psz_draw_chamfer_border(ren, inner_x + 1, cur_y + 1, inner_w - 2, sum_h - 2, scut > 1 ? scut - 1 : 0, 128, 174, 220, 220);

            const char *cname = sl->name[0] ? sl->name : "Hunter";
            char lv_buf[20], cls_buf[48], mes_num[24], mes_buf[36];
            snprintf(lv_buf, sizeof(lv_buf), "Lv %d", sl->level > 0 ? sl->level : 1);
            snprintf(cls_buf, sizeof(cls_buf), "%s (%s)",
                     psz_class_name_safe(sl->class_id), psz_class_race_safe(sl->class_id));
            psz_fmt_commas(mes_num, sizeof(mes_num), sl->meseta);
            snprintf(mes_buf, sizeof(mes_buf), "%s Meseta", mes_num);

            int hpx = fe_spx(vp, 18);
            int dpx = fe_spx(vp, 13);
            int bpad = fe_spx(vp, 14);
            int gap_v = fe_spx(vp, 6);
            int by0 = cur_y + (sum_h - (hpx + gap_v + dpx)) / 2;

            /* Bold crisp white character name on left */
            psz_hd_draw_text(ren, inner_x + bpad + 1, by0 + 1, hpx, 12, 22, 38, 220, cname);
            psz_hd_draw_text(ren, inner_x + bpad, by0, hpx, 252, 254, 255, 255, cname);
            psz_hd_draw_text(ren, inner_x + bpad + 1, by0, hpx, 252, 254, 255, 160, cname);

            /* Luminous golden-amber Lv badge pinned top-right inside nameplate */
            int lv_px = fe_spx(vp, 13);
            int lvw = psz_hd_text_width(lv_px, lv_buf) + 16;
            int lvh = lv_px + 6;
            int lvx = inner_x + inner_w - bpad - lvw;
            int lvy = by0 + (hpx - lvh) / 2;
            psz_fill_chamfer(ren, lvx, lvy, lvw, lvh, 3, 246, 188, 36, 255);
            psz_draw_chamfer_border(ren, lvx, lvy, lvw, lvh, 3, 182, 114, 12, 255);
            psz_hd_draw_text(ren, lvx + 8, lvy + 3, lv_px, 18, 24, 36, 255, lv_buf);

            /* Pale icy-cyan class/race (left) & formatted Meseta (right) */
            int sub_y = by0 + hpx + gap_v;
            psz_hd_draw_text(ren, inner_x + bpad, sub_y, dpx, 198, 228, 255, 255, cls_buf);
            int mw_t = psz_hd_text_width(dpx, mes_buf);
            psz_hd_draw_text(ren, inner_x + inner_w - bpad - mw_t, sub_y, dpx, 255, 224, 116, 255, mes_buf);

            /* Subtle divider separating character header from clickable mode options */
            int div_y = cur_y + sum_h + fe_spx(vp, 7);
            fe_fill_rect(ren, inner_x + 4, div_y, inner_w - 8, 1, 136, 172, 206, 200);
            cur_y += sum_h + fe_spx(vp, 14);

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

    /* ==================== GS 4 / 5 / 6: SINGLE-SCREEN MULTI-PLAY LOBBY & FRIENDS ==================== */
    if (st->gs == 4 || st->gs == 5 || st->gs == 6) {
        int lstate = st->page_id;
        int peers  = st->sub_cursor > 0 ? st->sub_cursor : 1;
        int lmode  = st->play_lv;
        int rstat  = st->play_pb;
        int roster_open = (st->gs == 4 && friends && friends->panel_open > 0) ? friends->panel_open : 0;

        int mp_w = roster_open ? (vp.w * 54) / 100 : (vp.w * 48) / 100;
        if (mp_w < fe_spx(vp, 410)) mp_w = fe_spx(vp, 410);
        if (mp_w > vp.w - fe_spx(vp, 44)) mp_w = vp.w - fe_spx(vp, 44);
        int mp_h = (vp.h * 80) / 100;
        if (mp_h < fe_spx(vp, 390)) mp_h = fe_spx(vp, 390);
        if (mp_h > vp.h - fe_spx(vp, 74)) mp_h = vp.h - fe_spx(vp, 74);
        int mp_x = card_x;
        int mp_y = vp.y + (vp.h - fe_spx(vp, 44) - mp_h) / 2;
        if (mp_y < vp.y + fe_spx(vp, 12)) mp_y = vp.y + fe_spx(vp, 12);

        const char *title = (st->gs != 4) ? "ONLINE / WIRELESS"
                          : (roster_open == 1) ? "FRIEND ROSTER"
                          : (roster_open == 2) ? "ADD FRIEND"
                          : (roster_open == 3) ? "REMOVE FRIEND"
                          : "MULTI-PLAY LOBBY";

        fe_draw_psz_window(ren, mp_x, mp_y, mp_w, mp_h, tsc, title);
        int cur_y   = mp_y + rib_h + fe_spx(vp, 12);
        int inner_x = mp_x + fe_spx(vp, 14);
        int inner_w = mp_w - fe_spx(vp, 28);
        int bot_y   = mp_y + mp_h - fe_spx(vp, 14);

        int f_hdr = fe_spx(vp, 16);
        int f_med = fe_spx(vp, 13);
        int f_sm  = fe_spx(vp, 11);

        if (st->gs != 4) {
            int bh = fe_spx(vp, 86);
            psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, bh, 4, 4);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 16), f_hdr, 24, 42, 74, 255, "MULTI-PLAY RELAY");
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 48), f_med, 52, 82, 118, 255,
                             "Use Multi-Play mode to host, join, or add friends.");
            const PszHintItem hints[2] = { { back_ic, "Back" }, { PSZ_PROMPT_SELECT, "DS View" } };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }

        /* ---- Top Steel-Sapphire MY FRIEND CODE Banner (always visible in GS 4) ---- */
        if (friends && friends->my_code[0]) {
            char my_fmt[20];
            psz_fc_format(friends->my_code, my_fmt);
            int fc_h = fe_spx(vp, 44);
            psz_fill_chamfer(ren, inner_x, cur_y, inner_w, fc_h, 5, 34, 58, 92, 244);
            fe_fill_rect(ren, inner_x + 4, cur_y + 1, inner_w - 8, 2, 136, 186, 232, 160);
            psz_draw_chamfer_border(ren, inner_x, cur_y, inner_w, fc_h, 5, 18, 34, 58, 245);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 12), cur_y + fe_spx(vp, 6), f_sm, 152, 206, 248, 255, "MY FRIEND CODE");
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 12), cur_y + fe_spx(vp, 21), f_hdr, 255, 255, 255, 255, my_fmt);

            int is_copied = (friends->toast_frames > 0 && strstr(friends->toast, "COPIED") != NULL);
            const char *cp_lbl = is_copied ? "COPIED!" : (plat == PSZ_PROMPT_PLAT_KB ? "[C] COPY" : "[L] COPY");
            int cp_w = psz_hd_text_width(f_sm, cp_lbl) + fe_spx(vp, 18);
            int cp_h = fe_spx(vp, 24);
            int cp_x = inner_x + inner_w - cp_w - fe_spx(vp, 10);
            int cp_y = cur_y + (fc_h - cp_h) / 2;
            psz_fill_chamfer(ren, cp_x, cp_y, cp_w, cp_h, 4,
                             is_copied ? 44 : 244, is_copied ? 168 : 196, is_copied ? 96 : 42, 248);
            psz_draw_chamfer_border(ren, cp_x, cp_y, cp_w, cp_h, 4, 24, 42, 70, 220);
            psz_hd_draw_text(ren, cp_x + fe_spx(vp, 9), cp_y + (cp_h - f_sm) / 2, f_sm,
                             is_copied ? 255 : 28, is_copied ? 255 : 38, is_copied ? 255 : 54, 255, cp_lbl);
            cur_y += fc_h + fe_spx(vp, 10);
        }

        /* ==================== FRIEND ROSTER OVERLAY (panel_open 1..3) ==================== */
        if (roster_open == 1) {
            int unadded_idx = psz_friends_first_unadded_peer(friends);
            int extra_rows = 1 + (unadded_idx >= 0 ? 1 : 0);
            int row_h = fe_spx(vp, 46);
            int row_gap = fe_spx(vp, 6);

            /* Row 0: Add Friend by Code */
            fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, friends->cursor == 0, tsc,
                         "+ ADD FRIEND BY CODE", "12-DIGIT", "Type, paste (Cmd/Ctrl+V), or pick digits");
            cur_y += row_h + row_gap;

            /* Optional Row 1: 1-Click Add Recent/Current Party Member */
            if (unadded_idx >= 0) {
                char p_title[64], p_fmt[20];
                const PszWsPeerMeta *pm = &friends->recent_peers[unadded_idx];
                psz_fc_format(pm->fc, p_fmt);
                snprintf(p_title, sizeof(p_title), "+ ADD PARTY PEER: %s", pm->name[0] ? pm->name : "Hunter");
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, friends->cursor == 1, tsc,
                             p_title, p_fmt, "Add player from your party to Friend Roster");
                cur_y += row_h + row_gap;
            }

            /* Saved Friends List */
            int toast_reserve = (friends->toast_frames > 0) ? fe_spx(vp, 34) : 0;
            int avail_h = (bot_y - toast_reserve) - cur_y;
            int f_row_h = fe_spx(vp, 44);
            int max_vis = avail_h / (f_row_h + fe_spx(vp, 5));
            if (max_vis < 1) max_vis = 1;
            if (max_vis > 5) max_vis = 5;

            if (friends->count <= 0) {
                int eh = avail_h > fe_spx(vp, 80) ? fe_spx(vp, 86) : avail_h;
                if (eh >= fe_spx(vp, 48)) {
                    psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, eh, 4, 4);
                    psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 14), f_med, 30, 52, 84, 255,
                                     "No friends registered yet.");
                    psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 40), f_sm, 68, 96, 128, 255,
                                     "Share your Friend Code above or select + ADD FRIEND.");
                }
            } else {
                int sel_fi = friends->cursor - extra_rows;
                int scroll = 0;
                if (sel_fi >= max_vis) scroll = sel_fi - max_vis + 1;
                if (scroll > friends->count - max_vis) scroll = friends->count - max_vis;
                if (scroll < 0) scroll = 0;

                for (int vi = 0; vi < max_vis && (scroll + vi) < friends->count; vi++) {
                    int fi = scroll + vi;
                    const PszFriendEntry *fe_ent = &friends->entries[fi];
                    int is_sel = (friends->cursor == extra_rows + fi);
                    char fmt[20], badge[28];
                    psz_fc_format(fe_ent->code, fmt);
                    if (fe_ent->online) {
                        snprintf(badge, sizeof(badge), "%s %d/4",
                                 fe_ent->friends_only ? "JOIN (FRIENDS)" : "JOIN PARTY",
                                 fe_ent->players > 0 ? fe_ent->players : 1);
                    } else {
                        snprintf(badge, sizeof(badge), "OFFLINE");
                    }
                    fe_draw_pill(ren, inner_x, cur_y, inner_w, f_row_h, is_sel, tsc,
                                 fe_ent->name[0] ? fe_ent->name : "Friend", badge, fmt);
                    if (fe_ent->online) {
                        int dr = f_row_h - 14;
                        if (dr < 10) dr = 10;
                        int bw = (vp.h >= 720) ? 5 : 4;
                        fe_fill_rect(ren, inner_x + 4, cur_y + (f_row_h - dr) / 2,
                                     bw, dr, 38, 198, 96, 255);
                    }
                    cur_y += f_row_h + fe_spx(vp, 5);
                }
                if (friends->count > max_vis) {
                    char sc_lbl[32];
                    snprintf(sc_lbl, sizeof(sc_lbl), "Showing %d-%d of %d friends",
                             scroll + 1, (scroll + max_vis < friends->count ? scroll + max_vis : friends->count),
                             friends->count);
                    psz_hd_draw_text(ren, inner_x + fe_spx(vp, 6), cur_y, f_sm, 44, 70, 104, 230, sc_lbl);
                }
            }

            if (friends->toast_frames > 0 && friends->toast[0]) {
                int th = fe_spx(vp, 28);
                int ty = bot_y - th;
                psz_fill_chamfer(ren, inner_x, ty, inner_w, th, 4, 34, 128, 76, 240);
                psz_draw_chamfer_border(ren, inner_x, ty, inner_w, th, 4, 18, 74, 44, 240);
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 12), ty + (th - f_sm) / 2, f_sm, 255, 255, 255, 255, friends->toast);
            }

            const PszHintItem hints[4] = {
                { ok_ic, "Join / Add" },
                { PSZ_PROMPT_NORTH, "Remove" },
                { PSZ_PROMPT_L, "Copy Code" },
                { back_ic, "Close" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 1;
        }

        if (roster_open == 2) {
            /* Mode 2: Add Friend by 12-Digit Code (Keyboard / Paste / Gamepad) */
            char partial[20];
            psz_fc_format_partial(friends->input_digits, friends->input_len, partial);

            int box_h = fe_spx(vp, 126);
            psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, box_h, 4, 4);
            int pad = fe_spx(vp, 14);
            psz_hd_draw_text(ren, inner_x + pad, cur_y + fe_spx(vp, 10), f_sm, 44, 72, 108, 255,
                             "ENTER 12-DIGIT FRIEND CODE");

            int code_box_y = cur_y + fe_spx(vp, 28);
            int code_box_h = fe_spx(vp, 42);
            psz_fill_chamfer(ren, inner_x + pad, code_box_y, inner_w - pad * 2, code_box_h, 5,
                             friends->input_focus == 0 ? 34 : 52,
                             friends->input_focus == 0 ? 58 : 74,
                             friends->input_focus == 0 ? 94 : 104, 246);
            psz_draw_chamfer_border(ren, inner_x + pad, code_box_y, inner_w - pad * 2, code_box_h, 5,
                                    friends->input_focus == 0 ? 248 : 112,
                                    friends->input_focus == 0 ? 196 : 148,
                                    friends->input_focus == 0 ? 36 : 186, 255);
            int f_big = fe_spx(vp, 20);
            psz_hd_draw_text(ren, inner_x + pad + fe_spx(vp, 14), code_box_y + (code_box_h - f_big) / 2,
                             f_big, 255, 255, 255, 255, partial);
            if (friends->input_len < 12) {
                char dig_hint[32];
                snprintf(dig_hint, sizeof(dig_hint), "DIGIT: < %d >", friends->pad_digit);
                int dw = psz_hd_text_width(f_sm, dig_hint);
                psz_hd_draw_text(ren, inner_x + inner_w - pad - dw - fe_spx(vp, 10),
                                 code_box_y + (code_box_h - f_sm) / 2, f_sm, 255, 218, 92, 255, dig_hint);
            } else {
                const char *rdy = "READY!";
                int rw = psz_hd_text_width(f_sm, rdy);
                psz_hd_draw_text(ren, inner_x + inner_w - pad - rw - fe_spx(vp, 12),
                                 code_box_y + (code_box_h - f_sm) / 2, f_sm, 106, 238, 146, 255, rdy);
            }

            /* Optional Nickname display */
            char nline[64];
            snprintf(nline, sizeof(nline), "NICKNAME: %s%s",
                     friends->input_name[0] ? friends->input_name : "(auto from online host)",
                     (friends->input_focus == 1 && ((st->frame_tick / 20) & 1)) ? "_" : "");
            psz_hd_draw_text(ren, inner_x + pad, cur_y + fe_spx(vp, 80), f_med,
                             friends->input_focus == 1 ? 196 : 36,
                             friends->input_focus == 1 ? 104 : 62,
                             friends->input_focus == 1 ? 12 : 98, 255, nline);
            psz_hd_draw_text(ren, inner_x + pad, cur_y + fe_spx(vp, 102), f_sm, 72, 100, 134, 255,
                             plat == PSZ_PROMPT_PLAT_KB
                             ? "Type 0-9, Cmd/Ctrl+V Paste, Tab Nickname, Enter Register"
                             : "Up/Down: Pick Digit  Confirm: Next/Add  L: Paste Clipboard");
            cur_y += box_h + fe_spx(vp, 12);

            int ph = fe_spx(vp, 44);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, ph, friends->input_len == 12, tsc,
                         "REGISTER FRIEND", friends->input_len == 12 ? "READY" : "NEED 12 DIGITS", NULL);
            cur_y += ph + fe_spx(vp, 8);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, ph, 0, tsc,
                         "PASTE CODE FROM CLIPBOARD", plat == PSZ_PROMPT_PLAT_KB ? "CMD/CTRL+V" : "[L]",
                         "Reads 12 digits from clipboard (even with name/dashes)");

            if (friends->toast_frames > 0 && friends->toast[0]) {
                int th = fe_spx(vp, 28);
                int ty = bot_y - th;
                psz_fill_chamfer(ren, inner_x, ty, inner_w, th, 4, 178, 66, 44, 240);
                psz_draw_chamfer_border(ren, inner_x, ty, inner_w, th, 4, 96, 32, 22, 240);
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 12), ty + (th - f_sm) / 2, f_sm, 255, 255, 255, 255, friends->toast);
            }

            const PszHintItem hints[4] = {
                { ok_ic, friends->input_len == 12 ? "Register" : "Add Digit" },
                { PSZ_PROMPT_L, "Paste" },
                { PSZ_PROMPT_NORTH, "Erase" },
                { back_ic, "Cancel" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 1;
        }

        if (roster_open == 3) {
            /* Mode 3: Remove Friend Confirmation */
            int ri = friends->remove_idx;
            const char *rname = (ri >= 0 && ri < friends->count && friends->entries[ri].name[0])
                                ? friends->entries[ri].name : "Friend";
            char rfmt[20], qbuf[96];
            psz_fc_format((ri >= 0 && ri < friends->count) ? friends->entries[ri].code : "", rfmt);
            snprintf(qbuf, sizeof(qbuf), "Remove %s (%s)?", rname, rfmt);

            int bh = fe_spx(vp, 86);
            psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, bh, 4, 4);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 16), f_hdr, 168, 42, 32, 255, qbuf);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 48), f_sm, 64, 92, 126, 255,
                             "You can always re-add their Friend Code later.");
            cur_y += bh + fe_spx(vp, 14);

            int ph = fe_spx(vp, 46);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, ph, friends->remove_confirm == 0, tsc, "NO - KEEP FRIEND", NULL, NULL);
            cur_y += ph + fe_spx(vp, 8);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, ph, friends->remove_confirm != 0, tsc, "YES - REMOVE FRIEND", NULL, NULL);

            const PszHintItem hints[2] = { { ok_ic, "Confirm" }, { back_ic, "Cancel" } };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }

        /* ==================== STANDARD MULTI-PLAY LOBBY STATES (lstate 0..5) ==================== */
        if (lstate == 0) {
            int row = friends ? friends->lobby_row : st->cursor;
            int f_only = friends ? friends->host_friends_only : 0;
            int f_cnt = friends ? friends->count : 0;
            int online_cnt = 0;
            if (friends) {
                for (int i = 0; i < friends->count; i++) if (friends->entries[i].online) online_cnt++;
            }
            int ph = fe_spx(vp, 56);
            int pgap = fe_spx(vp, 8);

            fe_draw_pill(ren, inner_x, cur_y, inner_w, ph, row == 0, tsc,
                         "FORM PARTY", f_only ? "< FRIENDS ONLY >" : "< PUBLIC >",
                         f_only ? "Private room - only friends with your code can join"
                                : "Open room (Left/Right toggles Friends Only)");
            cur_y += ph + pgap;

            fe_draw_pill(ren, inner_x, cur_y, inner_w, ph, row == 1, tsc,
                         "JOIN PARTY", "BROWSE", "Browse open rooms (friends' parties shown first)");
            cur_y += ph + pgap;

            char fr_badge[28];
            if (online_cnt > 0) snprintf(fr_badge, sizeof(fr_badge), "%d HOSTING!", online_cnt);
            else snprintf(fr_badge, sizeof(fr_badge), "%d SAVED", f_cnt);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, ph, row == 2, tsc,
                         "FRIEND ROSTER", fr_badge, "Add Friend Codes & directly join friends' parties");
            cur_y += ph + fe_spx(vp, 10);
        } else if (lstate == 1) {
            /* Step 1: Hosting Party */
            int f_only = friends ? friends->host_friends_only : 0;
            char sbuf[80];
            snprintf(sbuf, sizeof(sbuf), "ROOM OPEN (%s)  |  %d / 4 HUNTERS",
                     f_only ? "FRIENDS ONLY" : "PUBLIC", peers);
            int bh = fe_spx(vp, 78);
            psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, bh, 4, 4);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 14), f_hdr, 22, 54, 102, 255, sbuf);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 44), f_med, 52, 84, 120, 255,
                             peers >= 2 ? "Party ready! Press Confirm to lock entry."
                                        : (f_only ? "Share your Friend Code above so friends can join!"
                                                  : "Waiting for other hunters to join..."));
            cur_y += bh + fe_spx(vp, 10);
            if (peers >= 2) {
                fe_draw_pill(ren, inner_x, cur_y, inner_w, fe_spx(vp, 48), 1, tsc,
                             "LOCK PARTY & PREPARE", "READY", "Press Confirm to proceed");
                cur_y += fe_spx(vp, 56);
            }
            if (friends && psz_friends_first_unadded_peer(friends) >= 0) {
                const PszWsPeerMeta *pm = &friends->recent_peers[psz_friends_first_unadded_peer(friends)];
                char abuf[72];
                snprintf(abuf, sizeof(abuf), "Press %s to add %s as Friend",
                         plat == PSZ_PROMPT_PLAT_KB ? "[F]" : "[Y / Top]", pm->name[0] ? pm->name : "Hunter");
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 8), cur_y, f_sm, 24, 118, 68, 255, abuf);
                cur_y += fe_spx(vp, 20);
            }
        } else if (lstate == 2) {
            /* Step 2: Scanning / Room List */
            int rcnt = st->item_count;
            PszWsRoomMeta meta[4];
            int mcnt = psz_ws_get_scanned_rooms(meta, 4);
            if (rcnt <= 0) {
                const char *dots = ((st->frame_tick / 18) % 4 == 0) ? "" :
                                   ((st->frame_tick / 18) % 4 == 1) ? "." :
                                   ((st->frame_tick / 18) % 4 == 2) ? ".." : "...";
                char sbuf[64];
                snprintf(sbuf, sizeof(sbuf), "SCANNING FOR OPEN PARTIES%s", dots);
                int bh = fe_spx(vp, 82);
                psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, bh, 4, 4);
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 16), f_hdr, 22, 54, 102, 255, sbuf);
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 48), f_med, 52, 84, 120, 255,
                                 "Public rooms and friends' parties appear here live.");
                cur_y += bh + fe_spx(vp, 10);
            } else {
                int rh = fe_spx(vp, 48);
                for (int i = 0; i < rcnt && i < 4; i++) {
                    const char *rname = (i < 3) ? st->party[i].name : st->target_name;
                    if (i < mcnt && meta[i].host_name[0]) rname = meta[i].host_name;
                    char row_lbl[64], badge[32], sub_lbl[48];
                    snprintf(row_lbl, sizeof(row_lbl), "%d. %s", i + 1, (rname && rname[0]) ? rname : "Open Party");
                    sub_lbl[0] = '\0';
                    if (i < mcnt && meta[i].is_friend) {
                        snprintf(badge, sizeof(badge), "FRIEND %d/4", meta[i].players > 0 ? meta[i].players : 1);
                        if (meta[i].host_code[0]) {
                            char fmt[20];
                            psz_fc_format(meta[i].host_code, fmt);
                            snprintf(sub_lbl, sizeof(sub_lbl), "%s%s", fmt,
                                     meta[i].friends_only ? "  |  Friends Only" : "  |  Public");
                        }
                    } else if (i < mcnt && meta[i].players > 0) {
                        snprintf(badge, sizeof(badge), "JOIN %d/4", meta[i].players);
                    } else {
                        snprintf(badge, sizeof(badge), "JOIN");
                    }
                    fe_draw_pill(ren, inner_x, cur_y, inner_w, rh, st->cursor == i, tsc,
                                 row_lbl, badge, sub_lbl[0] ? sub_lbl : NULL);
                    cur_y += rh + fe_spx(vp, 6);
                }
            }
        } else if (lstate == 3) {
            /* Step 3: Joined Room (Guest) */
            char sbuf[64];
            snprintf(sbuf, sizeof(sbuf), "JOINED PARTY  |  %d / 4 HUNTERS", peers);
            int bh = fe_spx(vp, 82);
            psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, bh, 4, 4);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 16), f_hdr, 22, 54, 102, 255, sbuf);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 48), f_med, 52, 84, 120, 255,
                             "Waiting for the party leader to lock entry...");
            cur_y += bh + fe_spx(vp, 10);
            if (friends && psz_friends_first_unadded_peer(friends) >= 0) {
                const PszWsPeerMeta *pm = &friends->recent_peers[psz_friends_first_unadded_peer(friends)];
                char abuf[72];
                snprintf(abuf, sizeof(abuf), "Press %s to add %s as Friend",
                         plat == PSZ_PROMPT_PLAT_KB ? "[F]" : "[Y / Top]", pm->name[0] ? pm->name : "Host");
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 8), cur_y, f_sm, 24, 118, 68, 255, abuf);
                cur_y += fe_spx(vp, 20);
            }
        } else if (lstate == 4) {
            /* Step 4: Party Locked / Ready to Depart */
            char sbuf[64];
            snprintf(sbuf, sizeof(sbuf), "PARTY LOCKED  |  %d / 4 HUNTERS", peers);
            int bh = fe_spx(vp, 78);
            psz_fill_scanline_inset(ren, inner_x, cur_y, inner_w, bh, 4, 4);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 14), f_hdr, 22, 54, 102, 255, sbuf);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 46), f_med, 52, 84, 120, 255,
                             (rstat == 2) ? "Departing to Dairon City..."
                                          : (lmode == 0 ? "Press Confirm to depart to Dairon City!"
                                                        : "Waiting for leader to depart..."));
            cur_y += bh + fe_spx(vp, 10);
            if (lmode == 0 && rstat != 2 && peers >= 2) {
                fe_draw_pill(ren, inner_x, cur_y, inner_w, fe_spx(vp, 48), 1, tsc,
                             "DEPART TO DAIRON CITY", "GO!", NULL);
                cur_y += fe_spx(vp, 56);
            }
        } else {
            /* Step 5: Disconnected */
            int bh = fe_spx(vp, 74);
            psz_fill_chamfer(ren, inner_x, cur_y, inner_w, bh, 5, 255, 242, 238, 240);
            psz_draw_chamfer_border(ren, inner_x, cur_y, inner_w, bh, 5, 204, 88, 66, 235);
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 14), f_hdr, 178, 42, 32, 255, "CONNECTION LOST");
            psz_hd_draw_text(ren, inner_x + fe_spx(vp, 14), cur_y + fe_spx(vp, 44), f_med, 102, 48, 40, 255, "The Multi-Play session ended.");
            cur_y += bh + fe_spx(vp, 12);
            fe_draw_pill(ren, inner_x, cur_y, inner_w, fe_spx(vp, 46), 1, tsc, "RETURN TO LOBBY MENU", NULL, NULL);
            cur_y += fe_spx(vp, 54);
        }

        if (friends && friends->toast_frames > 0 && friends->toast[0]) {
            int th = fe_spx(vp, 26);
            int ty = cur_y;
            if (ty + th < bot_y - fe_spx(vp, 52)) {
                psz_fill_chamfer(ren, inner_x, ty, inner_w, th, 4, 34, 128, 76, 240);
                psz_draw_chamfer_border(ren, inner_x, ty, inner_w, th, 4, 18, 74, 44, 240);
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 12), ty + (th - f_sm) / 2, f_sm, 255, 255, 255, 255, friends->toast);
                cur_y += th + fe_spx(vp, 8);
            }
        }

        /* Active Hunter steel-sapphire footer inside the card */
        if (st->active_slot >= 0 && st->active_slot < 3 && st->slots[st->active_slot].occupied) {
            const PszFrontendSlot *sl = &st->slots[st->active_slot];
            int fh = fe_spx(vp, 46);
            int fy = bot_y - fh;
            if (fy >= cur_y) {
                char cbuf[64], sbuf[64], mbuf[24];
                psz_fmt_commas(mbuf, sizeof(mbuf), sl->meseta);
                snprintf(cbuf, sizeof(cbuf), "%s   (%s)", sl->name[0] ? sl->name : "Hunter", psz_class_name_safe(sl->class_id));
                snprintf(sbuf, sizeof(sbuf), "Lv %d  |  %s Meseta", sl->level > 0 ? sl->level : 1, mbuf);
                psz_fill_chamfer(ren, inner_x, fy, inner_w, fh, 5, 34, 58, 92, 236);
                psz_draw_chamfer_border(ren, inner_x, fy, inner_w, fh, 5, 18, 34, 58, 240);
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 12), fy + fe_spx(vp, 6), f_med, 255, 255, 255, 255, cbuf);
                psz_hd_draw_text(ren, inner_x + fe_spx(vp, 12), fy + fe_spx(vp, 25), f_sm, 168, 214, 248, 255, sbuf);
            }
        }

        if (lstate == 0) {
            const PszHintItem hints[4] = {
                { ok_ic, "Select" },
                { PSZ_PROMPT_L, "Copy Code" },
                { PSZ_PROMPT_NORTH, "Friends" },
                { back_ic, "Back" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 4);
        } else {
            const PszHintItem hints[3] = {
                { ok_ic, "Select" },
                { back_ic, "Back" },
                { PSZ_PROMPT_SELECT, "DS View" }
            };
            fe_draw_psz_pill_hint_bar(ren, vp, prompts, plat, hints, 3);
        }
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

/* Authentic PSZ metallic sky-blue chamfered window frame with crisp white scanlined inset
 * (uses compiled-in SVG 9-slice desc_box_9slice.svg so every card matches PSZ's exact skin!) */
static void psz_draw_glass_panel(SDL_Renderer *ren, int x, int y, int w, int h, int cut) {
    if (w < 16 || h < 16) return;
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->desc_box && w >= 48 && h >= 40) {
        int m = (cut >= 9) ? 20 : 14;
        psz_skin_draw_9slice(ren, sk->desc_box,
                             PSZ_SKIN_DESC_BOX_9SLICE_W, PSZ_SKIN_DESC_BOX_9SLICE_H,
                             28, 28, 28, 26,
                             x, y, w, h, m, m, m, m);
        return;
    }
    if (cut < 4) cut = 4;
    psz_fill_chamfer(ren, x + 3, y + 4, w, h, cut, 12, 22, 38, 86);
    psz_fill_chamfer(ren, x, y, w, h, cut, 26, 38, 56, 255);
    psz_fill_chamfer(ren, x + 2, y + 2, w - 4, h - 4, cut > 2 ? cut - 2 : 1, 255, 255, 255, 236);
    psz_fill_chamfer(ren, x + 4, y + 4, w - 8, h - 8, cut > 4 ? cut - 4 : 1, 152, 190, 226, 246);
    psz_fill_scanline_inset(ren, x + 8, y + 8, w - 16, h - 16, cut > 5 ? cut - 4 : 2, cut > 5 ? cut - 4 : 2);
}

/* Unified airy PSZ tab bar (golden-amber active pill + royal-blue inactive labels — Mags/Items/Shops!) */
static void psz_draw_tab_bar(SDL_Renderer *ren, int x, int y, int w, int h,
                             const char *const *labels, int count, int active) {
    if (!ren || !labels || count <= 0 || w < 24 || h < 14) return;
    int gap = 6;
    int tw = (w - gap * (count - 1)) / count;
    int tpx = (h * 62) / 100;
    if (tpx < 11) tpx = 11;
    for (int ti = 0; ti < count; ti++) {
        int lw_t = psz_hd_text_width(tpx, labels[ti]);
        while (lw_t > tw - 8 && tpx > 10) {
            tpx--;
            lw_t = psz_hd_text_width(tpx, labels[ti]);
        }
    }
    for (int ti = 0; ti < count; ti++) {
        int tx = x + ti * (tw + gap);
        int act = (ti == active);
        if (act) {
            fe_fill_rect(ren, tx, y, tw, h, 244, 190, 32, 255);
            fe_fill_rect(ren, tx + 1, y + 1, tw - 2, h / 2, 255, 224, 96, 175);
            fe_draw_rect(ren, tx, y, tw, h, 186, 120, 14, 255);
        }
        int lw_t = psz_hd_text_width(tpx, labels[ti]);
        psz_hd_draw_text(ren, tx + (tw - lw_t) / 2, y + (h - tpx) / 2, tpx,
                         act ? 20 : 28, act ? 22 : 90, act ? 30 : 178, 255, labels[ti]);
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

/* Unified frosted icy-blue PSZ bottom prompt bar (identical style across every menu & screen!) */
static void psz_draw_floating_prompt_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                         int plat, const PszHintItem *items, int count) {
    int ic = fe_spx(vp, 17);
    int px_h = fe_spx(vp, 13);
    int bar_h = ic + fe_spx(vp, 10);
    int pad_x = fe_spx(vp, 18);
    int gap = fe_spx(vp, 16);
    int ic_gap = fe_spx(vp, 5);
    int total_w = pad_x * 2;
    for (int i = 0; i < count; i++) {
        if (items[i].icon >= 0 && items[i].icon < 8) total_w += ic + ic_gap;
        total_w += psz_hd_text_width(px_h, items[i].label);
        if (i + 1 < count) total_w += gap;
    }
    int bar_w = total_w;
    if (bar_w > vp.w - 24) bar_w = vp.w - 24;
    int bx = vp.x + (vp.w - bar_w) / 2;
    int by = vp.y + vp.h - bar_h - fe_vh(vp, 6);
    int cut = bar_h / 2 - 2;
    if (cut > fe_spx(vp, 9)) cut = fe_spx(vp, 9);

    /* Authentic PSZ metallic sky-blue chamfered prompt bar + crisp white scanlined center */
    psz_fill_chamfer(ren, bx + 2, by + 3, bar_w, bar_h, cut, 12, 22, 38, 86);
    psz_fill_chamfer(ren, bx, by, bar_w, bar_h, cut, 26, 38, 56, 255);
    psz_fill_chamfer(ren, bx + 2, by + 2, bar_w - 4, bar_h - 4, cut > 2 ? cut - 2 : 1, 255, 255, 255, 236);
    psz_fill_chamfer(ren, bx + 3, by + 3, bar_w - 6, bar_h - 6, cut > 3 ? cut - 3 : 1, 152, 190, 226, 245);
    psz_fill_scanline_inset(ren, bx + 6, by + 4, bar_w - 12, bar_h - 8, cut > 5 ? cut - 4 : 2, cut > 5 ? cut - 4 : 2);

    int cx = bx + pad_x;
    int cy = by + (bar_h - ic) / 2;
    int ty = by + (bar_h - px_h) / 2;
    for (int i = 0; i < count; i++) {
        if (cx + ic > bx + bar_w - pad_x) break;
        if (items[i].icon >= 0 && items[i].icon < 8) {
            psz_draw_prompt_icon(ren, prompts, plat, items[i].icon, cx, cy, ic);
            cx += ic + ic_gap;
        }
        psz_hd_draw_text(ren, cx, ty, px_h, 20, 30, 48, 255, items[i].label);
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

/* Authentic PSZ Asymmetric Bottom-Stepped Status Panel (compiled-in status_panel.svg skin
 * with live controller-matched [L] 1/4 [R] pager + comma-formatted Exp & Meseta!) */
static void psz_draw_desktop_info_panel(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                        int plat, const PszFrontendUiState *fe,
                                        int info_page, int compact, int res_scale, int fps_mode,
                                        int confirm_south, const char *gpu_tag) {
    int w = fe_vw(vp, compact == 2 ? 316 : (compact ? 268 : 374));
    int h = fe_vh(vp, compact == 2 ? 226 : (compact ? 228 : 246));
    int x = vp.x + vp.w - w - fe_vw(vp, 10);
    int y = vp.y + vp.h - h - fe_vh(vp, 38);

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    PszUiSkin *sk = psz_ui_skin_get(ren);
    if (sk && sk->status_panel) {
        SDL_Rect dst = { x, y, w, h };
        SDL_RenderCopy(ren, sk->status_panel, NULL, &dst);
    } else {
        psz_draw_glass_panel(ren, x, y, w, h, 10);
    }

    /* Authentic PSZ top metallic header controls: ◄ [L] 1/4 [R] ► using live controller icons! */
    int pg = info_page & 3;
    char pgtxt[16];
    snprintf(pgtxt, sizeof(pgtxt), "%d/4", pg + 1);
    int hdr_h = (h * 60) / 460;
    int px_h = (hdr_h * 64) / 100;
    if (px_h < 13) px_h = 13;
    int arr_sz = (px_h * 90) / 100;
    int cap_sz = px_h + 4;
    int pg_w = psz_hd_text_width(px_h, pgtxt);
    int total_ctrl_w = arr_sz + 4 + cap_sz + 8 + pg_w + 8 + cap_sz + 4 + arr_sz;
    int cx = x + (w - total_ctrl_w) / 2;
    int cy_mid = y + (h * 34) / 460;

    if (sk && sk->arrow_l) {
        SDL_Rect al = { cx, cy_mid - arr_sz / 2, arr_sz, arr_sz };
        SDL_RenderCopy(ren, sk->arrow_l, NULL, &al);
    }
    cx += arr_sz + 4;
    psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_L, cx, cy_mid - cap_sz / 2, cap_sz);
    cx += cap_sz + 8;
    psz_hd_draw_text(ren, cx + 1, cy_mid - px_h / 2 + 1, px_h, 18, 28, 44, 220, pgtxt);
    psz_hd_draw_text(ren, cx, cy_mid - px_h / 2, px_h, 252, 254, 255, 255, pgtxt);
    cx += pg_w + 8;
    psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_R, cx, cy_mid - cap_sz / 2, cap_sz);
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
        char eb[24], nb[24], mb[24];
        psz_fmt_commas(eb, sizeof(eb), fe->play_exp);
        psz_fmt_commas(nb, sizeof(nb), fe->play_next_exp);
        psz_fmt_commas(mb, sizeof(mb), fe->play_meseta);
        keys[0] = "Lv";         snprintf(vals[0], 32, "%d", fe->play_lv);
        keys[1] = "Type";       snprintf(vals[1], 32, "%s", pcls);
        keys[2] = "Exp Pts";    snprintf(vals[2], 32, "%s", eb);
        keys[3] = "To Next Lv"; snprintf(vals[3], 32, "%s", nb);
        keys[4] = "Meseta";     snprintf(vals[4], 32, "%s", mb);
    } else if (pg == 1) {
        keys[0] = "ATP";        snprintf(vals[0], 32, "%d", fe->play_atp);
        keys[1] = "ATA";        snprintf(vals[1], 32, "%d", fe->play_ata);
        keys[2] = "HP";         snprintf(vals[2], 32, "%d / %d", fe->play_hp, fe->play_max_hp);
        keys[3] = "PP";         snprintf(vals[3], 32, "%d / %d", fe->play_pp, fe->play_max_pp);
        keys[4] = "PB";         snprintf(vals[4], 32, "%d%%", fe->play_pb);
    } else if (pg == 2) {
        keys[0] = "DFP";        snprintf(vals[0], 32, "%d", fe->play_dfp);
        keys[1] = "EVP";        snprintf(vals[1], 32, "%d", fe->play_evp);
        keys[2] = "MST";        snprintf(vals[2], 32, "%d", fe->play_mst);
        keys[3] = "Type";       snprintf(vals[3], 32, "%s", pcls);
        keys[4] = "Status";     snprintf(vals[4], 32, "%s", fe->play_hp > 0 ? "Normal" : "KO");
    } else {
        keys[0] = "Resolution"; snprintf(vals[0], 32, "%dX HD", res_scale);
        keys[1] = "Frame Rate"; snprintf(vals[1], 32, "%d FPS", fps_mode == 60 ? 60 : 30);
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

    /* Left Unified Stepped PSZ Menu Box below Status Card */
    int lx = fe_vx(vp, 12);
    int ly = fe_vy(vp, 114);
    int lw = fe_vw(vp, 224);
    if (lw < 204) lw = 204;
    int hdr_h = fe_vh(vp, 32);
    if (hdr_h < 26) hdr_h = 26;
    int cut = (vp.h >= 620) ? 10 : 7;

    if (cnt > 0) {
        int row_h = fe_vh(vp, 32);
        if (row_h < 24) row_h = 24;
        int pad_b = fe_vh(vp, 14);
        int panel_h = hdr_h + cnt * row_h + pad_b + 12;
        int max_h = vp.y + vp.h - ly - fe_vh(vp, 48);
        if (panel_h > max_h && cnt > 0) {
            row_h = (max_h - hdr_h - pad_b - 12) / cnt;
            if (row_h < 20) row_h = 20;
            panel_h = hdr_h + cnt * row_h + pad_b + 12;
        }
        psz_draw_dc_stepped_window(ren, lx, ly, lw, panel_h, (lw * 62) / 100, hdr_h, cut, hdr_txt);

        int ix = lx + fe_vw(vp, 16);
        int iw = lw - fe_vw(vp, 32);
        int cy = ly + hdr_h + 8;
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

    psz_draw_desktop_info_panel(ren, vp, prompts, plat, fe, info_page, 0, res_scale, fps_mode, confirm_south, gpu_tag);
    psz_draw_start_close_tab(ren, vp);

    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    const PszHintItem items[4] = {
        { ok_ic, "Select" }, { back_ic, "Close" },
        { PSZ_PROMPT_L, "Info Page" }, { PSZ_PROMPT_NORTH, "Port Settings (F1)" }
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

/* Format an integer with comma thousands separators (e.g. 1236 -> "1,236") */
static void psz_fmt_commas(char *dst, size_t cap, int32_t val) {
    char raw[24];
    int neg = 0;
    if (val < 0) { neg = 1; val = -val; }
    snprintf(raw, sizeof(raw), "%d", (int)val);
    int len = (int)strlen(raw);
    size_t oi = 0;
    if (neg && oi + 1 < cap) dst[oi++] = '-';
    for (int i = 0; i < len && oi + 1 < cap; i++) {
        if (i > 0 && ((len - i) % 3) == 0 && oi + 1 < cap) dst[oi++] = ',';
        dst[oi++] = raw[i];
    }
    dst[oi] = '\0';
}

/* Exact retail DS Mag stat progress bar colors from sprite/menu/obs_menulr.NCER + obs_btlcom.NCLR
 * (verified against ARM9 DAT_020f40c0 & DAT_020f415c in FUN_02089c30 / FUN_0208b444):
 *   Power = idx 65  (239,  66,  66) #ef4242 Coral Red
 *   Guard = idx 119 (132, 148, 255) #8494ff Periwinkle Blue
 *   Hit   = idx 230 (247, 247,  99) #f7f763 Lemon Yellow
 *   Mind  = idx 155 ( 90, 231, 165) #5ae7a5 Mint Green */
static const char *const k_psz_mag_stat_lbl[4] = { "Power", "Guard", "Hit", "Mind" };
static const uint8_t k_psz_mag_stat_col[4][3] = {
    { 239,  66,  66 },
    { 132, 148, 255 },
    { 247, 247,  99 },
    {  90, 231, 165 }
};

/* Retail-accurate MAG Stat Progress Bar (0..10 sub-level growth pips + live feed preview!).
 * Frame & fill colors sampled directly from retail DS sprite/menu/obs_menulr.NCER + obs_btlcom.NCLR:
 *   Outer halo (132,173,222), inner outline (0,0,0), track (99,90,90)
 *   Power=(239,66,66), Guard=(132,148,255), Hit=(247,247,99), Mind=(90,231,165). */
static void psz_draw_mag_progress_bar(SDL_Renderer *ren, int x, int y, int w, int h,
                                      int cur_bar, int delta, int max_bar,
                                      uint8_t r, uint8_t g, uint8_t b) {
    if (w <= 8 || h <= 4 || max_bar <= 0) return;
    if (cur_bar < 0) cur_bar = 0;
    if (cur_bar > max_bar) cur_bar = max_bar;
    int halo = (h >= 12) ? 2 : 1;
    int bw   = (h >= 12) ? 2 : 1;
    int cut  = (h >= 12) ? 3 : 2;

    /* Retail obs_menulr cell[0] housing: icy-blue outer rim -> crisp black border -> warm gray trough */
    psz_fill_chamfer(ren, x, y, w, h, cut, 132, 173, 222, 255);
    psz_fill_chamfer(ren, x + halo, y + halo, w - halo * 2, h - halo * 2,
                     cut > halo ? cut - halo : 1, 0, 0, 0, 255);
    int ix = x + halo + bw, iy = y + halo + bw;
    int iw = w - (halo + bw) * 2, ih = h - (halo + bw) * 2;
    if (iw <= 2 || ih <= 2) return;
    fe_fill_rect(ren, ix, iy, iw, ih, 99, 90, 90, 255);

    int gloss_h = (ih >= 6) ? (ih / 3) : 1;
    uint8_t lr = (r + 36 > 255) ? 255 : (uint8_t)(r + 36);
    uint8_t lg = (g + 36 > 255) ? 255 : (uint8_t)(g + 36);
    uint8_t lb = (b + 36 > 255) ? 255 : (uint8_t)(b + 36);

    if (delta < 0) {
        int rem = cur_bar + delta;
        if (rem < 0) rem = 0;
        int fw_rem = (iw * rem) / max_bar;
        int fw_cur = (iw * cur_bar) / max_bar;
        if (fw_rem > 0) {
            fe_fill_rect(ren, ix, iy, fw_rem, ih, r, g, b, 255);
            fe_fill_rect(ren, ix, iy, fw_rem, gloss_h, lr, lg, lb, 160);
        }
        if (fw_cur > fw_rem) {
            /* Dimmed retail crimson segment showing stat loss */
            fe_fill_rect(ren, ix + fw_rem, iy, fw_cur - fw_rem, ih, 181, 57, 57, 225);
            fe_fill_rect(ren, ix + fw_rem, iy, 1, ih, 255, 173, 181, 240);
        }
    } else {
        int fw_cur = (iw * cur_bar) / max_bar;
        if (fw_cur > 0) {
            fe_fill_rect(ren, ix, iy, fw_cur, ih, r, g, b, 255);
            fe_fill_rect(ren, ix, iy, fw_cur, gloss_h, lr, lg, lb, 160);
        }
        if (delta > 0) {
            int nxt = cur_bar + delta;
            if (nxt > max_bar) nxt = max_bar;
            int fw_nxt = (iw * nxt) / max_bar;
            if (fw_nxt > fw_cur) {
                /* Bright preview segment showing feed growth (gold shimmer if triggering +1 Lv!) */
                int level_up = (cur_bar + delta >= max_bar);
                uint8_t pr = level_up ? 255 : (uint8_t)((r + 255) / 2);
                uint8_t pg = level_up ? 238 : (uint8_t)((g + 255) / 2);
                uint8_t pb = level_up ? 108 : (uint8_t)((b + 255) / 2);
                fe_fill_rect(ren, ix + fw_cur, iy, fw_nxt - fw_cur, ih, pr, pg, pb, 245);
                fe_fill_rect(ren, ix + fw_cur, iy, 1, ih, 255, 255, 255, 245);
            }
        }
    }
}

/* Authentic PSZ Stepped-Tab Metallic Sky-Blue + White-Scanline Window!
 * Matches the DS HP/PP card, Party Cards, and port/ui_svg/window_hdr_9slice.svg:
 *   - Bold #1a2638 outer outline + crisp #ffffff inner bevel
 *   - Metallic sky-blue gradient outer shell (#96bce2 -> #bfd8f2 -> #8cb4dc -> #769ec8)
 *   - Stepped raised top-left title tab dropping at 45 deg onto the right shoulder
 *   - Inset crisp white/ice scanline content box (#f6fafe / #dfecf8, #5b7ea4 steel border)! */
static void psz_draw_dc_stepped_window(SDL_Renderer *ren, int x, int y, int w, int h,
                                       int tab_w, int tab_h, int cut, const char *title) {
    if (w < 40 || h < 40) return;
    if (tab_w > w - tab_h - cut - 12) tab_w = w - tab_h - cut - 12;
    if (tab_w < 64) tab_w = 64;
    int sc = (cut < 6) ? 6 : cut;

    /* Pass 0: drop shadow; Pass 1: #1a2638 dark outline; Pass 2: #ffffff crisp inner bevel;
     * Pass 3: metallic sky-blue outer shell (#96bce2..#769ec8) */
    for (int pass = 0; pass < 4; pass++) {
        int ox  = (pass == 0) ? 4 : 0;
        int oy  = (pass == 0) ? 5 : 0;
        int ins = (pass == 0) ? 0 : (pass == 1 ? 0 : (pass == 2 ? 2 : 4));
        if (pass == 0)      SDL_SetRenderDrawColor(ren, 12, 22, 38, 86);
        else if (pass == 1) SDL_SetRenderDrawColor(ren, 26, 38, 56, 255);
        else if (pass == 2) SDL_SetRenderDrawColor(ren, 255, 255, 255, 238);
        for (int dy = ins; dy < h - ins; dy++) {
            int lx = ins;
            int rx = w - ins;
            if (dy < sc + ins) {
                int d = (sc + ins) - dy;
                if (d > 0) lx += d;
            }
            if (dy >= h - sc - ins) {
                int d = dy - (h - sc - ins - 1);
                if (d > 0) { lx += d; rx -= d; }
            }
            if (dy < tab_h + ins) {
                int ramp = (dy > ins) ? (dy - ins) : 0;
                int tr = tab_w - ins + ramp;
                if (dy < sc / 2 + ins) {
                    int tc = (sc / 2 + ins) - dy;
                    tr -= tc;
                }
                if (tr < rx) rx = tr;
            } else if (dy < tab_h + sc + ins) {
                int d = (tab_h + sc + ins) - dy;
                if (d > 0) rx -= d;
            }
            if (rx > lx) {
                if (pass == 3) {
                    uint8_t fr, fg, fb;
                    psz_frame_grad_rgb(dy, h, &fr, &fg, &fb);
                    SDL_SetRenderDrawColor(ren, fr, fg, fb, 248);
                }
                SDL_Rect row = { x + ox + lx, y + oy + dy, rx - lx, 1 };
                SDL_RenderFillRect(ren, &row);
            }
        }
    }

    /* Inset crisp white-ice scanline content box (matches window_hdr_9slice.svg & DS HP/PP card!) */
    int pad_x = (w >= 260) ? 10 : 8;
    int pad_b = (h >= 120) ? 10 : 7;
    int in_y  = y + tab_h + 4;
    int in_h  = (y + h - pad_b) - in_y;
    if (in_h > 12 && w > pad_x * 2 + 8) {
        int bcut = (sc > 4) ? (sc - 3) : 3;
        psz_fill_scanline_inset(ren, x + pad_x, in_y, w - pad_x * 2, in_h, 0, bcut);
    }

    /* Bold white-outlined PSZ title tucked inside the raised metallic sky-blue header tab */
    if (title && title[0]) {
        int px_h = (tab_h * 66) / 100;
        if (px_h < 14) px_h = 14;
        int tx = x + sc + 8;
        int ty = y + (tab_h - px_h) / 2 + 2;
        psz_hd_draw_outlined_bold(ren, tx, ty, px_h, 250, 253, 255, title);
    }
}

/* Authentic PSZ Full-Width Bottom Chamfered Metallic Sky-Blue + White-Scanline Description & Controls Bar */
static void psz_draw_dc_desc_bar(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                 int plat, const char *desc, const PszHintItem *items, int count) {
    int mx = fe_vx(vp, 14);
    int bw = vp.w - (mx - vp.x) * 2;
    int bh = fe_vh(vp, 66);
    if (bh < 56) bh = 56;
    int by = vp.y + vp.h - bh - fe_vh(vp, 10);
    int cut = (bh >= 64) ? 10 : 7;

    /* Metallic sky-blue outer shell + #1a2638 outline + #ffffff bevel + inset white scanline box */
    psz_fill_chamfer(ren, mx + 3, by + 4, bw, bh, cut, 12, 22, 38, 88);
    psz_fill_chamfer(ren, mx, by, bw, bh, cut, 26, 38, 56, 255);
    psz_fill_chamfer(ren, mx + 2, by + 2, bw - 4, bh - 4, cut > 2 ? cut - 2 : 1, 255, 255, 255, 238);
    for (int dy = 4; dy < bh - 4; dy++) {
        int c = 0;
        if (dy < cut + 4) c = (cut + 4) - dy;
        else if (dy >= bh - cut - 4) c = dy - (bh - cut - 5);
        int lx = mx + 4 + c, rw = bw - (4 + c) * 2;
        if (rw <= 0) continue;
        uint8_t fr, fg, fb;
        psz_frame_grad_rgb(dy, bh, &fr, &fg, &fb);
        SDL_SetRenderDrawColor(ren, fr, fg, fb, 248);
        SDL_Rect row = { lx, by + dy, rw, 1 };
        SDL_RenderFillRect(ren, &row);
    }
    psz_fill_scanline_inset(ren, mx + 10, by + 7, bw - 20, bh - 14, cut > 5 ? cut - 4 : 3, cut > 5 ? cut - 4 : 3);

    int pad_x = fe_vw(vp, 22);
    int dpx = fe_spx(vp, 16);
    int top_y = by + (bh * 14) / 100;
    if (desc && desc[0]) {
        psz_hd_draw_text(ren, mx + pad_x, top_y, dpx, 16, 24, 38, 255, desc);
    }

    /* Bottom prompt row inside the white scanline bar */
    int ic = fe_spx(vp, 18);
    int ppx = fe_spx(vp, 14);
    int row_y = by + bh - ic - (bh * 14) / 100;
    int cx = mx + pad_x;
    for (int i = 0; i < count; i++) {
        if (cx + ic > mx + bw - pad_x) break;
        if (items[i].icon >= 0 && items[i].icon < 8 && prompts) {
            psz_draw_prompt_icon(ren, prompts, plat, items[i].icon, cx, row_y, ic);
            cx += ic + 7;
        }
        psz_hd_draw_text(ren, cx, row_y + (ic - ppx) / 2, ppx, 20, 32, 52, 255, items[i].label);
        cx += psz_hd_text_width(ppx, items[i].label) + fe_vw(vp, 22);
    }
}

/* Native Mock 2 Single-Screen Submenus: Action Palette (HUD[3]), Items (HUD[4]), Equip (HUD[5]),
 * Mags (HUD[6]), Techniques (HUD[11]), Save (HUD[12]).
 * Uses the exact same 9-slice icy-blue chamfered PSZ windows, smooth orange selection bars,
 * authentic DS pixel-art top-left Status Card, angled royal-blue Section Banner, original DS icons,
 * and Dreamcast-inspired Mag Feed colored stat progress bars + bottom description bar! */
static void psz_draw_desktop_native_submenu(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                            SDL_Texture *act_icons[2], SDL_Texture *menu_icons,
                                            int plat, int confirm_south, const PszFrontendUiState *fe,
                                            const PszSubmenuUiState *sub, int info_page,
                                            int res_scale, int fps_mode, const char *gpu_tag) {
    if (!ren || !fe || !sub || !sub->active) return;
    (void)res_scale; (void)fps_mode; (void)gpu_tag;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    PszUiSkin *sk = psz_ui_skin_get(ren);
    int cut = (vp.h >= 620) ? 10 : 7;

    /* 1. Top-Left Status Card & Top-Right Section Banner (omitted on Mag Feed to match Image 1's clean open layout!) */
    if (sub->hud_id != 6) {
        psz_draw_desktop_status_card(ren, vp, fe);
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
        psz_draw_dc_stepped_window(ren, lx, ly, lw, set_h, (lw * 56) / 100, hdr_h, cut, "Set Actions");
        {
            const char *mode_lbl = sub->pal_in_list ? "Editing" : "Select Slot";
            int mlw = psz_hd_text_width(hdr_px - 3, mode_lbl);
            psz_hd_draw_text(ren, lx + lw - mlw - fe_vw(vp, 14), ly + hdr_h + 6,
                             hdr_px - 3, sub->pal_in_list ? 176 : 42, sub->pal_in_list ? 96 : 82,
                             sub->pal_in_list ? 12 : 136, 255, mode_lbl);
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
        {
            int total_rows = (sub->pal_list_count + 3) / 4;
            if (total_rows < 1) total_rows = 1;
            int cur_row = (sub->pal_list_cur / 4) + 1;
            char atitle[32];
            snprintf(atitle, sizeof(atitle), "Action List (%d/%d)", cur_row, total_rows);
            psz_draw_dc_stepped_window(ren, lx, lst_y, lw, lst_h, (lw * 66) / 100, hdr_h, cut, atitle);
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

        /* 1. Left Unified Stepped PSZ Window (Categories or Element/Effect List with original DS icons) */
        psz_draw_dc_stepped_window(ren, lx, ly, lw, lh, (lw * 62) / 100, hdr_h, cut,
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

        psz_draw_dc_stepped_window(ren, lx, ly, lw, lh, (lw * 54) / 100, hdr_h, cut, "Save Game");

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

        int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
        int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
        const PszHintItem items[3] = {
            { ok_ic, "Confirm" }, { back_ic, "Back" }, { PSZ_PROMPT_START, "Close" }
        };
        psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 3);
        return;
    }

    /* ---- MAGS SUBMENU (HUD[6]): Dreamcast Image 1 Layout in PSZ Icy-Blue Colors! ---- */
    if (sub->hud_id == 6) {
        int is_feed = (sub->sub_state == 6 || sub->sub_state == 8);
        int desc_h = fe_vh(vp, 64);
        if (desc_h < 54) desc_h = 54;
        int bottom_lim = vp.y + vp.h - desc_h - fe_vh(vp, 18);

        int lx = fe_vx(vp, 18);
        int ly = fe_vy(vp, 22);
        int lw = fe_vw(vp, is_feed ? 416 : 368);
        if (lw < 300) lw = 300;
        int lh = fe_vh(vp, 344);
        if (ly + lh > bottom_lim - fe_vh(vp, 12)) lh = bottom_lim - ly - fe_vh(vp, 12);
        if (lh < 236) lh = 236;
        int hdr_h = fe_vh(vp, 34);
        if (hdr_h < 28) hdr_h = 28;

        /* 1. Left Stepped-Tab Window: "Feed Items" / "Select Mag" (exact Image 1 silhouette!) */
        psz_draw_dc_stepped_window(ren, lx, ly, lw, lh, (lw * 46) / 100, hdr_h, cut,
                                   is_feed ? "Feed Items" : (sub->list_title[0] ? sub->list_title : "Select Mag"));

        int ix = lx + fe_vw(vp, 16);
        int iw = lw - fe_vw(vp, 32);
        int cy = ly + hdr_h + fe_vh(vp, 10);

        /* Clean Airy 4-Tab Bar (Golden yellow active pill + clean royal-blue inactive text like Image 1!) */
        if (sub->tab_count > 0) {
            int tab_h = fe_vh(vp, 26);
            if (tab_h < 22) tab_h = 22;
            int gap = 6;
            int tw = (iw - gap * (sub->tab_count - 1)) / sub->tab_count;
            int tpx = (tab_h * 64) / 100;
            if (tpx < 12) tpx = 12;
            for (int ti = 0; ti < sub->tab_count; ti++) {
                int tx = ix + ti * (tw + gap);
                int act = (ti == sub->active_tab);
                if (act) {
                    fe_fill_rect(ren, tx, cy, tw, tab_h, 244, 194, 34, 255);
                    fe_fill_rect(ren, tx + 1, cy + 1, tw - 2, tab_h / 2, 255, 224, 96, 170);
                    fe_draw_rect(ren, tx, cy, tw, tab_h, 186, 124, 16, 255);
                }
                const char *tl = sub->tab_labels[ti];
                int lw_t = psz_hd_text_width(tpx, tl);
                psz_hd_draw_text(ren, tx + (tw - lw_t) / 2, cy + (tab_h - tpx) / 2, tpx,
                                 act ? 20 : 28, act ? 22 : 94, act ? 30 : 186, 255, tl);
            }
            cy += tab_h + fe_vh(vp, 8);
        }

        /* Bottom Footer inside Left Window: "Item Pack 23/40    1,236 Meseta" (exact Image 1 footer!) */
        int foot_h = fe_vh(vp, 26);
        if (foot_h < 22) foot_h = 22;
        int foot_y = ly + lh - foot_h - fe_vh(vp, 8);
        fe_fill_rect(ren, ix, foot_y - 3, iw, 1, 140, 174, 208, 175);
        {
            int fpx = fe_spx(vp, 15);
            int fy_t = foot_y + (foot_h - fpx) / 2;
            char pbuf[32], mbuf[24], mline[36];
            if (sub->bag_cap > 0) snprintf(pbuf, sizeof(pbuf), "Item Pack %d/%d", sub->bag_used, sub->bag_cap);
            else snprintf(pbuf, sizeof(pbuf), "Mags: %d", sub->item_count);
            psz_hd_draw_text(ren, ix + 4, fy_t, fpx, 28, 92, 178, 255, pbuf);
            psz_fmt_commas(mbuf, sizeof(mbuf), fe->play_meseta);
            snprintf(mline, sizeof(mline), "%s Meseta", mbuf);
            int mw = psz_hd_text_width(fpx, mline);
            psz_hd_draw_text(ren, ix + iw - mw - 4, fy_t, fpx, 28, 92, 178, 255, mline);
        }

        /* Scrollable Item / Mag List */
        int list_h = (foot_y - 6) - cy;
        int row_h = fe_vh(vp, 33);
        if (row_h < 26) row_h = 26;
        int max_vis = list_h / row_h;
        if (max_vis < 4) max_vis = 4;
        if (max_vis > 10) max_vis = 10;

        int need_sb = (sub->item_count > max_vis);
        int sb_w = need_sb ? 12 : 0;
        int list_w = iw - (need_sb ? (sb_w + 6) : 0);

        if (sub->item_count <= 0) {
            int epx = fe_spx(vp, 14);
            psz_hd_draw_text(ren, ix + 10, cy + 12, epx, 84, 108, 136, 255,
                             is_feed ? "No feedable items here." : "No Mags in pack.");
        } else {
            int top = 0;
            if (sub->sel >= max_vis) top = sub->sel - max_vis + 1;
            if (top > sub->item_count - max_vis) top = sub->item_count - max_vis;
            if (top < 0) top = 0;

            int any_badge = 0;
            for (int vi = 0; vi < max_vis && (top + vi) < sub->item_count; vi++) {
                int ri = (top + vi) - sub->row_base;
                if (ri >= 0 && ri < sub->row_count && sub->rows[ri].status_badge != 0) { any_badge = 1; break; }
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

            if (need_sb) {
                int sbx = ix + list_w + 6;
                int sbh = max_vis * row_h;
                psz_fill_chamfer(ren, sbx, cy, sb_w, sbh, 3, 206, 226, 244, 220);
                psz_draw_chamfer_border(ren, sbx, cy, sb_w, sbh, 3, 114, 148, 184, 230);
                int th = (sbh * max_vis) / sub->item_count;
                if (th < 22) th = 22;
                int max_top = sub->item_count - max_vis;
                int ty = cy + 2 + ((sbh - th - 4) * top) / (max_top > 0 ? max_top : 1);
                psz_fill_chamfer(ren, sbx + 2, ty, sb_w - 4, th, 2, 118, 158, 198, 248);
            }
        }

        /* 2. Right Stepped-Tab Window: Mag Status Panel ("Othel") with 4 Colored Progress Bars (exact Image 1!) */
        if (sub->detail_valid && sub->mag_active) {
            int dw = fe_vw(vp, 336);
            if (dw < 264) dw = 264;
            int dh = fe_vh(vp, 324);
            if (dh > bottom_lim - fe_vy(vp, 64)) dh = bottom_lim - fe_vy(vp, 64);
            if (dh < 244) dh = 244;
            int dx = vp.x + vp.w - dw - fe_vw(vp, 18);
            int dy = bottom_lim - dh;
            int m_hdr = fe_vh(vp, 34);
            if (m_hdr < 28) m_hdr = 28;

            psz_draw_dc_stepped_window(ren, dx, dy, dw, dh, (dw * 56) / 100, m_hdr, cut,
                                       sub->detail_name[0] ? sub->detail_name : "Mag");

            int mx = dx + fe_vw(vp, 18);
            int mw = dw - fe_vw(vp, 36);
            int my = dy + m_hdr + fe_vh(vp, 10);
            int m_foot_h = fe_vh(vp, 30);
            int m_foot_y = dy + dh - m_foot_h - fe_vh(vp, 8);
            int mag_pg = (info_page & 1);
            int lbl_px = fe_spx(vp, 17);
            int val_px = fe_spx(vp, 17);

            if (mag_pg == 0) {
                /* PAGE 1/2: Lv + Power/Guard/Hit/Mind colored progress bars + Hungry */
                int any_lvup = 0;
                for (int si = 0; si < 4; si++) {
                    if (sub->mag_stat_delta[si] > 0 && sub->mag_stat_bar[si] + sub->mag_stat_delta[si] >= 10 && sub->mag_lv < 100) {
                        any_lvup++;
                    }
                }
                char lvbuf[24];
                if (any_lvup > 0) snprintf(lvbuf, sizeof(lvbuf), "%d (+%d)", sub->mag_lv, any_lvup);
                else snprintf(lvbuf, sizeof(lvbuf), "%d", sub->mag_lv);
                psz_hd_draw_text(ren, mx, my, lbl_px, 28, 94, 186, 255, "Lv");
                int lvw = psz_hd_text_width(val_px, lvbuf);
                psz_hd_draw_text(ren, mx + mw - lvw, my, val_px,
                                 any_lvup > 0 ? 18 : 18, any_lvup > 0 ? 142 : 24, any_lvup > 0 ? 64 : 38, 255, lvbuf);
                my += lbl_px + fe_vh(vp, 8);

                int hungry_h = lbl_px + fe_vh(vp, 12);
                int bars_avail = (m_foot_y - hungry_h - fe_vh(vp, 4)) - my;
                int slot_h = bars_avail / 4;
                if (slot_h < 34) slot_h = 34;
                int bar_h = fe_vh(vp, 13);
                if (bar_h < 10) bar_h = 10;
                if (bar_h > 18) bar_h = 18;

                for (int si = 0; si < 4; si++) {
                    int sy = my + si * slot_h;
                    int slv = sub->mag_stat_lv[si];
                    int sbar = sub->mag_stat_bar[si];
                    int sdel = is_feed ? sub->mag_stat_delta[si] : 0;
                    int lv_up = (sdel > 0 && sbar + sdel >= 10 && sub->mag_lv < 100);

                    psz_hd_draw_text(ren, mx, sy, lbl_px, 28, 94, 186, 255, k_psz_mag_stat_lbl[si]);

                    char vbuf[28];
                    if (lv_up) snprintf(vbuf, sizeof(vbuf), "%d +1", slv);
                    else if (sdel > 0) snprintf(vbuf, sizeof(vbuf), "%d (+)", slv);
                    else if (sdel < 0) snprintf(vbuf, sizeof(vbuf), "%d (-)", slv);
                    else snprintf(vbuf, sizeof(vbuf), "%d", slv);
                    int vw = psz_hd_text_width(val_px, vbuf);
                    uint8_t vr = lv_up ? 16 : (sdel > 0 ? 57 : (sdel < 0 ? 239 : 18));
                    uint8_t vg = lv_up ? 148 : (sdel > 0 ? 173 : (sdel < 0 ? 66 : 24));
                    uint8_t vb = lv_up ? 64 : (sdel > 0 ? 66 : (sdel < 0 ? 66 : 38));
                    psz_hd_draw_text(ren, mx + mw - vw, sy, val_px, vr, vg, vb, 255, vbuf);

                    int by_bar = sy + lbl_px + fe_vh(vp, 4);
                    psz_draw_mag_progress_bar(ren, mx, by_bar, mw, bar_h, sbar, sdel, 10,
                                              k_psz_mag_stat_col[si][0], k_psz_mag_stat_col[si][1], k_psz_mag_stat_col[si][2]);
                }

                /* Hungry: Yes (green) / No (red) */
                int hy = m_foot_y - lbl_px - fe_vh(vp, 8);
                psz_hd_draw_text(ren, mx, hy, lbl_px, 28, 94, 186, 255, "Hungry");
                const char *htxt = sub->mag_hungry ? "Yes" : "No";
                int hw = psz_hd_text_width(val_px, htxt);
                psz_hd_draw_text(ren, mx + mw - hw, hy, val_px,
                                 sub->mag_hungry ? 24 : 186, sub->mag_hungry ? 148 : 44, sub->mag_hungry ? 62 : 50, 255, htxt);
            } else {
                /* PAGE 2/2: Lv, Sync gauge, Photon Blast, Nature, Hungry */
                int row_step = fe_vh(vp, 40);
                char buf[32];

                psz_hd_draw_text(ren, mx, my, lbl_px, 28, 94, 186, 255, "Lv");
                snprintf(buf, sizeof(buf), "%d", sub->mag_lv);
                psz_hd_draw_text(ren, mx + mw - psz_hd_text_width(val_px, buf), my, val_px, 18, 24, 38, 255, buf);
                my += fe_vh(vp, 28);

                psz_hd_draw_text(ren, mx, my, lbl_px, 28, 94, 186, 255, "Sync");
                snprintf(buf, sizeof(buf), "%d%%", sub->mag_sync);
                psz_hd_draw_text(ren, mx + mw - psz_hd_text_width(val_px, buf), my, val_px, 18, 24, 38, 255, buf);
                psz_draw_mag_progress_bar(ren, mx, my + lbl_px + 4, mw, fe_vh(vp, 12),
                                          sub->mag_sync, 0, 100, 68, 198, 246);
                my += row_step + fe_vh(vp, 10);

                psz_hd_draw_text(ren, mx, my, lbl_px, 28, 94, 186, 255, "Photon Blast");
                const char *pb = sub->mag_pb_name[0] ? sub->mag_pb_name : "None";
                psz_hd_draw_text(ren, mx + mw - psz_hd_text_width(val_px, pb), my, val_px, 18, 24, 38, 255, pb);
                fe_fill_rect(ren, mx, my + lbl_px + 8, mw, 1, 152, 184, 214, 175);
                my += row_step;

                psz_hd_draw_text(ren, mx, my, lbl_px, 28, 94, 186, 255, "Nature");
                const char *nt = sub->mag_nature_name[0] ? sub->mag_nature_name : "None";
                psz_hd_draw_text(ren, mx + mw - psz_hd_text_width(val_px, nt), my, val_px, 18, 24, 38, 255, nt);
                fe_fill_rect(ren, mx, my + lbl_px + 8, mw, 1, 152, 184, 214, 175);

                int hy = m_foot_y - lbl_px - fe_vh(vp, 8);
                psz_hd_draw_text(ren, mx, hy, lbl_px, 28, 94, 186, 255, "Hungry");
                const char *htxt = sub->mag_hungry ? "Yes" : "No";
                psz_hd_draw_text(ren, mx + mw - psz_hd_text_width(val_px, htxt), hy, val_px,
                                 sub->mag_hungry ? 24 : 186, sub->mag_hungry ? 148 : 44, sub->mag_hungry ? 62 : 50, 255, htxt);
            }

            /* Bottom [L]  1/2  [R] Page Control Row (crisp dark square caps like Image 1!) */
            {
                int cap = fe_spx(vp, 22);
                int py_mid = m_foot_y + m_foot_h / 2;
                int ppx = fe_spx(vp, 15);
                const char *pgs = mag_pg ? "2/2" : "1/2";
                int pw_t = psz_hd_text_width(ppx, pgs);
                if (prompts) {
                    psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_L, mx, py_mid - cap / 2, cap);
                    psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_R, mx + mw - cap, py_mid - cap / 2, cap);
                }
                psz_hd_draw_text(ren, mx + (mw - pw_t) / 2, py_mid - ppx / 2, ppx, 28, 94, 186, 255, pgs);
            }
        }

        /* 3. Floating Action Popup (Feed / Equip) when selecting a Mag */
        if (sub->popup_mode == 1) {
            int pw = fe_vw(vp, 176);
            if (pw < 156) pw = 156;
            int phdr = fe_vh(vp, 28);
            if (phdr < 24) phdr = 24;
            int prow_h = fe_vh(vp, 32);
            if (prow_h < 26) prow_h = 26;
            int ph = phdr + sub->popup_count * prow_h + fe_vh(vp, 18);
            int px = lx + lw + fe_vw(vp, 10);
            int py = ly + hdr_h + fe_vh(vp, 24);
            psz_draw_dc_stepped_window(ren, px, py, pw, ph, (pw * 66) / 100, phdr, 8,
                                       sub->popup_title[0] ? sub->popup_title : "Mag Action");
            int p_ix = px + 12, p_iw = pw - 24, p_cy = py + phdr + 8;
            for (int pi = 0; pi < sub->popup_count; pi++) {
                psz_draw_glass_row(ren, p_ix, p_cy + pi * prow_h, p_iw, prow_h, 3, 2,
                                   sub->popup_cursor == pi, !sub->popup_enabled[pi],
                                   sub->popup_labels[pi], "", 0);
            }
        }

        /* 4. Full-Width Bottom Description & Prompts Bar (exact Image 1!) */
        int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
        int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
        if (is_feed) {
            const PszHintItem items[4] = {
                { ok_ic, "Feed" }, { back_ic, "Back" },
                { PSZ_PROMPT_L, "Mag Page" }, { PSZ_PROMPT_START, "Close" }
            };
            psz_draw_dc_desc_bar(ren, vp, prompts, plat,
                                 sub->detail_desc[0] ? sub->detail_desc : "Select an item to feed your Mag.",
                                 items, 4);
        } else {
            const PszHintItem items[4] = {
                { ok_ic, "OK" }, { back_ic, "Back" },
                { PSZ_PROMPT_L, "Mag Page" }, { PSZ_PROMPT_START, "Close" }
            };
            psz_draw_dc_desc_bar(ren, vp, prompts, plat,
                                 sub->detail_desc[0] ? sub->detail_desc : "Select a Mag to feed or equip.",
                                 items, 4);
        }
        return;
    }

    /* ---- ITEMS (4) / EQUIP (5) ---- */
    int lx = fe_vx(vp, 6);
    int ly = fe_vy(vp, 108);
    int lw = fe_vw(vp, 324);
    if (lw < 256) lw = 256;
    int desc_bar_h = fe_vh(vp, 62);
    if (desc_bar_h < 52) desc_bar_h = 52;
    int lh = (vp.y + vp.h - desc_bar_h - fe_vh(vp, 16)) - ly;
    if (lh > fe_vh(vp, 356)) lh = fe_vh(vp, 356);
    if (lh < 220) lh = 220;
    int hdr_h = fe_vh(vp, 32);
    if (hdr_h < 26) hdr_h = 26;

    /* Left Unified Stepped PSZ Window (Items / Equip) */
    psz_draw_dc_stepped_window(ren, lx, ly, lw, lh, (lw * 58) / 100, hdr_h, cut,
                               sub->list_title[0] ? sub->list_title : sub->title);

    int ix = lx + fe_vw(vp, 16);
    int iw = lw - fe_vw(vp, 32);
    int cy = ly + hdr_h + fe_vh(vp, 8);

    /* Unified 4-Tab Bar (matching Mag Feed & Shops!) */
    if (sub->tab_count > 0) {
        int tab_h = fe_vh(vp, 26);
        if (tab_h < 22) tab_h = 22;
        const char *tlbls[8];
        int tc = sub->tab_count < 8 ? sub->tab_count : 8;
        for (int ti = 0; ti < tc; ti++) tlbls[ti] = sub->tab_labels[ti];
        psz_draw_tab_bar(ren, ix, cy, iw, tab_h, tlbls, tc, sub->active_tab);
        cy += tab_h + fe_vh(vp, 6);
    }

    /* Bottom Footer inside Left Window: Item Pack X/40 + Meseta (Image 1 style!) */
    int foot_h = fe_vh(vp, 22);
    if (foot_h < 18) foot_h = 18;
    int foot_y = ly + lh - foot_h - fe_vh(vp, 8);
    fe_fill_rect(ren, ix, foot_y - 3, iw, 1, 140, 174, 208, 185);
    {
        int fpx = fe_spx(vp, 11);
        int fy_t = foot_y + (foot_h - fpx) / 2;
        char pbuf[32], mbuf[24], mline[36];
        if (sub->bag_cap > 0) snprintf(pbuf, sizeof(pbuf), "Item Pack %d/%d", sub->bag_used, sub->bag_cap);
        else pbuf[0] = '\0';
        if (pbuf[0]) psz_hd_draw_text(ren, ix + 4, fy_t, fpx, 32, 82, 154, 255, pbuf);
        psz_fmt_commas(mbuf, sizeof(mbuf), fe->play_meseta);
        snprintf(mline, sizeof(mline), "%s Meseta", mbuf);
        int mw = psz_hd_text_width(fpx, mline);
        psz_hd_draw_text(ren, ix + iw - mw - 4, fy_t, fpx, 32, 82, 154, 255, mline);
    }

    /* Scrollable Item / Equip List */
    int list_bottom = foot_y - 5;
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

    /* Right Detail Card positioned cleanly above the full-width bottom Description Bar */
    if (sub->detail_valid) {
        int dw = fe_vw(vp, 356);
        int dh = fe_vh(vp, sub->mag_active ? 290 : 250);
        int dx = vp.x + vp.w - dw - fe_vw(vp, 12);
        int dy = (vp.y + vp.h - desc_bar_h - fe_vh(vp, 16)) - dh;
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

        /* Live Stats: Colored MAG Progress Bars when inspecting a Mag, otherwise RPG stats + upgrade deltas */
        if (sub->mag_active) {
            int mpx = fe_spx(vp, 12);
            char lvbuf[24];
            snprintf(lvbuf, sizeof(lvbuf), "Lv %d  |  Sync %d%%", sub->mag_lv, sub->mag_sync);
            psz_hd_draw_text(ren, d_ix + 2, d_y, mpx, 32, 82, 154, 255, lvbuf);
            const char *htxt = sub->mag_hungry ? "Hungry: Yes" : "Hungry: No";
            psz_hd_draw_text(ren, d_ix + d_iw - psz_hd_text_width(mpx, htxt) - 2, d_y, mpx,
                             sub->mag_hungry ? 24 : 186, sub->mag_hungry ? 142 : 44, sub->mag_hungry ? 62 : 50, 255, htxt);
            d_y += mpx + 6;
            int avail_mh = (dy + dh - fe_vh(vp, 10)) - d_y;
            int msh = avail_mh / 4;
            if (msh < 22) msh = 22;
            int mbar_h = fe_vh(vp, 9);
            if (mbar_h < 7) mbar_h = 7;
            for (int si = 0; si < 4; si++) {
                int sy = d_y + si * msh;
                char vbuf[12];
                snprintf(vbuf, sizeof(vbuf), "%d", sub->mag_stat_lv[si]);
                psz_hd_draw_text(ren, d_ix + 2, sy, mpx, 32, 82, 154, 255, k_psz_mag_stat_lbl[si]);
                psz_hd_draw_text(ren, d_ix + d_iw - psz_hd_text_width(mpx, vbuf) - 2, sy, mpx, 18, 24, 38, 255, vbuf);
                psz_draw_mag_progress_bar(ren, d_ix + 2, sy + mpx + 2, d_iw - 4, mbar_h,
                                          sub->mag_stat_bar[si], 0, 10,
                                          k_psz_mag_stat_col[si][0], k_psz_mag_stat_col[si][1], k_psz_mag_stat_col[si][2]);
            }
        } else if (sub->stat_count > 0) {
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
        psz_draw_dc_stepped_window(ren, px, py, pw, ph, (pw * 66) / 100, phdr, 8,
                                   sub->popup_title[0] ? sub->popup_title : "Action");
        int p_ix = px + 12;
        int p_iw = pw - 24;
        int p_cy = py + phdr + 8;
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

    /* Bottom Full-Width Description & Prompts Bar (Dreamcast Image 1 style in PSZ colors!) */
    int ok_ic   = confirm_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = confirm_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    if (sub->tab_count > 0) {
        const PszHintItem items[4] = {
            { ok_ic, "OK" }, { back_ic, "Back" },
            { PSZ_PROMPT_L, "Next list" }, { PSZ_PROMPT_START, "Close" }
        };
        psz_draw_dc_desc_bar(ren, vp, prompts, plat, sub->detail_desc, items, 4);
    } else {
        const PszHintItem items[3] = {
            { ok_ic, "OK" }, { back_ic, "Back" }, { PSZ_PROMPT_START, "Close" }
        };
        psz_draw_dc_desc_bar(ren, vp, prompts, plat, sub->detail_desc, items, 3);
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
    int ch = fe_vh(vp, 214);
    int cx = vp.x + (vp.w - cw) / 2;
    int cy = vp.y + vp.h - ch - fe_vh(vp, 48);
    int cut = (vp.h >= 600) ? 10 : 7;
    int hdr_h = fe_vh(vp, 32);
    if (hdr_h < 26) hdr_h = 26;
    const char *hdr = (fe->hud_id == 16) ? "Quest Notice" : "Message Pack";

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    psz_draw_dc_stepped_window(ren, cx, cy, cw, ch, (cw * 44) / 100, hdr_h, cut, hdr);

    int pad = fe_vw(vp, 18);
    int bx = cx + pad;
    int by = cy + hdr_h + fe_vh(vp, 12);
    int bw = cw - pad * 2;
    int px_h = fe_spx(vp, 16);
    const char *src = fe->msg_text[0] ? fe->msg_text : "Reading data...";
    fe_draw_hd_wrapped(ren, bx, by, bw, px_h, 5, 5, 20, 30, 48, 255, src);

    int eff_south = (plat == PSZ_PROMPT_PLAT_KB) ? 1 : confirm_south;
    int ok_ic   = eff_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = eff_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    const PszHintItem items[2] = { { ok_ic, "Continue" }, { back_ic, "Close" } };
    psz_draw_floating_prompt_bar(ren, vp, prompts, plat, items, 2);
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
    int cy = vp.y + (vp.h - ch) / 2 + fe_vh(vp, 20);
    int hdr_h = fe_vh(vp, 32);
    if (hdr_h < 26) hdr_h = 26;

    psz_draw_dc_stepped_window(ren, cx, cy, cw, ch, (cw * 48) / 100, hdr_h, cut,
                               is_choice ? "Return to City" : "Incapacitated");

    int pad = fe_vw(vp, 18);
    int bx = cx + pad;
    int by = cy + hdr_h + fe_vh(vp, 12);
    int bw = cw - pad * 2;
    int px_h = fe_spx(vp, 16);
    const char *src = fe->msg_text[0] ? fe->msg_text
                                      : (is_choice ? "Return to the city?" : "You have fallen!");
    fe_draw_hd_wrapped(ren, bx, by, bw, px_h, 5, 3, 20, 30, 48, 255, src);

    /* Yes / No unified PSZ orange-highlight rows when in Return-to-City confirmation state */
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
        int row_h = fe_vh(vp, 32);
        if (row_h < 26) row_h = 26;
        int ry0 = cy + ch - row_h * 2 - fe_vh(vp, 14);
        int sel = (fe->cursor == 1) ? 1 : 0;
        for (int i = 0; i < 2; i++) {
            psz_draw_glass_row(ren, bx, ry0 + i * row_h, bw, row_h, 4, 2, i == sel, 0, labels[i], "", 0);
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

/* Subtle Map Toggle key badge tucked cleanly on the top-right radar corner (unified PSZ icy-blue!) */
static void psz_draw_desktop_radar_badge(SDL_Renderer *ren, SDL_Rect dst_rad,
                                         SDL_Texture *prompts[4][8], int plat) {
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    if (plat == PSZ_PROMPT_PLAT_KB) {
        const char *lbl = "M";
        int bw = 20, bh = 18;
        int bx = dst_rad.x + 6;
        int by = dst_rad.y + dst_rad.h - bh - 5;
        psz_fill_chamfer(ren, bx, by, bw, bh, 3, 34, 58, 92, 245);
        psz_fill_chamfer(ren, bx + 1, by + 1, bw - 2, bh - 2, 2, 218, 236, 250, 242);
        int tw = psz_hd_text_width(11, lbl);
        psz_hd_draw_text(ren, bx + (bw - tw) / 2, by + (bh - 11) / 2, 11, 20, 32, 52, 255, lbl);
    } else {
        int sz = 16;
        int bx = dst_rad.x + 6;
        int by = dst_rad.y + dst_rad.h - sz - 5;
        psz_fill_chamfer(ren, bx - 2, by - 2, sz + 4, sz + 4, 3, 34, 58, 92, 235);
        psz_fill_chamfer(ren, bx - 1, by - 1, sz + 2, sz + 2, 2, 218, 236, 250, 236);
        psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_SELECT, bx, by, sz);
    }
}

/* Crisp flat-top scanline-filled hexagon centered at (cx, cy) with half-width rx and half-height ry */
static void psz_fill_hex(SDL_Renderer *ren, int cx, int cy, int rx, int ry,
                         uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (rx <= 1 || ry <= 1) return;
    SDL_SetRenderDrawColor(ren, r, g, b, a);
    int flat_hw = (rx + 1) / 2;
    for (int dy = -ry; dy <= ry; dy++) {
        int ady = dy < 0 ? -dy : dy;
        int hw = rx - ((rx - flat_hw) * ady) / ry;
        if (hw > 0) {
            SDL_Rect row = { cx - hw, cy + dy, hw * 2 + 1, 1 };
            SDL_RenderFillRect(ren, &row);
        }
    }
}

/* Crisp speech bubble with "..." icon inside the Top (North) Visual Chat hex */
static void psz_draw_chat_bubble_icon(SDL_Renderer *ren, int cx, int cy, int sz,
                                      uint8_t r, uint8_t g, uint8_t b) {
    int bw = (sz * 78) / 100;
    int bh = (sz * 54) / 100;
    if (bw < 14) bw = 14;
    if (bh < 10) bh = 10;
    int bx = cx - bw / 2;
    int by = cy - bh / 2 - (sz / 14);
    int cut = (bh >= 18) ? 4 : 2;
    /* Bubble body + dark inner well + speech tail */
    psz_fill_chamfer(ren, bx, by, bw, bh, cut, r, g, b, 255);
    int pad = (bh >= 18) ? 3 : 2;
    psz_fill_chamfer(ren, bx + pad, by + pad, bw - pad * 2, bh - pad * 2, cut > 1 ? cut - 1 : 1, 16, 22, 36, 255);
    /* Tail triangle bottom-left */
    int tx = bx + (bw * 26) / 100;
    int ty = by + bh - 1;
    int th = (sz * 18) / 100;
    if (th < 4) th = 4;
    for (int i = 0; i < th; i++) {
        int tw = th - i;
        fe_fill_rect(ren, tx, ty + i, tw + 1, 1, r, g, b, 255);
    }
    /* Three crisp dots "..." inside bubble */
    int dot = (bh >= 22) ? 4 : ((bh >= 14) ? 3 : 2);
    int gap = dot + ((bw >= 24) ? 4 : 2);
    int dx0 = cx - gap;
    int dy0 = by + (bh - dot) / 2;
    for (int k = 0; k < 3; k++) {
        fe_fill_rect(ren, dx0 + k * gap - dot / 2, dy0, dot, dot, r, g, b, 255);
    }
}

/* Dreamcast-inspired 4-Button Interlocking Hexagonal Diamond Action Palette (in PSZ colors +
 * Xbox / DualShock / Super Famicom / Keyboard button color schemes!).
 * Layout:
 *   Top    (North / DS X): Visual Chat speech bubble (...)
 *   Left   (West  / DS Y): Palette Slot 2 (Heavy / Tech / Item)
 *   Bottom (South / DS B): Palette Slot 1 (Dodge / Tech / Item)
 *   Right  (East  / DS A): Palette Slot 0 (Normal / Interact / Tech / Item)
 *   Lower-right nook:      [R] Back-Palette flip badge (glows warm gold on Page 2!) */
static void psz_draw_desktop_4btn_palette(SDL_Renderer *ren, SDL_Rect vp,
                                          SDL_Texture *act_icons[2],
                                          SDL_Texture *prompts[4][8],
                                          int plat, const PszFrontendUiState *fe,
                                          int show_prompts) {
    if (!ren || !fe) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    int rx = fe_spx(vp, 32);
    if (rx < 26) rx = 26;
    int ry = (rx * 87) / 100;
    int step_x = (rx * 150) / 100;
    int step_y = (ry * 104) / 100;
    int margin_r = fe_spx(vp, 18);
    int margin_b = fe_spx(vp, 12);
    int dcx = vp.x + vp.w - margin_r - rx - step_x;
    int dcy = vp.y + vp.h - margin_b - ry - step_y;

    /* Per-controller-scheme 4-button ring colors: [0]=Top(N), [1]=Left(W), [2]=Bottom(S), [3]=Right(E) */
    uint8_t ring_col[4][3];
    if (plat == PSZ_PROMPT_PLAT_XBOX) {
        /* Xbox: Y(Top)=Yellow, X(Left)=Blue, A(Bottom)=Green, B(Right)=Red */
        const uint8_t c[4][3] = { {246,200,36}, {52,152,248}, {54,210,92}, {236,70,74} };
        memcpy(ring_col, c, sizeof(c));
    } else if (plat == PSZ_PROMPT_PLAT_PS) {
        /* DualShock / PlayStation: Triangle(Top)=Mint-Green, Square(Left)=Pink, Cross(Bottom)=Blue, Circle(Right)=Red */
        const uint8_t c[4][3] = { {64,224,174}, {238,124,208}, {104,166,255}, {248,102,102} };
        memcpy(ring_col, c, sizeof(c));
    } else if (plat == PSZ_PROMPT_PLAT_SWITCH) {
        /* Super Famicom / Nintendo Switch: X(Top)=Blue, Y(Left)=Green, B(Bottom)=Yellow, A(Right)=Red */
        const uint8_t c[4][3] = { {52,144,246}, {48,202,92}, {248,204,40}, {238,66,70} };
        memcpy(ring_col, c, sizeof(c));
    } else if (plat == PSZ_PROMPT_PLAT_POS) {
        /* Positional (N/S/E/W): N=Gold, W=Sky Blue, S=Green, E=Red (matches psz_setup_ui.h) */
        const uint8_t c[4][3] = { {248,204,72}, {86,178,255}, {72,212,128}, {244,108,108} };
        memcpy(ring_col, c, sizeof(c));
    } else {
        /* Keyboard: cohesive PSZ icy-blue / cyan action rings */
        const uint8_t c[4][3] = { {84,220,242}, {112,174,236}, {112,174,236}, {88,194,252} };
        memcpy(ring_col, c, sizeof(c));
    }

    const int hcx[4] = { dcx, dcx - step_x, dcx, dcx + step_x };
    const int hcy[4] = { dcy - step_y, dcy, dcy + step_y, dcy };
    /* Map diamond position -> DS HUD slot index (-1 for Top/Visual Chat, 2=West/Y, 1=South/B, 0=East/A) */
    const int slot_map[4] = { -1, 2, 1, 0 };
    (void)prompts;
    int pal_page = (fe->pal_page == 1) ? 1 : 0;
    int bw_out = (rx >= 36) ? 3 : 2;
    int bw_col = (rx >= 36) ? 4 : 3;
    int bw_in  = (rx >= 36) ? 2 : 1;

    /* Crisp dark honeycomb backing joining all 4 hexagons cleanly (exact mockup look!) */
    for (int i = 0; i < 4; i++) {
        psz_fill_hex(ren, hcx[i] + 2, hcy[i] + 3, rx + 2, ry + 2, 4, 8, 16, 130);
    }
    for (int i = 0; i < 4; i++) {
        psz_fill_hex(ren, hcx[i], hcy[i], rx + 2, ry + 2, 12, 18, 28, 255);
        uint8_t rim_r = (pal_page && i > 0) ? 246 : 44;
        uint8_t rim_g = (pal_page && i > 0) ? 174 : 62;
        uint8_t rim_b = (pal_page && i > 0) ? 36  : 86;
        psz_fill_hex(ren, hcx[i], hcy[i], rx, ry, rim_r, rim_g, rim_b, 252);
    }

    /* Draw each individual hexagon's controller-colored ring, dark charcoal well, and bold icon */
    for (int i = 0; i < 4; i++) {
        int cx = hcx[i], cy = hcy[i];
        int sl = slot_map[i];
        int active_st = (sl >= 0) ? fe->pal_states[sl] : 0;
        int is_lit = (active_st == 2 || active_st == 3 || active_st == 4);

        uint8_t rr = is_lit ? 255 : ring_col[i][0];
        uint8_t rg = is_lit ? 220 : ring_col[i][1];
        uint8_t rb = is_lit ? 96  : ring_col[i][2];
        psz_fill_hex(ren, cx, cy, rx - bw_out + 1, ry - bw_out + 1, rr, rg, rb, 255);
        int well_rx = rx - bw_out - bw_col + 1;
        int well_ry = ry - bw_out - bw_col + 1;
        psz_fill_hex(ren, cx, cy, well_rx, well_ry, 10, 14, 24, 255);
        psz_fill_hex(ren, cx, cy, well_rx - bw_in, well_ry - bw_in,
                     is_lit ? 42 : 18, is_lit ? 36 : 24, is_lit ? 24 : 36, 250);

        int ic_sz = (well_ry * 146) / 100;
        if (ic_sz < 22) ic_sz = 22;
        if (i == 0) {
            /* Top Hex: Visual Chat speech bubble (...) */
            psz_draw_chat_bubble_icon(ren, cx, cy, ic_sz, 232, 244, 255);
        } else if (sl >= 0) {
            int bank = fe->pal_live_bank[sl];
            int spr  = fe->pal_live_spr[sl];
            int qty  = fe->pal_live_qty[sl];
            if (act_icons && bank >= 0 && bank <= 1 && act_icons[bank] && spr >= 0 && spr < 32) {
                SDL_Rect src = { spr * 24, 0, 24, 24 };
                SDL_Rect dst = { cx - ic_sz / 2, cy - ic_sz / 2 - (qty >= 0 ? 2 : 0), ic_sz, ic_sz };
                if (qty == 0) SDL_SetTextureAlphaMod(act_icons[bank], 125);
                SDL_RenderCopy(ren, act_icons[bank], &src, &dst);
                if (qty == 0) SDL_SetTextureAlphaMod(act_icons[bank], 255);
            }
            /* Stack count pill for slotted consumables / traps */
            if (qty >= 0) {
                char qbuf[10];
                snprintf(qbuf, sizeof(qbuf), "x%d", qty);
                int qpx = fe_spx(vp, 10);
                int qw = psz_hd_text_width(qpx, qbuf);
                int qx = cx - qw / 2;
                int qy = cy + well_ry - qpx - 2;
                fe_fill_rect(ren, qx - 3, qy - 1, qw + 6, qpx + 2, 10, 14, 24, 215);
                psz_hd_draw_text(ren, qx, qy, qpx,
                                 qty == 0 ? 244 : 246, qty == 0 ? 84 : 252, qty == 0 ? 88 : 255, 255, qbuf);
            }
        }
    }

    /* Tucked lower-right 60-deg slanted parallelogram [R] tab (exact Image 2 geometry!) */
    {
        int r_w = (rx * 114) / 100;
        int r_h = (ry * 68) / 100;
        if (r_w < 30) r_w = 30;
        if (r_h < 22) r_h = 22;
        int slant = (r_h * 58) / 100;
        int r_x = dcx + (step_x * 62) / 100;
        int r_y = dcy + step_y + ry - r_h;

        /* Shadow + dark outer border + icy-blue/gold rim + dark charcoal inner fill */
        for (int pass = 0; pass < 4; pass++) {
            int ox = (pass == 0) ? 2 : 0;
            int oy = (pass == 0) ? 3 : 0;
            int ins = (pass == 0) ? 0 : (pass == 1 ? 0 : (pass == 2 ? 2 : 4));
            uint8_t cr, cg, cb, ca;
            if (pass == 0)      { cr = 6;   cg = 12;  cb = 22;  ca = 130; }
            else if (pass == 1) { cr = 20;  cg = 32;  cb = 50;  ca = 255; }
            else if (pass == 2) {
                cr = pal_page ? 255 : 176; cg = pal_page ? 210 : 214; cb = pal_page ? 64 : 244; ca = 255;
            } else {
                cr = pal_page ? 236 : 16;  cg = pal_page ? 156 : 24;  cb = pal_page ? 18 : 40;  ca = 248;
            }
            SDL_SetRenderDrawColor(ren, cr, cg, cb, ca);
            for (int dy = ins; dy < r_h - ins; dy++) {
                int shift = ((r_h - 1 - dy) * slant) / (r_h > 1 ? r_h - 1 : 1);
                int lx = r_x + ox + shift + ins;
                int lw_row = r_w - ins * 2;
                if (lw_row > 0) {
                    SDL_Rect row = { lx, r_y + oy + dy, lw_row, 1 };
                    SDL_RenderFillRect(ren, &row);
                }
            }
        }
        int rpx = (r_h * 66) / 100;
        if (rpx < 11) rpx = 11;
        const char *rlbl = (plat == PSZ_PROMPT_PLAT_KB) ? "W" : "R";
        int rw_t = psz_hd_text_width(rpx, rlbl);
        int rcx = r_x + slant / 2 + r_w / 2;
        psz_hd_draw_text(ren, rcx - rw_t / 2, r_y + (r_h - rpx) / 2, rpx,
                         pal_page ? 20 : 242, pal_page ? 24 : 250, pal_page ? 36 : 255, 255, rlbl);
    }

    /* On Keyboard only, tuck compact keycap letters inside the outer edge of each hex (on Gamepads,
     * the 4 controller-colored hex rings keep Image 2's pure uncluttered honeycomb silhouette!). */
    if (show_prompts && plat == PSZ_PROMPT_PLAT_KB) {
        static const char *const k_kb_lbl[4] = { "S", "A", "Z", "X" };
        int kpx = fe_spx(vp, 10);
        int kh = kpx + 4;
        int kw = kh + 2;
        for (int i = 0; i < 4; i++) {
            int kx = hcx[i] - kw / 2;
            int ky = hcy[i] - ry + 2;
            fe_fill_rect(ren, kx, ky, kw, kh, 12, 18, 30, 225);
            fe_draw_rect(ren, kx, ky, kw, kh, 134, 186, 232, 235);
            int tw = psz_hd_text_width(kpx, k_kb_lbl[i]);
            psz_hd_draw_text(ren, kx + (kw - tw) / 2, ky + 2, kpx, 240, 248, 255, 255, k_kb_lbl[i]);
        }
    }

    /* Context-action helper pill on Keyboard when standing near NPC / drop / door */
    if (show_prompts && plat == PSZ_PROMPT_PLAT_KB && fe->pal_page == 0 && fe->pal_live_id[0] == 0) {
        const char *msg = "[X] Interact";
        int px_h = fe_spx(vp, 12);
        int tw = psz_hd_text_width(px_h, msg);
        int pw = tw + 14;
        int ph = px_h + 6;
        int px = dcx - pw / 2;
        int py = dcy - step_y - ry - ph - 6;
        psz_fill_chamfer(ren, px, py, pw, ph, 4, 178, 212, 240, 242);
        psz_draw_chamfer_border(ren, px, py, pw, ph, 4, 38, 58, 88, 255);
        psz_hd_draw_text(ren, px + 7, py + 3, px_h, 18, 26, 40, 255, msg);
    }
}

/* Crisp HD Chamfered PSZ Icy-Blue Frame around the Top-Right Room Radar */
static void psz_draw_desktop_radar_frame(SDL_Renderer *ren, SDL_Rect dst_rad,
                                         SDL_Texture *tex_rad, const SDL_Rect *src_rad,
                                         SDL_Texture *prompts[4][8], int plat, int show_prompts) {
    if (!ren || !tex_rad || !src_rad) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    int pad = (dst_rad.w >= 180) ? 7 : 5;
    int cut = (dst_rad.w >= 180) ? 10 : 7;
    int fx = dst_rad.x - pad;
    int fy = dst_rad.y - pad;
    int fw = dst_rad.w + pad * 2;
    int fh = dst_rad.h + pad * 2;

    /* Drop shadow + icy-blue chamfered PSZ bezel + crisp dark/white rims */
    psz_fill_chamfer(ren, fx + 3, fy + 4, fw, fh, cut, 8, 16, 30, 108);
    psz_fill_chamfer(ren, fx, fy, fw, fh, cut, 174, 208, 238, 232);
    psz_draw_chamfer_border(ren, fx, fy, fw, fh, cut, 32, 52, 82, 255);
    psz_draw_chamfer_border(ren, fx + 1, fy + 1, fw - 2, fh - 2, cut > 1 ? cut - 1 : 1, 240, 249, 255, 235);
    /* Dark sapphire inner radar screen backing */
    int icut = cut > 3 ? cut - 3 : 3;
    psz_fill_chamfer(ren, dst_rad.x, dst_rad.y, dst_rad.w, dst_rad.h, icut, 16, 30, 56, 224);
    SDL_RenderCopy(ren, tex_rad, src_rad, &dst_rad);
    psz_draw_chamfer_border(ren, dst_rad.x, dst_rad.y, dst_rad.w, dst_rad.h, icut, 68, 104, 144, 235);

    if (show_prompts) {
        psz_draw_desktop_radar_badge(ren, dst_rad, prompts, plat);
    }
}

/* Crisp 1x DS pixel-art glyph helper for the native-grid Party Member HP Cards (104x34 DS px) */
static void psz_px_draw_char(uint32_t *buf, int bw, int bh, int x, int y, char ch, uint32_t col, int compact) {
    /* Clean 5x7 ASCII font (supports uppercase, lowercase, digits, '/') on the exact DS pixel grid */
    static const uint8_t k_dig[11][7] = {
        {0x0e,0x11,0x13,0x15,0x19,0x11,0x0e}, /* 0 */
        {0x04,0x0c,0x04,0x04,0x04,0x04,0x0e}, /* 1 */
        {0x0e,0x11,0x01,0x06,0x08,0x10,0x1f}, /* 2 */
        {0x0e,0x11,0x01,0x06,0x01,0x11,0x0e}, /* 3 */
        {0x02,0x06,0x0a,0x12,0x1f,0x02,0x02}, /* 4 */
        {0x1f,0x10,0x1e,0x01,0x01,0x11,0x0e}, /* 5 */
        {0x06,0x08,0x10,0x1e,0x11,0x11,0x0e}, /* 6 */
        {0x1f,0x01,0x02,0x04,0x08,0x08,0x08}, /* 7 */
        {0x0e,0x11,0x11,0x0e,0x11,0x11,0x0e}, /* 8 */
        {0x0e,0x11,0x11,0x0f,0x01,0x02,0x0c}, /* 9 */
        {0x01,0x02,0x02,0x04,0x08,0x08,0x10}  /* / */
    };
    static const uint8_t k_up[26][7] = {
        {0x0e,0x11,0x11,0x1f,0x11,0x11,0x11}, /* A */
        {0x1e,0x11,0x11,0x1e,0x11,0x11,0x1e}, /* B */
        {0x0e,0x11,0x10,0x10,0x10,0x11,0x0e}, /* C */
        {0x1e,0x11,0x11,0x11,0x11,0x11,0x1e}, /* D */
        {0x1f,0x10,0x10,0x1e,0x10,0x10,0x1f}, /* E */
        {0x1f,0x10,0x10,0x1e,0x10,0x10,0x10}, /* F */
        {0x0e,0x11,0x10,0x17,0x11,0x11,0x0f}, /* G */
        {0x11,0x11,0x11,0x1f,0x11,0x11,0x11}, /* H */
        {0x0e,0x04,0x04,0x04,0x04,0x04,0x0e}, /* I */
        {0x07,0x02,0x02,0x02,0x12,0x12,0x0c}, /* J */
        {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, /* K */
        {0x10,0x10,0x10,0x10,0x10,0x10,0x1f}, /* L */
        {0x11,0x1b,0x15,0x15,0x11,0x11,0x11}, /* M */
        {0x11,0x19,0x15,0x13,0x11,0x11,0x11}, /* N */
        {0x0e,0x11,0x11,0x11,0x11,0x11,0x0e}, /* O */
        {0x1e,0x11,0x11,0x1e,0x10,0x10,0x10}, /* P */
        {0x0e,0x11,0x11,0x11,0x15,0x12,0x0d}, /* Q */
        {0x1e,0x11,0x11,0x1e,0x14,0x12,0x11}, /* R */
        {0x0f,0x10,0x10,0x0e,0x01,0x01,0x1e}, /* S */
        {0x1f,0x04,0x04,0x04,0x04,0x04,0x04}, /* T */
        {0x11,0x11,0x11,0x11,0x11,0x11,0x0e}, /* U */
        {0x11,0x11,0x11,0x11,0x11,0x0a,0x04}, /* V */
        {0x11,0x11,0x11,0x15,0x15,0x1b,0x11}, /* W */
        {0x11,0x11,0x0a,0x04,0x0a,0x11,0x11}, /* X */
        {0x11,0x11,0x0a,0x04,0x04,0x04,0x04}, /* Y */
        {0x1f,0x01,0x02,0x04,0x08,0x10,0x1f}  /* Z */
    };
    static const uint8_t k_lo[26][7] = {
        {0x00,0x00,0x0e,0x01,0x0f,0x11,0x0f}, /* a */
        {0x10,0x10,0x1e,0x11,0x11,0x11,0x1e}, /* b */
        {0x00,0x00,0x0f,0x10,0x10,0x10,0x0f}, /* c */
        {0x01,0x01,0x0f,0x11,0x11,0x11,0x0f}, /* d */
        {0x00,0x00,0x0e,0x11,0x1f,0x10,0x0e}, /* e */
        {0x06,0x08,0x1e,0x08,0x08,0x08,0x08}, /* f */
        {0x00,0x00,0x0f,0x11,0x0f,0x01,0x0e}, /* g */
        {0x10,0x10,0x1e,0x11,0x11,0x11,0x11}, /* h */
        {0x04,0x00,0x0c,0x04,0x04,0x04,0x0e}, /* i */
        {0x02,0x00,0x06,0x02,0x02,0x12,0x0c}, /* j */
        {0x10,0x10,0x12,0x14,0x18,0x14,0x12}, /* k */
        {0x0c,0x04,0x04,0x04,0x04,0x04,0x0e}, /* l */
        {0x00,0x00,0x1a,0x15,0x15,0x11,0x11}, /* m */
        {0x00,0x00,0x1e,0x11,0x11,0x11,0x11}, /* n */
        {0x00,0x00,0x0e,0x11,0x11,0x11,0x0e}, /* o */
        {0x00,0x00,0x1e,0x11,0x1e,0x10,0x10}, /* p */
        {0x00,0x00,0x0f,0x11,0x0f,0x01,0x01}, /* q */
        {0x00,0x00,0x16,0x19,0x10,0x10,0x10}, /* r */
        {0x00,0x00,0x0f,0x10,0x0e,0x01,0x1e}, /* s */
        {0x08,0x08,0x1e,0x08,0x08,0x09,0x06}, /* t */
        {0x00,0x00,0x11,0x11,0x11,0x11,0x0f}, /* u */
        {0x00,0x00,0x11,0x11,0x11,0x0a,0x04}, /* v */
        {0x00,0x00,0x11,0x11,0x15,0x15,0x0a}, /* w */
        {0x00,0x00,0x11,0x0a,0x04,0x0a,0x11}, /* x */
        {0x00,0x00,0x11,0x11,0x0f,0x01,0x0e}, /* y */
        {0x00,0x00,0x1f,0x02,0x04,0x08,0x1f}  /* z */
    };
    /* Compact 3x5 digits + '/' for crisp HP values (e.g. "142/165") */
    static const uint8_t k_sdig[11][5] = {
        {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,7,1,7}, {5,5,7,1,1},
        {7,4,7,1,7}, {7,4,7,5,7}, {7,1,2,2,2}, {7,5,7,5,7}, {7,5,7,1,7},
        {1,1,2,4,4}
    };
    if (compact) {
        int di = -1;
        if (ch >= '0' && ch <= '9') di = ch - '0';
        else if (ch == '/') di = 10;
        if (di >= 0) {
            for (int r = 0; r < 5; r++) {
                int py = y + r;
                if (py < 0 || py >= bh) continue;
                for (int c = 0; c < 3; c++) {
                    int px = x + c;
                    if (px >= 0 && px < bw && (k_sdig[di][r] & (1 << (2 - c)))) {
                        buf[py * bw + px] = col;
                    }
                }
            }
            return;
        }
    }
    const uint8_t *g = NULL;
    if (ch >= '0' && ch <= '9') g = k_dig[ch - '0'];
    else if (ch == '/')         g = k_dig[10];
    else if (ch >= 'A' && ch <= 'Z') g = k_up[ch - 'A'];
    else if (ch >= 'a' && ch <= 'z') g = k_lo[ch - 'a'];
    if (!g) return;
    for (int r = 0; r < 7; r++) {
        int py = y + r;
        if (py < 0 || py >= bh) continue;
        for (int c = 0; c < 5; c++) {
            int px = x + c;
            if (px >= 0 && px < bw && (g[r] & (1 << (4 - c)))) {
                buf[py * bw + px] = col;
            }
        }
    }
}

static void psz_px_draw_str(uint32_t *buf, int bw, int bh, int x, int y, const char *s, uint32_t col, int compact) {
    int step = compact ? 4 : 6;
    for (; s && *s; s++) {
        if (*s != ' ') psz_px_draw_char(buf, bw, bh, x, y, *s, col, compact);
        x += (*s == 'i' || *s == 'l' || *s == 'I') && !compact ? 5 : step;
    }
}

static int psz_px_str_width(const char *s, int compact) {
    int w = 0, step = compact ? 4 : 6;
    for (; s && *s; s++) w += (*s == 'i' || *s == 'l' || *s == 'I') && !compact ? 5 : step;
    return w > 0 ? w - 1 : 0;
}

/* Pixel-accurate DS-grid Party Member / NPC HP Cards cloned directly from the authentic DS
 * 128x58 HP/PP card aesthetic (exact stepped chamfered icy-blue pixel bezel, 1px alternating
 * white/pale-blue scanline interior, 1px-black-outlined colored octagonal ally gem, crisp
 * 1x DS pixel name + live HP values, and 1px-black-outlined mint-green HP bar!). */
static void psz_draw_desktop_party_hud(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (!fe || fe->party_count <= 0) return;
    int cnt = fe->party_count;
    if (cnt > 3) cnt = 3;

    /* Match exact DS pixel scale of the 128x58 HP/PP card right above (w = fe_vw(vp, 218)) */
    const int PW = 100, PH = 34;
    static SDL_Texture *s_party_tex[3] = { NULL, NULL, NULL };
    static SDL_Renderer *s_party_ren = NULL;
    if (s_party_ren != ren) {
        for (int k = 0; k < 3; k++) {
            if (s_party_tex[k]) SDL_DestroyTexture(s_party_tex[k]);
            s_party_tex[k] = NULL;
        }
        s_party_ren = ren;
    }

    int x0 = fe_vx(vp, 6);
    int st_w = fe_vw(vp, 218);
    if (st_w < 200) st_w = 200;
    int st_h = (st_w * 58) / 128;
    int y0 = fe_vy(vp, 6) + st_h + (st_w * 3) / 128;
    int dst_w = (st_w * PW) / 128;
    int dst_h = (st_w * PH) / 128;
    int gap_y = (st_w * 3) / 128;
    if (gap_y < 2) gap_y = 2;

    static const uint32_t k_gem_fill[3] = { 0xff70e094u, 0xffe6dc68u, 0xff6cc4f8u }; /* Green, Yellow, Sky-Blue */
    static const uint32_t k_gem_hi[3]   = { 0xffa6f4c0u, 0xfff8f2a8u, 0xffa8e0ffu };
    static const uint32_t k_gem_sh[3]   = { 0xff4cb870u, 0xffc0b646u, 0xff469cd4u };

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    for (int i = 0; i < cnt; i++) {
        const PszPartyMember *pm = &fe->party[i];
        int hp = pm->hp < 0 ? 0 : pm->hp;
        int mhp = pm->max_hp > 0 ? pm->max_hp : 1;
        if (hp > mhp) hp = mhp;
        int pct = (hp * 100) / mhp;
        int is_ko = (hp == 0 && pm->max_hp > 0);
        int is_away = (pm->flags != 0 && !is_ko);
        const char *nm = pm->name[0] ? pm->name : "ALLY";

        uint32_t px[100 * 34];
        uint8_t mask[100 * 34];
        memset(px, 0, sizeof(px));
        memset(mask, 0, sizeof(mask));

        /* 1. Build exact stepped chamfered DS card mask (raised top-left tab x=0..56 dropping at 45 deg to y=7) */
        for (int y = 0; y < PH; y++) {
            int lx = 0, rx = PW - 1;
            if (y < 6) lx = 6 - y;
            if (y > PH - 7) {
                int d = y - (PH - 7);
                lx = d;
                rx = PW - 1 - d;
            }
            if (y < 7) {
                int tr = 54 + y;
                if (tr < rx) rx = tr;
            }
            for (int x = lx; x <= rx; x++) mask[y * PW + x] = 1;
        }

        /* 2. Compute 4-neighbor pixel distance from outside for exact 4-ring DS metallic pixel bevel */
        uint8_t dist[100 * 34];
        for (int y = 0; y < PH; y++) {
            for (int x = 0; x < PW; x++) {
                if (!mask[y * PW + x]) { dist[y * PW + x] = 0; continue; }
                int d = 9;
                for (int dy = -4; dy <= 4; dy++) {
                    for (int dx = -4; dx <= 4; dx++) {
                        int nx = x + dx, ny = y + dy;
                        int out = (nx < 0 || nx >= PW || ny < 0 || ny >= PH || !mask[ny * PW + nx]);
                        if (out) {
                            int ad = (dx < 0 ? -dx : dx);
                            int bd = (dy < 0 ? -dy : dy);
                            int cheb = ad > bd ? ad : bd;
                            if (cheb < d) d = cheb;
                        }
                    }
                }
                dist[y * PW + x] = (uint8_t)d;
            }
        }

        /* 3. Shade the exact DS PSZ metallic frame + 1px alternating white/pale-blue scanline body */
        uint32_t c_out  = is_ko ? 0xffa82834u : 0xff546884u;
        uint32_t c_rim  = 0xffeef6ffu;
        uint32_t c_mid  = 0xff9ec0e4u;
        uint32_t c_in   = 0xffe8f3fdu;
        uint32_t c_shad = 0xffb8d4eeu;
        uint32_t c_sc0  = 0xffffffffu;
        uint32_t c_sc1  = 0xffe4eff9u;

        for (int y = 0; y < PH; y++) {
            for (int x = 0; x < PW; x++) {
                uint8_t d = dist[y * PW + x];
                if (d == 0) continue;
                uint32_t c;
                if (d == 1)      c = c_out;
                else if (d == 2) c = (y > PH - 5 || x > PW - 4) ? 0xffa8c6e4u : c_rim;
                else if (d == 3) c = c_mid;
                else if (d == 4) c = (y < 10) ? c_shad : c_in;
                else {
                    if (y < 9)        c = c_mid;
                    else if (y == 9)  c = c_shad;
                    else if (y == 10) c = 0xffd2e4f6u;
                    else              c = (y & 1) ? c_sc1 : c_sc0;
                }
                if (is_away) c = (0xc0u << 24) | (c & 0x00ffffffu);
                px[y * PW + x] = c;
            }
        }

        /* 4. Left 1px-black-outlined colored pixel-art octagon/circle gem (matches Sarisa/Kai mockup!) */
        {
            const int gcx = 12, gcy = 18;
            uint32_t gf = is_ko ? 0xff98343cu : k_gem_fill[i];
            uint32_t gh = is_ko ? 0xffc0525au : k_gem_hi[i];
            uint32_t gs = is_ko ? 0xff6e1e26u : k_gem_sh[i];
            for (int dy = -6; dy <= 6; dy++) {
                for (int dx = -6; dx <= 6; dx++) {
                    int adx = dx < 0 ? -dx : dx;
                    int ady = dy < 0 ? -dy : dy;
                    int manh = adx + ady;
                    if (manh > 8) continue;
                    int border = (adx == 6 || ady == 6 || manh == 8);
                    uint32_t c;
                    if (border) {
                        c = 0xff10141cu;
                    } else if (dx + dy <= -5 || adx == 5 && dx < 0 || ady == 5 && dy < 0) {
                        c = gh;
                    } else if (dx + dy >= 5 || adx == 5 && dx > 0 || ady == 5 && dy > 0) {
                        c = gs;
                    } else {
                        c = gf;
                    }
                    px[(gcy + dy) * PW + (gcx + dx)] = c;
                }
            }
        }

        /* 5. Crisp 1x DS pixel-art Ally Name + Right-Aligned Party HP Values */
        {
            uint32_t tc = is_ko ? 0xffb8242eu : (is_away ? 0xff5a7088u : 0xff10141cu);
            psz_px_draw_str(px, PW, PH, 23, 12, nm, tc, 0);

            char hpbuf[20];
            if (is_ko) snprintf(hpbuf, sizeof(hpbuf), "KO");
            else if (is_away) snprintf(hpbuf, sizeof(hpbuf), "AWAY");
            else snprintf(hpbuf, sizeof(hpbuf), "%d/%d", hp, pm->max_hp);
            int use_compact = (is_ko || is_away) ? 0 : 1;
            int vw = psz_px_str_width(hpbuf, use_compact);
            uint32_t vc = is_ko ? 0xffb8242eu : (pct <= 25 ? 0xffc82830u : 0xff182230u);
            psz_px_draw_str(px, PW, PH, 93 - vw, use_compact ? 14 : 12, hpbuf, vc, use_compact);
        }

        /* 6. Exact DS 1px-black-outlined mint-green HP bar (x=23..93, y=22..27, matching player HP bar!) */
        {
            const int bx = 23, by = 22, bw_b = 71, bh_b = 6;
            int inner_w = bw_b - 2;
            int fw = (inner_w * pct) / 100;
            uint32_t c_fill = (pct <= 25) ? 0xffee4e54u : (pct <= 50 ? 0xfff4be38u : 0xff62dc92u);
            uint32_t c_top  = (pct <= 25) ? 0xffff888cu : (pct <= 50 ? 0xffffe07cu : 0xff9cf4beu);
            uint32_t c_bot  = (pct <= 25) ? 0xffc43038u : (pct <= 50 ? 0xffcc9620u : 0xff3eb86eu);
            uint32_t c_bg   = 0xff526070u;
            for (int y = 0; y < bh_b; y++) {
                for (int x = 0; x < bw_b; x++) {
                    uint32_t c;
                    if (y == 0 || y == bh_b - 1 || x == 0 || x == bw_b - 1) {
                        c = 0xff10141cu;
                    } else if (x - 1 < fw) {
                        c = (y == 1) ? c_top : ((y == bh_b - 2) ? c_bot : c_fill);
                    } else {
                        c = c_bg;
                    }
                    px[(by + y) * PW + (bx + x)] = c;
                }
            }
        }

        if (!s_party_tex[i]) {
            SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
            s_party_tex[i] = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888,
                                               SDL_TEXTUREACCESS_STREAMING, PW, PH);
            if (s_party_tex[i]) SDL_SetTextureBlendMode(s_party_tex[i], SDL_BLENDMODE_BLEND);
        }
        if (s_party_tex[i]) {
            SDL_UpdateTexture(s_party_tex[i], NULL, px, PW * (int)sizeof(uint32_t));
            SDL_Rect dst = { x0, y0 + i * (dst_h + gap_y), dst_w, dst_h };
            SDL_RenderCopy(ren, s_party_tex[i], NULL, &dst);
        }
    }
}

/* Unified Stepped PSZ Target Info Card — exact bottom-left anchor & chrome as Quick Equip! */
static void psz_draw_desktop_target_hud(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (!fe || fe->target_mode <= 0 || !fe->target_name[0]) return;
    int mode = fe->target_mode;
    int has_desc = (mode != 1 && fe->target_desc[0] != '\0');

    int cut = (vp.h >= 620) ? 9 : 7;
    int hdr_h = fe_vh(vp, 28);
    if (hdr_h < 22) hdr_h = 22;
    int card_w = fe_vw(vp, 308);
    if (card_w < 244) card_w = 244;
    int pad_x = fe_vw(vp, 14);
    if (pad_x < 10) pad_x = 10;
    int name_px = fe_spx(vp, 16);
    int desc_px = fe_spx(vp, 12);
    int body_h = (mode == 1)
                 ? (name_px + fe_vh(vp, 26))
                 : (has_desc ? (name_px + (desc_px + 3) * 2 + fe_vh(vp, 18)) : (name_px + fe_vh(vp, 16)));
    int card_h = hdr_h + 10 + body_h;
    int x0 = vp.x + fe_vw(vp, 14);
    int y0 = vp.y + vp.h - card_h - fe_vh(vp, 14);

    const char *tag = "Target";
    const char *sub_pill = NULL;
    uint8_t pr = 244, pg = 152, pb = 24;
    uint8_t ptext_r = 20, ptext_g = 24, ptext_b = 36;
    char extra_pill[20];
    extra_pill[0] = '\0';

    if (mode == 1) {
        tag = "Enemy";
        ptext_r = 252; ptext_g = 254; ptext_b = 255;
        if (fe->target_attr == 0)      { sub_pill = "Native";  pr = 34;  pg = 148; pb = 74; }
        else if (fe->target_attr == 1) { sub_pill = "Beast";   pr = 212; pg = 122; pb = 14; }
        else if (fe->target_attr == 2) { sub_pill = "Machine"; pr = 36;  pg = 126; pb = 198; }
        else if (fe->target_attr == 3) { sub_pill = "Dark";    pr = 138; pg = 58;  pb = 204; }
    } else if (mode == 3) {
        if (fe->target_attr == 4) {
            tag = "Meseta";
        } else {
            if (fe->target_attr == 0)      tag = "Weapon";
            else if (fe->target_attr == 1) tag = "Armor";
            else if (fe->target_attr == 2) tag = "Unit";
            else                           tag = "Item";
            if (fe->target_extra > 1) {
                snprintf(extra_pill, sizeof(extra_pill), "x%d", fe->target_extra);
                sub_pill = extra_pill;
            }
        }
    } else if (mode == 2) {
        tag = "Object";
    } else if (mode == 4) {
        tag = "Interact";
    }

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    psz_draw_dc_stepped_window(ren, x0, y0, card_w, card_h, (card_w * 46) / 100, hdr_h, cut, tag);

    int nx = x0 + pad_x;
    int ny = y0 + hdr_h + 10;
    int iw = card_w - pad_x * 2;
    psz_hd_draw_text(ren, nx, ny, name_px, 18, 26, 40, 255, fe->target_name);
    psz_hd_draw_text(ren, nx + 1, ny, name_px, 18, 26, 40, 150, fe->target_name);

    if (sub_pill && sub_pill[0]) {
        int ppx = fe_spx(vp, 11);
        int pw = psz_hd_text_width(ppx, sub_pill) + 12;
        int ph = ppx + 6;
        int px = x0 + card_w - pad_x - pw;
        int py = ny + (name_px - ph) / 2;
        psz_fill_chamfer(ren, px, py, pw, ph, 3, pr, pg, pb, 245);
        psz_hd_draw_text(ren, px + 6, py + 3, ppx, ptext_r, ptext_g, ptext_b, 255, sub_pill);
    }

    if (mode == 1) {
        int bh = fe_vh(vp, 9);
        if (bh < 7) bh = 7;
        int by = y0 + card_h - bh - fe_vh(vp, 10);
        psz_draw_slanted_bar(ren, nx, by, iw, bh, 100, 226, 62, 70, 255);
        return;
    }

    if (has_desc) {
        int dy = ny + name_px + 5;
        fe_draw_hd_wrapped(ren, nx, dy, iw, desc_px, 3, 2, 40, 64, 96, 255, fe->target_desc);
    }
}

/* Unified Stepped PSZ SELECT Map Overlay:
 * - Single-zone areas (Dairon City / Boss Arena): centered enlarged live Room Radar in PSZ frosted frame
 * - Multi-room dungeons: connected PSO holographic room grid + live side-by-side Room Radar inset */
static void psz_draw_desktop_field_map(SDL_Renderer *ren, SDL_Rect area, const PszFieldMapState *fm,
                                       SDL_Texture *tex_eng1_alpha, int in_single_mode) {
    if (!fm || !fm->visible || area.w <= 0 || area.h <= 0) return;

    int cut = (area.h >= 620) ? 10 : 7;
    int hdr_h = fe_vh(area, 30);
    if (hdr_h < 24) hdr_h = 24;
    int ftr_h = fe_vh(area, 26);
    if (ftr_h < 20) ftr_h = 20;
    int fpx = fe_spx(area, 12);
    if (fpx < 10) fpx = 10;

    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    if (!fm->is_grid && in_single_mode && tex_eng1_alpha) {
        /* Single-zone (Dairon City / Boss Arena): centered enlarged live Room Radar */
        int rw = (area.w * 224) / 960;
        int rh = (rw * 96) / 98;
        int inner = fe_vw(area, 14);
        if (inner < 10) inner = 10;
        int pw = rw + inner * 2;
        int ph = hdr_h + 8 + rh + 8 + ftr_h + 8;
        int px = area.x + (area.w - pw) / 2;
        int py = area.y + (area.h - ph) / 2;

        psz_draw_dc_stepped_window(ren, px, py, pw, ph, (pw * 58) / 100, hdr_h, cut, "Zone Radar");

        SDL_Rect src_rad = { 128, 96, 98, 96 };
        SDL_Rect dst_rad = { px + inner, py + hdr_h + 10, rw, rh };
        fe_fill_rect(ren, dst_rad.x - 2, dst_rad.y - 2, dst_rad.w + 4, dst_rad.h + 4, 34, 58, 92, 245);
        fe_fill_rect(ren, dst_rad.x, dst_rad.y, dst_rad.w, dst_rad.h, 14, 28, 56, 232);
        SDL_RenderCopy(ren, tex_eng1_alpha, &src_rad, &dst_rad);
        psz_hd_draw_text(ren, dst_rad.x + dst_rad.w - fpx - 6, dst_rad.y + 4, fpx, 255, 224, 112, 250, "N");

        const char *hint = "Select: Close";
        int hw = psz_hd_text_width(fpx, hint);
        int fy = dst_rad.y + dst_rad.h + 8;
        psz_hd_draw_text(ren, px + (pw - hw) / 2, fy + (ftr_h - fpx) / 2, fpx, 34, 68, 122, 255, hint);
        return;
    }

    /* Multi-room dungeon grid (with live side-by-side Room Radar inset in Single-Screen mode) */
    int cols = fm->is_grid ? (fm->max_col - fm->min_col + 1) : 1;
    int rows = fm->is_grid ? (fm->max_row - fm->min_row + 1) : 1;
    if (cols < 1) cols = 1;
    if (rows < 1) rows = 1;

    int show_radar = (in_single_mode && tex_eng1_alpha != NULL);
    int rad_w = show_radar ? ((area.w * 158) / 960) : 0;
    int rad_h = show_radar ? ((rad_w * 96) / 98) : 0;
    int pad_x = fe_vw(area, 16);
    if (pad_x < 10) pad_x = 10;
    int div_gap = show_radar ? pad_x : 0;

    int max_gw = (area.w * (show_radar ? 42 : 52)) / 100;
    int max_gh = (area.h * 52) / 100;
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
    int min_gw = (area.w * 176) / 960; if (min_gw < 140) min_gw = 140;
    int pane_gw = (grid_w > min_gw) ? grid_w : min_gw;
    int well_w = pane_gw + (show_radar ? (div_gap + rad_w) : 0) + 16;
    int well_h = content_h + 16;
    int pw = pad_x * 2 + well_w;
    int ph = hdr_h + 10 + well_h + 8 + ftr_h + 8;

    int px = area.x + (area.w - pw) / 2;
    int py = area.y + (area.h - ph) / 2;
    int wx = px + pad_x;
    int wy = py + hdr_h + 10;
    int gx0 = wx + 8 + (pane_gw - grid_w) / 2;
    int gy0 = wy + 8 + (content_h - grid_h) / 2;

    char hdr_buf[48];
    if (fm->is_grid) snprintf(hdr_buf, sizeof(hdr_buf), "Area Map (%d)", fm->room_count);
    else             snprintf(hdr_buf, sizeof(hdr_buf), "Zone Map");
    psz_draw_dc_stepped_window(ren, px, py, pw, ph, (pw * 48) / 100, hdr_h, cut, hdr_buf);

    /* Dark-sapphire recessed holographic radar display inside frosted PSZ shell */
    fe_fill_rect(ren, wx - 2, wy - 2, well_w + 4, well_h + 4, 34, 58, 92, 245);
    fe_fill_rect(ren, wx, wy, well_w, well_h, 12, 26, 54, 232);

    /* Crisp HD Legend & Close hint in footer */
    int fy = wy + well_h + 6;
    int ty = fy + (ftr_h - fpx) / 2;
    int lx = wx;
    int dot_s = (fpx >= 12) ? 8 : 6;
    fe_fill_rect(ren, lx, fy + (ftr_h - dot_s) / 2, dot_s, dot_s, 42, 198, 124, 255);
    fe_draw_rect(ren, lx, fy + (ftr_h - dot_s) / 2, dot_s, dot_s, 20, 48, 36, 220);
    psz_hd_draw_text(ren, lx + dot_s + 5, ty, fpx, 24, 42, 68, 255, "Open");
    lx += dot_s + 5 + psz_hd_text_width(fpx, "Open") + 12;

    fe_fill_rect(ren, lx, fy + (ftr_h - dot_s) / 2, dot_s, dot_s, 236, 66, 80, 255);
    fe_draw_rect(ren, lx, fy + (ftr_h - dot_s) / 2, dot_s, dot_s, 68, 20, 28, 220);
    psz_hd_draw_text(ren, lx + dot_s + 5, ty, fpx, 24, 42, 68, 255, "Lock");
    lx += dot_s + 5 + psz_hd_text_width(fpx, "Lock") + 12;

    fe_fill_rect(ren, lx, fy + (ftr_h - dot_s) / 2, dot_s, dot_s, 242, 186, 42, 255);
    fe_draw_rect(ren, lx, fy + (ftr_h - dot_s) / 2, dot_s, dot_s, 72, 50, 12, 220);
    psz_hd_draw_text(ren, lx + dot_s + 5, ty, fpx, 24, 42, 68, 255, "Key");
    lx += dot_s + 5 + psz_hd_text_width(fpx, "Key") + 12;

    const char *hint = "Select: Close";
    int hw = psz_hd_text_width(fpx, hint);
    if (wx + well_w - hw > lx + 8) {
        psz_hd_draw_text(ren, wx + well_w - hw, ty, fpx, 34, 72, 132, 255, hint);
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
            fe_fill_rect(ren, rx, ry, cell, cell, 56, 178, 255, 210);
            fe_draw_rect(ren, rx, ry, cell, cell, 240, 252, 255, 250);
            if (cell >= 16) fe_draw_rect(ren, rx + 1, ry + 1, cell - 2, cell - 2, 160, 236, 255, 230);
        } else {
            fe_fill_rect(ren, rx, ry, cell, cell, 26, 94, 168, 165);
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
        int rx0 = wx + 8 + pane_gw + div_gap;
        int ry0 = wy + 8 + (content_h - rad_h) / 2;
        fe_fill_rect(ren, rx0 - div_gap / 2, wy + 8, 1, well_h - 16, 92, 178, 232, 140);
        SDL_Rect src_rad = { 128, 96, 98, 96 };
        SDL_Rect dst_rad = { rx0, ry0, rad_w, rad_h };
        SDL_RenderCopy(ren, tex_eng1_alpha, &src_rad, &dst_rad);
        psz_hd_draw_text(ren, rx0 + rad_w - fpx - 4, ry0 + 2, fpx, 255, 224, 112, 245, "N");
    }
}

/* Unified Stepped PSZ Shop UI for Desktop (GS == 8 & Inline Shops):
 * Uses the exact same stepped frosted icy-blue PSZ windows, golden-amber tab bar, orange-gradient
 * HD rows, comma-formatted currency footer, and frosted PSZ clerk speech bubble / confirm modal! */
static void psz_draw_desktop_shop_chrome(SDL_Renderer *ren, SDL_Rect vp, SDL_Texture *prompts[4][8],
                                         int plat, int confirm_south, const PszFrontendUiState *fe,
                                         const PszShopUiState *sh) {
    if (!fe || vp.w <= 0 || vp.h <= 0) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    int eff_south = (plat == PSZ_PROMPT_PLAT_KB) ? 1 : confirm_south;
    int ok_ic   = eff_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
    int back_ic = eff_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
    int cut = (vp.h >= 620) ? 10 : 7;

    /* Native transition frame (Root <-> List or exiting shop): keep 3D backdrop clean, ZERO DS flash! */
    if (sh && sh->active && sh->view_mode == 3) return;

    if (sh && sh->active && sh->view_mode > 0) {
        int lx = fe_vx(vp, 18);
        int ly = fe_vy(vp, 22);
        int lw = fe_vw(vp, 336);
        if (lw < 276) lw = 276;
        int lh = (sh->view_mode == 1) ? fe_vh(vp, 304) : fe_vh(vp, 496);
        if (lh > vp.h - fe_vh(vp, 40)) lh = vp.h - fe_vh(vp, 40);
        int hdr_h = fe_vh(vp, 32);
        if (hdr_h < 26) hdr_h = 26;
        int pad = fe_vw(vp, 14);
        if (pad < 10) pad = 10;
        int hint_h = fe_vh(vp, 28);
        if (hint_h < 22) hint_h = 22;
        int footer_h = fe_vh(vp, 26);
        if (footer_h < 22) footer_h = 22;
        int is_pd = (sh->currency_type == 1);

        char wal_num[24], wal_v[40];
        psz_fmt_commas(wal_num, sizeof(wal_num), is_pd ? sh->photon_drops : sh->meseta);
        snprintf(wal_v, sizeof(wal_v), "%s %s", wal_num, is_pd ? "PD" : "Meseta");

        /* 1. Left Stepped PSZ Window (Root Menu or Item List) */
        psz_draw_dc_stepped_window(ren, lx, ly, lw, lh, (lw * 62) / 100, hdr_h, cut,
                                   sh->title[0] ? sh->title : "Shop");

        int ix = lx + pad;
        int iw = lw - pad * 2;
        int cy = ly + hdr_h + fe_vh(vp, 10);
        int hint_y = ly + lh - hint_h - 6;
        int footer_y = hint_y - footer_h - 4;

        if (sh->view_mode == 1) {
            int rh = fe_vh(vp, 34);
            if (rh < 26) rh = 26;
            for (int i = 0; i < sh->root_count && i < PSZ_SHOP_MAX_ROOT; i++) {
                psz_draw_glass_row(ren, ix, cy, iw, rh, 4, 2,
                                   i == sh->root_cursor, 0, sh->root_labels[i], "", 0);
                cy += rh;
            }
        } else {
            /* Unified Airy Tab Bar (matching Mags & Items!) */
            if (sh->tab_count > 1) {
                int tab_h = fe_vh(vp, 26);
                if (tab_h < 22) tab_h = 22;
                const char *tlbls[PSZ_SHOP_MAX_TABS];
                int tc = sh->tab_count < PSZ_SHOP_MAX_TABS ? sh->tab_count : PSZ_SHOP_MAX_TABS;
                for (int t = 0; t < tc; t++) tlbls[t] = sh->tab_labels[t];
                psz_draw_tab_bar(ren, ix, cy, iw, tab_h, tlbls, tc, sh->active_tab);
                cy += tab_h + fe_vh(vp, 8);
            }

            /* Scrollable HD Item List */
            int avail_h = footer_y - cy - 6;
            int row_h = fe_vh(vp, 32);
            if (row_h < 25) row_h = 25;
            int vis = avail_h / row_h;
            if (vis < 3) vis = 3;
            int rel_sel = sh->sel - sh->row_base;
            int win_start = 0;
            if (sh->row_count > vis) {
                win_start = rel_sel - vis / 2;
                if (win_start < 0) win_start = 0;
                if (win_start + vis > sh->row_count) win_start = sh->row_count - vis;
            }
            int need_sb = (sh->row_count > vis);
            int sb_w = need_sb ? 9 : 0;
            int list_w = iw - (need_sb ? (sb_w + 5) : 0);

            if (sh->row_count == 0) {
                int epx = fe_spx(vp, 14);
                psz_hd_draw_text(ren, ix + 8, cy + 8, epx, 76, 98, 126, 255, "No items available.");
            } else {
                for (int r = 0; r < vis && (win_start + r) < sh->row_count; r++) {
                    const PszShopItemRow *it = &sh->items[win_start + r];
                    int abs_i = sh->row_base + win_start + r;
                    char left[44], right[28] = "";
                    if (it->equipped) snprintf(left, sizeof(left), "[E] %s", it->name);
                    else snprintf(left, sizeof(left), "%s", it->name);
                    if (it->price > 0) {
                        char pb[20];
                        psz_fmt_commas(pb, sizeof(pb), it->price);
                        snprintf(right, sizeof(right), "%s %s", pb, is_pd ? "PD" : "M");
                    } else if (it->qty > 0) {
                        snprintf(right, sizeof(right), "x%d", it->qty);
                    }
                    psz_draw_glass_row(ren, ix, cy + r * row_h, list_w, row_h, 4, 2,
                                       abs_i == sh->sel, !it->affordable, left, right, is_pd ? 2 : 1);
                }
                if (need_sb) {
                    int sbx = ix + list_w + 5;
                    int sbh = vis * row_h;
                    psz_fill_chamfer(ren, sbx, cy, sb_w, sbh, 2, 212, 230, 246, 220);
                    psz_draw_chamfer_border(ren, sbx, cy, sb_w, sbh, 2, 114, 148, 184, 230);
                    int th = (sbh * vis) / sh->row_count;
                    if (th < 18) th = 18;
                    int max_ws = sh->row_count - vis;
                    int ty = cy + 2 + ((sbh - th - 4) * win_start) / (max_ws > 0 ? max_ws : 1);
                    psz_fill_chamfer(ren, sbx + 2, ty, sb_w - 4, th, 2, 118, 158, 198, 248);
                }
            }
        }

        /* Pack & Wallet Footer (matching Mag Feed & Items!) */
        fe_fill_rect(ren, ix, footer_y - 2, iw, 1, 140, 174, 208, 180);
        {
            int fpx = fe_spx(vp, 13);
            int fy_txt = footer_y + (footer_h - fpx) / 2;
            char bag_b[28];
            if (sh->bag_cap > 0) snprintf(bag_b, sizeof(bag_b), "Item Pack %d/%d", sh->bag_used, sh->bag_cap);
            else snprintf(bag_b, sizeof(bag_b), is_pd ? "Photon Drops" : "Wallet");
            psz_hd_draw_text(ren, ix + 2, fy_txt, fpx, 30, 82, 158, 255, bag_b);
            int wvw = psz_hd_text_width(fpx, wal_v);
            if (is_pd) psz_hd_draw_text(ren, ix + iw - wvw - 2, fy_txt, fpx, 118, 52, 186, 255, wal_v);
            else       psz_hd_draw_text(ren, ix + iw - wvw - 2, fy_txt, fpx, 30, 82, 158, 255, wal_v);
        }

        /* Bottom Controller Hints inside Left Window */
        fe_fill_rect(ren, ix, hint_y - 2, iw, 1, 140, 174, 208, 160);
        {
            int hpx = fe_spx(vp, 11);
            if (hpx < 10) hpx = 10;
            int ic_sz = hpx + 5;
            int fx = ix + 2, iy = hint_y + (hint_h - ic_sz) / 2, tyh = hint_y + (hint_h - hpx) / 2;
            psz_draw_prompt_icon(ren, prompts, plat, ok_ic, fx, iy, ic_sz);
            fx += ic_sz + 4;
            const char *albl = (sh->view_mode == 2 && sh->action_label[0]) ? sh->action_label : "Select";
            psz_hd_draw_text(ren, fx, tyh, hpx, 22, 34, 52, 255, albl);
            fx += psz_hd_text_width(hpx, albl) + 12;
            psz_draw_prompt_icon(ren, prompts, plat, back_ic, fx, iy, ic_sz);
            fx += ic_sz + 4;
            psz_hd_draw_text(ren, fx, tyh, hpx, 22, 34, 52, 255, "Back");
            if (sh->view_mode == 2 && sh->tab_count > 1) {
                const char *tl = "Tabs";
                int tlw = psz_hd_text_width(hpx, tl);
                int rx = ix + iw - tlw - 2;
                psz_hd_draw_text(ren, rx, tyh, hpx, 36, 72, 124, 255, tl);
                rx -= ic_sz + 3;
                psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_R, rx, iy, ic_sz);
                rx -= ic_sz + 2;
                psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_L, rx, iy, ic_sz);
            }
        }

        /* 2. Middle Stepped PSZ Window: Detail Card (view_mode == 2) */
        if (sh->view_mode == 2 && sh->item_count > 0 && sh->sel_name[0]) {
            int dx = lx + lw + fe_vw(vp, 12);
            int dw = fe_vw(vp, 276);
            if (dw < 232) dw = 232;
            int dh = fe_vh(vp, 396);
            int btn_h = fe_vh(vp, 32);
            if (btn_h < 26) btn_h = 26;

            psz_draw_dc_stepped_window(ren, dx, ly, dw, dh, (dw * 46) / 100, hdr_h, cut, "Detail");

            int d_ix = dx + pad;
            int d_iw = dw - pad * 2;
            int iy = ly + hdr_h + fe_vh(vp, 12);
            int npx = fe_spx(vp, 16);
            int spx = fe_spx(vp, 12);
            psz_hd_draw_text(ren, d_ix, iy, npx, 16, 24, 38, 255, sh->sel_name);
            psz_hd_draw_text(ren, d_ix + 1, iy, npx, 16, 24, 38, 160, sh->sel_name);
            iy += npx + 5;
            if (sh->sel_subtitle[0]) {
                psz_hd_draw_text(ren, d_ix, iy, spx, 48, 80, 124, 255, sh->sel_subtitle);
                iy += spx + 6;
            }
            fe_fill_rect(ren, d_ix, iy, d_iw, 1, 140, 174, 208, 190);
            iy += 8;

            int st_px = fe_spx(vp, 13);
            int st_step = st_px + 8;
            for (int s = 0; s < sh->stat_count && s < PSZ_SHOP_MAX_STATS; s++) {
                const PszShopStatRow *sr = &sh->stats[s];
                psz_hd_draw_text(ren, d_ix + 2, iy, st_px, 34, 58, 92, 255, sr->label);
                int vw = psz_hd_text_width(st_px, sr->value);
                if (sr->delta > 0)      psz_hd_draw_text(ren, d_ix + d_iw - vw - 2, iy, st_px, 18, 136, 68, 255, sr->value);
                else if (sr->delta < 0) psz_hd_draw_text(ren, d_ix + d_iw - vw - 2, iy, st_px, 196, 38, 44, 255, sr->value);
                else                    psz_hd_draw_text(ren, d_ix + d_iw - vw - 2, iy, st_px, 18, 26, 40, 255, sr->value);
                iy += st_step;
            }
            if (sh->stat_count > 0) {
                fe_fill_rect(ren, d_ix, iy + 2, d_iw, 1, 140, 174, 208, 185);
                iy += 10;
            }
            fe_draw_hd_wrapped(ren, d_ix, iy, d_iw, spx + 1, 4, 5, 28, 44, 68, 255,
                               sh->sel_desc[0] ? sh->sel_desc : "No description.");

            /* Pinned Action Button (orange-gold when actionable) */
            char btxt[44];
            if (sh->sel_price > 0) {
                char pb[20];
                psz_fmt_commas(pb, sizeof(pb), sh->sel_price);
                snprintf(btxt, sizeof(btxt), "%s - %s %s",
                         sh->action_label[0] ? sh->action_label : "Buy", pb, is_pd ? "PD" : "M");
            } else {
                snprintf(btxt, sizeof(btxt), "%s", sh->action_label[0] ? sh->action_label : "Select");
            }
            int by = ly + dh - btn_h - pad;
            psz_draw_glass_row(ren, d_ix, by, d_iw, btn_h, 4, 2, sh->sel_can_act, !sh->sel_can_act, btxt, "", 0);
        }

        /* 3. Clerk Speech Bubble (Root Menu greeting, bottom-right frosted PSZ stepped window!) */
        if (sh->view_mode == 1 && !sh->dialog_active && sh->dialog_text[0]) {
            int bx = fe_vx(vp, 548);
            int bw = fe_vw(vp, 392);
            int bh = fe_vh(vp, 112);
            int by = vp.y + vp.h - bh - fe_vh(vp, 22);
            int bhdr = fe_vh(vp, 28);
            if (bhdr < 22) bhdr = 22;
            psz_draw_dc_stepped_window(ren, bx, by, bw, bh, (bw * 48) / 100, bhdr, cut,
                                       sh->title[0] ? sh->title : "Clerk");
            fe_draw_hd_wrapped(ren, bx + pad, by + bhdr + 10, bw - pad * 2, fe_spx(vp, 14), 4, 3,
                               20, 30, 48, 255, sh->dialog_text);
        }

        /* 4. Confirm / Info Modal (stepped PSZ window over left columns, keeping Shopkeeper unobstructed!) */
        if (sh->dialog_active > 0) {
            int mw = fe_vw(vp, 356);
            int mh = fe_vh(vp, 178);
            int mhdr = fe_vh(vp, 30);
            if (mhdr < 24) mhdr = 24;
            int btn_h = fe_vh(vp, 32);
            if (btn_h < 26) btn_h = 26;
            int mx = lx + (fe_vw(vp, 610) - mw) / 2;
            int my = ly + (lh - mh) / 2;
            fe_fill_rect(ren, lx, ly, fe_vw(vp, 624), fe_vh(vp, 496), 10, 20, 38, 86);
            psz_draw_dc_stepped_window(ren, mx, my, mw, mh, (mw * 52) / 100, mhdr, cut,
                                       sh->title[0] ? sh->title : "Confirm");
            fe_draw_hd_wrapped(ren, mx + pad + 2, my + mhdr + 12, mw - pad * 2 - 4, fe_spx(vp, 14), 4, 3,
                               20, 30, 48, 255, sh->dialog_text[0] ? sh->dialog_text : "Confirm?");
            int by = my + mh - btn_h - pad;
            if (sh->dialog_active == 2) {
                int bw = (mw - pad * 3) / 2;
                psz_draw_glass_row(ren, mx + pad, by, bw, btn_h, 4, 2, sh->dialog_cursor == 0, 0, "Yes", "", 0);
                psz_draw_glass_row(ren, mx + pad * 2 + bw, by, bw, btn_h, 4, 2, sh->dialog_cursor == 1, 0, "No", "", 0);
            } else {
                psz_draw_glass_row(ren, mx + pad, by, mw - pad * 2, btn_h, 4, 2, 1, 0, "OK", "", 0);
            }
        }
        return;
    }

    /* Fallback Chrome (view_mode == 0: Guild Counter, Password Machine, Title Collector) */
    int lx = fe_vx(vp, 16);
    int lw = fe_vw(vp, 560);
    int ty = fe_vy(vp, 14);
    int th = fe_vh(vp, 38);
    if (th < 28) th = 28;

    psz_draw_glass_panel(ren, lx, ty, lw, th, 7);
    const char *title = psz_facility_title(fe->page_id);
    int tpx = fe_spx(vp, 16);
    psz_hd_draw_text(ren, lx + 16, ty + (th - tpx) / 2, tpx, 18, 26, 40, 255, title);
    psz_hd_draw_text(ren, lx + 17, ty + (th - tpx) / 2, tpx, 18, 26, 40, 150, title);

    int rx = lx + lw - 12;
    int bpx = fe_spx(vp, 13);
    if (fe->play_meseta >= 0) {
        char mn[24], mbuf[36];
        psz_fmt_commas(mn, sizeof(mn), fe->play_meseta);
        snprintf(mbuf, sizeof(mbuf), "%s Meseta", mn);
        int mw = psz_hd_text_width(bpx, mbuf);
        rx -= mw;
        psz_hd_draw_text(ren, rx, ty + (th - bpx) / 2, bpx, 30, 82, 158, 255, mbuf);
        rx -= 16;
    }
    if (fe->sub_cursor > 0) {
        char bbuf[28];
        snprintf(bbuf, sizeof(bbuf), "Pack %d/%d", fe->item_count, fe->sub_cursor);
        int bw = psz_hd_text_width(bpx, bbuf);
        rx -= bw;
        psz_hd_draw_text(ren, rx, ty + (th - bpx) / 2, bpx, 42, 74, 118, 255, bbuf);
    }

    const PszHintItem fhints[4] = {
        { ok_ic,        "Select" },
        { back_ic,      "Back" },
        { PSZ_PROMPT_L, "Prev Tab" },
        { PSZ_PROMPT_R, "Next Tab" }
    };
    psz_draw_floating_prompt_bar(ren, vp, prompts, plat, fhints, 4);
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
    int card_h = vp.h - margin * 2 - fe_vh(vp, 48);
    if (card_h < 340) card_h = 340;
    int cut = (tsc >= 2) ? 10 : 7;
    int rib_h = fe_vh(vp, 32);
    if (rib_h < 26) rib_h = 26;
    psz_draw_dc_stepped_window(ren, card_x, card_y, card_w, card_h, (card_w * 46) / 100, rib_h, cut, "Port Options");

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

/* Single-Screen PSZ Visual Chat Overlay (HUD[2]):
 * Keeps the live 3D world, character, and floating speech bubbles 100% unobstructed in the upper/center
 * viewport while docking a crisp stepped PSZ icy-blue Visual Chat touch pad in the bottom-right corner.
 * Maps *out_touch_rect 1:1 to the inner 256x192 canvas so mouse drawing, Send, Clear, Bubble Styles,
 * Presets, and Chat Log all work natively with pixel-accurate hits! */
static void psz_draw_desktop_visual_chat(SDL_Renderer *ren, SDL_Rect vp,
                                         SDL_Texture *tex_eng1,
                                         SDL_Texture *prompts[4][8],
                                         int plat, int confirm_south,
                                         const PszFrontendUiState *fe,
                                         SDL_Rect *out_touch_rect) {
    if (!ren || !tex_eng1) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    /* Keep top-left authentic DS HP/PP card & Party HUD visible over the live 3D scene */
    if (fe) {
        psz_draw_desktop_status_card(ren, vp, fe);
        psz_draw_desktop_party_hud(ren, vp, fe);
    }

    int cut = (vp.h >= 620) ? 10 : 7;
    int hdr_h = fe_vh(vp, 30);
    if (hdr_h < 24) hdr_h = 24;
    int pad_x = fe_vw(vp, 10);
    if (pad_x < 8) pad_x = 8;
    int pad_top = fe_vh(vp, 6);
    if (pad_top < 4) pad_top = 4;
    int foot_h = fe_vh(vp, 26);
    if (foot_h < 22) foot_h = 22;
    int margin_r = fe_vw(vp, 14);
    int margin_b = fe_vh(vp, 12);

    /* Size inner DS 256x192 Visual Chat pad comfortably (~48% viewport height, 4:3 exact aspect) */
    int pad_h = (vp.h * 48) / 100;
    if (pad_h < 216) pad_h = 216;
    if (pad_h > vp.h - hdr_h - foot_h - margin_b * 3) {
        pad_h = vp.h - hdr_h - foot_h - margin_b * 3;
    }
    int pad_w = (pad_h * 256) / 192;
    int max_w = (vp.w * 48) / 100;
    if (pad_w > max_w) {
        pad_w = max_w;
        pad_h = (pad_w * 192) / 256;
    }

    int win_w = pad_w + pad_x * 2;
    int win_h = hdr_h + pad_top + pad_h + foot_h + 6;
    int win_x = vp.x + vp.w - win_w - margin_r;
    int win_y = vp.y + vp.h - win_h - margin_b;

    psz_draw_dc_stepped_window(ren, win_x, win_y, win_w, win_h, (win_w * 54) / 100, hdr_h, cut, "Visual Chat");

    /* Crisp dark steel inner bevel framing the live 256x192 Visual Chat touch screen */
    SDL_Rect dst_vc = { win_x + pad_x, win_y + hdr_h + pad_top, pad_w, pad_h };
    fe_fill_rect(ren, dst_vc.x - 2, dst_vc.y - 2, dst_vc.w + 4, dst_vc.h + 4, 34, 58, 92, 245);
    fe_fill_rect(ren, dst_vc.x - 1, dst_vc.y - 1, dst_vc.w + 2, dst_vc.h + 2, 214, 232, 248, 255);
    SDL_RenderCopy(ren, tex_eng1, NULL, &dst_vc);
    if (out_touch_rect) *out_touch_rect = dst_vc;

    /* Compact PSZ footer prompt strip inside the window */
    {
        int fy = dst_vc.y + dst_vc.h + 4;
        int fpx = fe_spx(vp, 12);
        if (fpx < 10) fpx = 10;
        int ic = fpx + 4;
        int fx = win_x + pad_x;
        int ty = fy + (foot_h - fpx) / 2;

        const char *draw_lbl = "Mouse: Draw / Tap";
        psz_hd_draw_text(ren, fx, ty, fpx, 28, 72, 134, 255, draw_lbl);

        /* Right-aligned Close hint matching current controller */
        int eff_south = (plat == PSZ_PROMPT_PLAT_KB) ? 1 : confirm_south;
        int back_ic = eff_south ? PSZ_PROMPT_EAST : PSZ_PROMPT_SOUTH;
        const char *close_lbl = "Close";
        int cw = psz_hd_text_width(fpx, close_lbl);
        int rx = win_x + win_w - pad_x - cw;
        psz_hd_draw_text(ren, rx, ty, fpx, 22, 34, 52, 255, close_lbl);
        rx -= ic + 4;
        psz_draw_prompt_icon(ren, prompts, plat, back_ic, rx, fy + (foot_h - ic) / 2, ic);
        rx -= ic + 4;
        psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_NORTH, rx, fy + (foot_h - ic) / 2, ic);
    }
}

/* PSZ-Styled Quick Weapon Swap Menu (Bottom-Left overlay, replaces Target Info while open).
 * Behavior matches psz-godot's QuickWeaponMenu (5 visible rows, non-equipped weapons first,
 * currently equipped weapon sorted last to unequip to barehanded, Live Menu Walk enabled),
 * styled in authentic PSZ icy-blue stepped frosted glass with DS 16x16 weapon icons & [E] badge! */
static void psz_draw_desktop_quick_menu(SDL_Renderer *ren, SDL_Rect vp,
                                        SDL_Texture *menu_icons,
                                        SDL_Texture *prompts[4][8],
                                        int plat, int confirm_south,
                                        const PszQuickWeaponState *qm,
                                        int cursor) {
    if (!ren || !qm) return;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    const int max_vis = 5;
    int count = qm->count;
    if (count < 0) count = 0;
    if (count > PSZ_QUICK_MAX_WEAPONS) count = PSZ_QUICK_MAX_WEAPONS;
    int vis_rows = (count > 0) ? (count < max_vis ? count : max_vis) : 1;

    int cut = (vp.h >= 620) ? 9 : 7;
    int hdr_h = fe_vh(vp, 28);
    if (hdr_h < 22) hdr_h = 22;
    int row_h = fe_vh(vp, 30);
    if (row_h < 24) row_h = 24;
    int foot_h = fe_vh(vp, 24);
    if (foot_h < 20) foot_h = 20;

    int qw = fe_vw(vp, 308);
    if (qw < 244) qw = 244;
    int pad_x = fe_vw(vp, 12);
    if (pad_x < 10) pad_x = 10;
    int qh = hdr_h + 10 + vis_rows * row_h + 8 + foot_h + 6;
    int qx = vp.x + fe_vw(vp, 14);
    int qy = vp.y + vp.h - qh - fe_vh(vp, 14);

    /* Authentic PSZ icy-blue stepped frosted glass panel */
    {
        char hdr[32];
        snprintf(hdr, sizeof(hdr), "Quick Equip (%d)", count);
        psz_draw_dc_stepped_window(ren, qx, qy, qw, qh, (qw * 64) / 100, hdr_h, cut, hdr);
    }

    int ix = qx + pad_x;
    int iy = qy + hdr_h + 8;
    int iw = qw - pad_x * 2;

    if (count == 0) {
        int epx = fe_spx(vp, 14);
        const char *msg = "No equippable weapons";
        int mw = psz_hd_text_width(epx, msg);
        psz_hd_draw_text(ren, ix + (iw - mw) / 2, iy + (row_h - epx) / 2, epx, 68, 92, 122, 235, msg);
    } else {
        if (cursor < 0) cursor = 0;
        if (cursor >= count) cursor = count - 1;
        int top = 0;
        if (cursor >= max_vis) top = cursor - max_vis + 1;
        if (top > count - max_vis) top = count - max_vis;
        if (top < 0) top = 0;

        int need_sb = (count > max_vis);
        int sb_w = need_sb ? 9 : 0;
        int list_w = iw - (need_sb ? (sb_w + 5) : 0);

        int any_badge = 0;
        for (int vi = 0; vi < vis_rows && (top + vi) < count; vi++) {
            if (qm->entries[top + vi].equipped) { any_badge = 1; break; }
        }

        for (int vi = 0; vi < vis_rows && (top + vi) < count; vi++) {
            int idx = top + vi;
            const PszQuickWeaponEntry *e = &qm->entries[idx];
            int is_sel = (idx == cursor);
            int item_slot = -1;
            if (e->icon_bank == 0 && e->icon_spr < 9)      item_slot = (int)e->icon_spr;
            else if (e->icon_bank == 1 && e->icon_spr < 4) item_slot = 9 + (int)e->icon_spr;
            int badge_slot = e->equipped ? 13 : -1;
            char rtag[16];
            if (e->grind > 0) snprintf(rtag, sizeof(rtag), "+%u", (unsigned)e->grind);
            else if (e->equipped) snprintf(rtag, sizeof(rtag), "UNEQUIP");
            else rtag[0] = '\0';
            psz_draw_glass_row_icons(ren, ix, iy + vi * row_h, list_w, row_h,
                                     is_sel, 0, e->name, rtag, e->equipped ? 1 : 0,
                                     menu_icons, item_slot, badge_slot, any_badge);
        }

        if (need_sb) {
            int sbx = ix + list_w + 5;
            int sbh = vis_rows * row_h;
            psz_fill_chamfer(ren, sbx, iy, sb_w, sbh, 2, 212, 230, 246, 220);
            psz_draw_chamfer_border(ren, sbx, iy, sb_w, sbh, 2, 114, 148, 184, 230);
            int th = (sbh * vis_rows) / count;
            if (th < 18) th = 18;
            int max_top = count - vis_rows;
            int ty = iy + 2 + ((sbh - th - 4) * top) / (max_top > 0 ? max_top : 1);
            psz_fill_chamfer(ren, sbx + 2, ty, sb_w - 4, th, 2, 118, 158, 198, 248);
        }
    }

    /* Footer divider + crisp Confirm / Close prompts */
    {
        int fy = iy + vis_rows * row_h + 6;
        fe_fill_rect(ren, ix, fy - 2, iw, 1, 140, 174, 208, 175);
        int eff_south = (plat == PSZ_PROMPT_PLAT_KB) ? 1 : confirm_south;
        int ok_ic   = eff_south ? PSZ_PROMPT_SOUTH : PSZ_PROMPT_EAST;
        int back_ic = eff_south ? PSZ_PROMPT_EAST  : PSZ_PROMPT_SOUTH;
        int fpx = fe_spx(vp, 11);
        if (fpx < 10) fpx = 10;
        int ic = fpx + 4;
        int ty = fy + (foot_h - fpx) / 2;
        int fx = ix;

        int is_cur_eq = (count > 0 && cursor >= 0 && cursor < count && qm->entries[cursor].equipped);
        const char *ok_lbl = is_cur_eq ? "Unequip" : "Equip";
        psz_draw_prompt_icon(ren, prompts, plat, ok_ic, fx, fy + (foot_h - ic) / 2, ic);
        fx += ic + 4;
        psz_hd_draw_text(ren, fx, ty, fpx, 22, 34, 52, 255, ok_lbl);

        const char *back_lbl = "Close";
        int bw = psz_hd_text_width(fpx, back_lbl);
        int rx = ix + iw - bw;
        psz_hd_draw_text(ren, rx, ty, fpx, 22, 34, 52, 255, back_lbl);
        rx -= ic + 4;
        psz_draw_prompt_icon(ren, prompts, plat, back_ic, rx, fy + (foot_h - ic) / 2, ic);
    }
}

#endif /* PSZ_FRONTEND_UI_H */
