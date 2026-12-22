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

/* Draw icy-blue PSZ window with subtle scanlines and dark-navy chamfered title ribbon */
static void fe_draw_psz_window(SDL_Renderer *ren, int x, int y, int w, int h,
                               int text_sc, const char *title) {
    /* Soft drop shadow */
    fe_fill_rect(ren, x + 4, y + 5, w, h, 6, 12, 24, 115);
    /* Pale icy-blue PSZ panel (psz_style.gd BG: 0.66, 0.80, 0.91) */
    fe_fill_rect(ren, x, y, w, h, 168, 204, 232, 234);
    /* Subtle PSZ horizontal scanlines */
    SDL_SetRenderDrawColor(ren, 118, 160, 198, 34);
    for (int sy = y + 2; sy < y + h - 2; sy += 4) {
        SDL_RenderDrawLine(ren, x + 2, sy, x + w - 3, sy);
    }
    /* Crisp outer & inner bevel borders */
    fe_draw_rect(ren, x, y, w, h, 96, 134, 168, 255);
    fe_draw_rect(ren, x + 1, y + 1, w - 2, h - 2, 224, 240, 252, 210);

    /* Signature psz-godot MenuDesign.tsx diagonal-cut dark-navy header ribbon (#2a3448 + #1e2838) */
    int rib_h = 24 + text_sc * 6;
    int cut_w = (w * 80) / 100;
    fe_fill_rect(ren, x + 2, y + 2, cut_w, rib_h, 42, 52, 72, 255);
    fe_fill_rect(ren, x + 2 + cut_w, y + 2, 12, rib_h, 30, 40, 56, 255);
    fe_fill_rect(ren, x + 2, y + 2 + rib_h, w - 4, 2, 42, 52, 72, 255);
    if (title && title[0]) {
        int tx = x + 14;
        int ty = y + 2 + (rib_h - 7 * text_sc) / 2;
        psz_ui_draw_text(ren, tx + 1, ty + 1, text_sc, 0, 0, 0, 150, title);
        psz_ui_draw_text(ren, tx, ty, text_sc, 255, 255, 255, 255, title);
    }
}

/* Draw PSZ pill row (MenuDesign.tsx: white unselected, #f0a020->#f8c840 orange-gold with dark #1a1a2a text!) */
static void fe_draw_pill(SDL_Renderer *ren, int x, int y, int w, int h,
                         int selected, int text_sc, const char *left_txt, const char *right_txt,
                         const char *sub_txt) {
    if (selected) {
        fe_fill_rect(ren, x, y, w, h, 244, 178, 44, 255);
        fe_fill_rect(ren, x + 2, y + 2, w - 4, h / 3, 248, 200, 64, 180);
        fe_draw_rect(ren, x, y, w, h, 208, 128, 16, 255);
        fe_draw_rect(ren, x + 1, y + 1, w - 2, h - 2, 208, 128, 16, 255);
        int py = y + h / 2;
        fe_fill_rect(ren, x + 8, py - 4, 8, 8, 26, 26, 42, 255);
    } else {
        fe_fill_rect(ren, x, y, w, h, 255, 255, 255, 224);
        fe_draw_rect(ren, x, y, w, h, 150, 180, 210, 200);
    }

    int tx = x + (selected ? 24 : 14);
    int main_y = (sub_txt && sub_txt[0]) ? (y + 6) : (y + (h - 7 * text_sc) / 2);
    psz_ui_draw_text(ren, tx, main_y, text_sc, 26, 26, 42, 255, left_txt);

    if (right_txt && right_txt[0]) {
        int rw = psz_ui_text_width(right_txt, text_sc);
        int rx = x + w - rw - 12;
        psz_ui_draw_text(ren, rx, main_y, text_sc, 42, 52, 72, 255, right_txt);
    }

    if (sub_txt && sub_txt[0]) {
        int sub_y = main_y + 7 * text_sc + 5;
        psz_ui_draw_text(ren, tx, sub_y, 1,
                         selected ? 42 : 58, selected ? 24 : 74, selected ? 4 : 90, 255, sub_txt);
    }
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

/* Render custom psz-godot Single-Screen Frontend UI over the live widescreen 3D Eng0 backdrop.
 * Returns:
 *   0 = not a frontend state (caller falls back to normal gameplay/overlay logic)
 *   1 = custom frontend UI drawn; suppress raw DS sub-screen overlay
 *   2 = custom frontend UI drawn AND request raw transparent DS sub-screen (e.g. Title logo or Name keyboard)
 */
static int psz_draw_single_screen_frontend(SDL_Renderer *ren, SDL_Rect vp,
                                           SDL_Texture *tex_eng1_alpha,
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
        /* Custom controlled Single-Screen Title Emblem rendered over the full-bleed widescreen
         * 3D swirling clouds & celestial pillar (zero Eng1 slicing!). */
        const char *main_title = "PHANTASY STAR";
        const char *sub_zero   = "ZERO";
        int tsc_big = (vp.h >= 620) ? 5 : ((vp.h >= 460) ? 4 : 3);
        int zsc     = (vp.h >= 620) ? 3 : 2;
        int tw = psz_ui_text_width(main_title, tsc_big);
        int zw = psz_ui_text_width(sub_zero, zsc);
        int tx0 = vp.x + (vp.w - tw) / 2;
        int ty0 = vp.y + (vp.h * 11) / 100;

        /* Luminous celestial ring accent behind the emblem */
        int bar_w = tw + 52;
        int bar_x = vp.x + (vp.w - bar_w) / 2;
        int bar_y = ty0 + 7 * tsc_big + 10;
        fe_fill_rect(ren, bar_x, bar_y, bar_w, 3, 56, 189, 248, 225);
        fe_fill_rect(ren, bar_x + 24, bar_y - 2, bar_w - 48, 1, 224, 244, 255, 190);

        /* Crisp metallic-ice title typography with deep celestial drop shadow */
        psz_ui_draw_text(ren, tx0 + 3, ty0 + 3, tsc_big, 4, 12, 28, 220, main_title);
        psz_ui_draw_text(ren, tx0, ty0, tsc_big, 238, 248, 255, 255, main_title);
        int zx0 = vp.x + (vp.w - zw) / 2;
        int zy0 = bar_y + 12;
        psz_ui_draw_text(ren, zx0 + 2, zy0 + 2, zsc, 4, 12, 28, 220, sub_zero);
        psz_ui_draw_text(ren, zx0, zy0, zsc, 125, 211, 252, 255, sub_zero);

        /* Blinking gold "PRESS START" prompt (exact psz-godot title_screen.gd cadence!) */
        int blink_gold = ((st->frame_tick / 28) & 1) == 0;
        const char *prompt = "PRESS START";
        int psc = (vp.h >= 540) ? 3 : 2;
        int ic = (vp.h >= 540) ? 28 : 22;
        int pw = psz_ui_text_width(prompt, psc);
        int pill_w = pw + ic + 42;
        int pill_h = ic + 20;
        int px = vp.x + (vp.w - pill_w) / 2;
        int py = vp.y + vp.h - pill_h - 50;

        fe_fill_rect(ren, px, py, pill_w, pill_h, 10, 18, 34, 178);
        fe_draw_rect(ren, px, py, pill_w, pill_h,
                     blink_gold ? 255 : 140, blink_gold ? 204 : 184, blink_gold ? 0 : 228, 220);

        psz_draw_prompt_icon(ren, prompts, plat, PSZ_PROMPT_START, px + 14, py + (pill_h - ic) / 2, ic);
        int tx = px + 14 + ic + 12;
        int ty = py + (pill_h - 7 * psc) / 2;
        psz_ui_draw_text(ren, tx + 2, ty + 2, psc, 0, 0, 0, 210, prompt);
        psz_ui_draw_text(ren, tx, ty, psc,
                         blink_gold ? 255 : 230, blink_gold ? 204 : 237, blink_gold ? 0 : 243, 255, prompt);

        const char *ver = "PHANTASY STAR ZERO  |  SINGLE-SCREEN EDITION (F1: SETTINGS)";
        int vw = psz_ui_text_width(ver, 1);
        int vx = vp.x + (vp.w - vw) / 2;
        int vy = py + pill_h + 14;
        psz_ui_draw_text(ren, vx + 1, vy + 1, 1, 0, 0, 0, 200, ver);
        psz_ui_draw_text(ren, vx, vy, 1, 196, 212, 230, 220, ver);
        return 1;
    }

    /* Left-side card geometry matching psz-godot-port (leaves unobstructed right side for 3D character!) */
    int margin = (vp.w >= 900) ? 26 : 14;
    int card_w = (vp.w * 42) / 100;
    if (card_w < 290) card_w = 290;
    if (card_w > 460) card_w = 460;
    int card_x = vp.x + margin;
    int card_y = vp.y + margin;
    int card_h = vp.h - margin * 2 - 44;
    if (card_h < 280) card_h = 280;
    int rib_h = 24 + tsc * 6;
    int inner_x = card_x + 12;
    int inner_w = card_w - 24;
    int cur_y = card_y + 14 + rib_h;

    /* ---- 2. SELECT FILE / SELECT MODE (GS 3 / ov014) ---- */
    if (st->gs == 3) {
        if (st->page_id == 0) {
            int spg = (st->save_page >= 0 && st->save_page < 5) ? st->save_page : 0;
            char sf_title[64];
            snprintf(sf_title, sizeof(sf_title), "SELECT FILE  -  PAGE %d / 5", spg + 1);
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, sf_title);

            /* 5-Page (15-Slot) Bank Selector Bar (L / R switches pages) */
            {
                int tab_h = 20;
                int tab_gap = 6;
                int tab_w = (inner_w - tab_gap * 4) / 5;
                for (int pi = 0; pi < 5; pi++) {
                    int tx = inner_x + pi * (tab_w + tab_gap);
                    int active = (pi == spg);
                    fe_fill_rect(ren, tx, cur_y, tab_w, tab_h,
                                 active ? 42 : 216, active ? 132 : 228, active ? 210 : 242,
                                 active ? 245 : 215);
                    fe_draw_rect(ren, tx, cur_y, tab_w, tab_h,
                                 active ? 148 : 140, active ? 220 : 168, active ? 255 : 196, 235);
                    char tlbl[16];
                    snprintf(tlbl, sizeof(tlbl), "%d-%d", pi * 3 + 1, pi * 3 + 3);
                    int tw = psz_ui_text_width(tlbl, 1);
                    psz_ui_draw_text(ren, tx + (tab_w - tw) / 2, cur_y + (tab_h - 7) / 2, 1,
                                     active ? 255 : 44, active ? 255 : 64, active ? 255 : 92, 255, tlbl);
                }
                cur_y += tab_h + 7;
            }

            int row_h = (card_h - rib_h - 88) / 5;
            if (row_h > 58) row_h = 58;
            if (row_h < 34) row_h = 34;

            for (int i = 0; i < 3; i++) {
                const PszFrontendSlot *sl = &st->slots[i];
                int slot_num = spg * 3 + i + 1;
                char left[48], right[32], sub[64];
                if (sl->occupied) {
                    snprintf(left, sizeof(left), "%d. %s", slot_num, sl->name[0] ? sl->name : "HUNTER");
                    snprintf(right, sizeof(right), "LV %d", sl->level > 0 ? sl->level : 1);
                    snprintf(sub, sizeof(sub), "%s  (%s %s)",
                             psz_class_name_safe(sl->class_id),
                             psz_class_race_safe(sl->class_id),
                             psz_class_arch_safe(sl->class_id));
                } else {
                    snprintf(left, sizeof(left), "%d. NEW CHARACTER", slot_num);
                    right[0] = '\0';
                    snprintf(sub, sizeof(sub), "Empty Save Slot %d of 15 - Create a new Hunter", slot_num);
                }
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc, left, right, sub);
                cur_y += row_h + 6;
            }
            cur_y += 3;
            int aux_h = (row_h > 42) ? 38 : 32;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, aux_h, st->cursor == 3, tsc, "OPTIONS / VISUAL CHAT", NULL, NULL);
            cur_y += aux_h + 6;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, aux_h, st->cursor == 4, tsc, "RETURN TO TITLE", NULL, NULL);

            const PszHintItem hints[4] = {
                { ok_ic, "SELECT" }, { back_ic, "TITLE" }, { PSZ_PROMPT_L, "PREV PAGE" }, { PSZ_PROMPT_R, "NEXT PAGE" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 1;
        }

        if (st->page_id == 2) {
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "SELECT MODE");
            /* Active Character Summary Box */
            int as = (st->active_slot >= 0 && st->active_slot < 3) ? st->active_slot : 0;
            const PszFrontendSlot *sl = &st->slots[as];
            int sum_h = 48;
            fe_fill_rect(ren, inner_x, cur_y, inner_w, sum_h, 232, 242, 252, 224);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, sum_h, 124, 158, 192, 220);
            char hdr_line[64], det_line[80];
            snprintf(hdr_line, sizeof(hdr_line), "%s   LV %d",
                     sl->name[0] ? sl->name : "HUNTER", sl->level > 0 ? sl->level : 1);
            snprintf(det_line, sizeof(det_line), "%s (%s)  |  %d MESETA",
                     psz_class_name_safe(sl->class_id), psz_class_race_safe(sl->class_id), sl->meseta);
            psz_ui_draw_text(ren, inner_x + 12, cur_y + 8, tsc, 20, 32, 54, 255, hdr_line);
            psz_ui_draw_text(ren, inner_x + 12, cur_y + 8 + 7 * tsc + 6, 1, 56, 84, 120, 255, det_line);
            cur_y += sum_h + 10;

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
            int row_h = (card_h - (cur_y - card_y) - 18) / 5 - 6;
            if (row_h > 54) row_h = 54;
            if (row_h < 36) row_h = 36;
            for (int i = 0; i < 5; i++) {
                fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc,
                             k_modes[i], NULL, (row_h >= 42) ? k_mode_subs[i] : NULL);
                cur_y += row_h + 6;
            }

            const PszHintItem hints[4] = {
                { ok_ic, "CONFIRM" }, { back_ic, "CHANGE FILE" }, { PSZ_PROMPT_L, "ROTATE" }, { PSZ_PROMPT_R, "ROTATE" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 1;
        }

        if (st->page_id == 1) {
            /* Centered Delete Confirmation Modal */
            int mw = 360, mh = 180;
            int mx = vp.x + (vp.w - mw) / 2;
            int my = vp.y + (vp.h - mh) / 2;
            fe_draw_psz_window(ren, mx, my, mw, mh, tsc, "DELETE CHARACTER?");
            psz_ui_draw_text(ren, mx + 20, my + rib_h + 22, 1, 24, 34, 52, 255, "ERASE THIS CHARACTER PERMANENTLY?");
            fe_draw_pill(ren, mx + 20, my + rib_h + 46, mw - 40, 36, st->cursor == 0, tsc, "YES - DELETE", NULL, NULL);
            fe_draw_pill(ren, mx + 20, my + rib_h + 90, mw - 40, 36, st->cursor != 0, tsc, "NO - CANCEL", NULL, NULL);
            const PszHintItem hints[2] = { { ok_ic, "CONFIRM" }, { back_ic, "CANCEL" } };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
            return 1;
        }
        return 2; /* Other ov014 sub-pages (e.g. rename keyboard): show transparent DS sub-screen */
    }

    /* ---- 3. CREATE CHARACTER / DRESSING ROOM (GS 9 / ov011) ---- */
    if (st->gs == 9) {
        if (st->page_id == 0) {
            int in_cls = st->sub_cursor; /* 0=Race, 1=Human, 2=CAST, 3=Newman */
            if (in_cls == 0) {
                fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "CREATE CHARACTER - RACE");
                int row_h = 54;
                for (int r = 0; r < 3; r++) {
                    char rtag[24];
                    snprintf(rtag, sizeof(rtag), "%d CLASSES", k_psz_race_class_cnt[r]);
                    fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == r, tsc,
                                 k_psz_race_names[r], rtag, NULL);
                    cur_y += row_h + 8;
                }
                int sel_r = (st->cursor >= 0 && st->cursor < 3) ? st->cursor : 0;
                int info_h = card_y + card_h - cur_y - 14;
                if (info_h > 44) {
                    fe_fill_rect(ren, inner_x, cur_y + 4, inner_w, info_h, 232, 242, 252, 224);
                    fe_draw_rect(ren, inner_x, cur_y + 4, inner_w, info_h, 124, 158, 192, 220);
                    psz_ui_draw_text(ren, inner_x + 10, cur_y + 14, 1, 20, 36, 62, 255, k_psz_race_desc[sel_r]);
                    psz_ui_draw_text(ren, inner_x + 10, cur_y + 32, 1, 56, 92, 138, 255, k_psz_race_perk[sel_r]);
                }
                const PszHintItem hints[2] = { { ok_ic, "NEXT: CLASS" }, { back_ic, "FILE SELECT" } };
                fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
            } else {
                int r_idx = (in_cls >= 1 && in_cls <= 3) ? (in_cls - 1) : 0;
                char hdr[48];
                snprintf(hdr, sizeof(hdr), "SELECT CLASS - %s", k_psz_race_names[r_idx]);
                fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, hdr);
                int cnt = k_psz_race_class_cnt[r_idx];
                int row_h = (card_h - rib_h - 36) / cnt - 6;
                if (row_h > 50) row_h = 50;
                if (row_h < 32) row_h = 32;
                for (int i = 0; i < cnt; i++) {
                    int cid = k_psz_race_classes[r_idx][i];
                    fe_draw_pill(ren, inner_x, cur_y, inner_w, row_h, st->cursor == i, tsc,
                                 psz_class_name_safe(cid), psz_class_arch_safe(cid), NULL);
                    cur_y += row_h + 6;
                }
                const PszHintItem hints[2] = { { ok_ic, "NEXT: CUSTOMIZE" }, { back_ic, "RACE SELECT" } };
                fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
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
            int row_h = (card_h - rib_h - 34) / nrows - 6;
            if (row_h > 46) row_h = 46;
            if (row_h < 30) row_h = 30;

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
                cur_y += row_h + 6;
            }
            const PszHintItem hints[5] = {
                { ok_ic, "NEXT" }, { PSZ_PROMPT_WEST, "TEST VOICE" },
                { PSZ_PROMPT_L, "ROTATE" }, { PSZ_PROMPT_R, "ROTATE" }, { back_ic, "BACK" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 5);
            return 1;
        }

        if (st->page_id == 2) {
            /* Name Entry: keep the DS keyboard + its own top name preview box completely unobstructed;
             * render only the sleek bottom CC0 hint bar! */
            const PszHintItem hints[4] = {
                { ok_ic, "TYPE" }, { back_ic, "BACKSPACE" }, { PSZ_PROMPT_L, "CHARSET" }, { PSZ_PROMPT_START, "FINISH" }
            };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 4);
            return 2; /* Keep real ov011 DS on-screen keyboard transparently interactive! */
        }

        if (st->page_id == 3) {
            fe_draw_psz_window(ren, card_x, card_y, card_w, card_h, tsc, "CONFIRM CHARACTER");
            int sum_h = 136;
            fe_fill_rect(ren, inner_x, cur_y, inner_w, sum_h, 232, 242, 252, 230);
            fe_draw_rect(ren, inner_x, cur_y, inner_w, sum_h, 124, 158, 192, 220);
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
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 16, tsc, 20, 32, 54, 255, l1);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 52, 1, 42, 74, 118, 255, l2);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 76, 1, 56, 86, 122, 255, l3);
            psz_ui_draw_text(ren, inner_x + 14, cur_y + 106, 1, 186, 108, 12, 255, "CREATE THIS CHARACTER AND SAVE?");
            cur_y += sum_h + 14;

            fe_draw_pill(ren, inner_x, cur_y, inner_w, 46, st->cursor == 0, tsc, "YES - CREATE CHARACTER", NULL, NULL);
            cur_y += 54;
            fe_draw_pill(ren, inner_x, cur_y, inner_w, 46, st->cursor != 0, tsc, "NO - EDIT NAME", NULL, NULL);

            const PszHintItem hints[2] = { { ok_ic, "CONFIRM" }, { back_ic, "BACK" } };
            fe_draw_hint_bar(ren, vp, prompts, plat, hints, 2);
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

/* Crisp PSZ 2px-black-outlined horizontal HP / PP / Enemy gauge */
static void psz_draw_slanted_bar(SDL_Renderer *ren, int x, int y, int w, int h, int pct,
                                 uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
    if (w <= 6 || h <= 4) return;
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    /* Crisp 2px dark steel border + light gray-blue recessed track */
    fe_fill_rect(ren, x, y, w, h, 24, 34, 48, 255);
    fe_fill_rect(ren, x + 2, y + 2, w - 4, h - 4, 214, 226, 240, 250);
    int inner_w = w - 4;
    int inner_h = h - 4;
    int fw = (inner_w * pct) / 100;
    if (fw > 0 && inner_h > 0) {
        fe_fill_rect(ren, x + 2, y + 2, fw, inner_h, r, g, b, a);
        int gloss_h = inner_h / 3;
        if (gloss_h >= 1) {
            uint8_t rr = (r + 64 > 255) ? 255 : (uint8_t)(r + 64);
            uint8_t gg = (g + 64 > 255) ? 255 : (uint8_t)(g + 64);
            uint8_t bb = (b + 64 > 255) ? 255 : (uint8_t)(b + 64);
            fe_fill_rect(ren, x + 2, y + 2, fw, gloss_h, rr, gg, bb, a);
        }
    }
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
    int px_h = (h * 62) / 100;
    if (px_h < 13) px_h = 13;
    if (px_h > 24 && sc <= 2) px_h = 24;
    int ty = y + (h - px_h) / 2;
    int pad_x = 10;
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
    int ic = (vp.h >= 720) ? 20 : ((vp.h >= 500) ? 16 : 14);
    int px_h = (vp.h >= 720) ? 18 : 14;
    int bar_h = ic + 8;
    int pad_x = 14;
    int total_w = pad_x * 2;
    for (int i = 0; i < count; i++) {
        total_w += ic + 5 + psz_hd_text_width(px_h, items[i].label);
        if (i + 1 < count) total_w += 14;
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
        cx += ic + 5;
        psz_hd_draw_text(ren, cx, ty, px_h, 242, 246, 255, 255, items[i].label);
        cx += psz_hd_text_width(px_h, items[i].label) + 14;
    }
}

/* Authentic PSZ Stepped Player Status Card (SVG stepped silhouette + 6-seg PB orb + HD typography!) */
static void psz_draw_desktop_status_card(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe) {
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

    /* Top-left tall tab: red P1 square + crisp player name */
    int hdr_px = (h * 19) / 100;
    if (hdr_px < 13) hdr_px = 13;
    int sq = (hdr_px * 56) / 100;
    if (sq < 6) sq = 6;
    int sq_x = x + (w * 18) / 460;
    int sq_y = y + (h * 27) / 184 - sq / 2;
    fe_fill_rect(ren, sq_x, sq_y, sq, sq, 218, 42, 52, 255);
    fe_draw_rect(ren, sq_x, sq_y, sq, sq, 52, 18, 22, 255);
    psz_hd_draw_text(ren, sq_x + sq + 5, y + (h * 26) / 184 - hdr_px / 2, hdr_px, 18, 24, 38, 255, pname);

    /* Top-right lower shoulder: crisp outlined golden star + "Lv N" */
    char lvbuf[20];
    snprintf(lvbuf, sizeof(lvbuf), "Lv %d", fe->play_lv > 0 ? fe->play_lv : 1);
    int lv_px = (h * 17) / 100;
    if (lv_px < 12) lv_px = 12;
    int lvw = psz_hd_text_width(lv_px, lvbuf);
    int lvx = x + w - lvw - (w * 20) / 460;
    int lvy = y + (h * 36) / 184 - lv_px / 2;
    int st_sz = (lv_px * 90) / 100;
    if (sk && sk->star_lv) {
        SDL_Rect sdst = { lvx - st_sz - 3, lvy + (lv_px - st_sz) / 2, st_sz, st_sz };
        SDL_RenderCopy(ren, sk->star_lv, NULL, &sdst);
    }
    psz_hd_draw_text(ren, lvx, lvy, lv_px, 18, 24, 38, 255, lvbuf);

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
    int orb_r = (bh * 46) / 100;
    if (orb_r < 14) orb_r = 14;
    int orb_cx = bx + orb_r + 5;
    int orb_cy = by + bh / 2;
    psz_draw_psz_pb_orb(ren, orb_cx, orb_cy, orb_r, pb);

    /* HP & PP stacked cleanly on the right of the PB orb */
    int gx = orb_cx + orb_r + 8;
    int gw = (bx + bw - 6) - gx;
    if (gw < 68) gw = 68;
    int half_h = (bh - 4) / 2;
    int val_px = (half_h * 58) / 100;
    if (val_px < 12) val_px = 12;
    int bar_h = (half_h * 34) / 100;
    if (bar_h < 7) bar_h = 7;
    if (bar_h > 11) bar_h = 11;
    char vb[24];

    /* HP row */
    int r0y = by + 2;
    psz_hd_draw_title(ren, gx, r0y, val_px, 168, 255, 206, 255, "HP");
    snprintf(vb, sizeof(vb), "%d/ %d", hp, fe->play_max_hp);
    psz_hd_draw_text(ren, gx + gw - psz_hd_text_width(val_px, vb), r0y, val_px, 16, 22, 34, 255, vb);
    uint8_t hr = (hp_pct <= 25) ? 236 : (hp_pct <= 50 ? 244 : 64);
    uint8_t hg = (hp_pct <= 25) ? 62  : (hp_pct <= 50 ? 186 : 220);
    uint8_t hb = (hp_pct <= 25) ? 70  : (hp_pct <= 50 ? 48  : 132);
    psz_draw_slanted_bar(ren, gx, r0y + half_h - bar_h - 1, gw, bar_h, hp_pct, hr, hg, hb, 255);

    /* PP row */
    int r1y = by + 2 + half_h;
    psz_hd_draw_title(ren, gx, r1y, val_px, 168, 232, 255, 255, "PP");
    snprintf(vb, sizeof(vb), "%d/ %d", pp, fe->play_max_pp);
    psz_hd_draw_text(ren, gx + gw - psz_hd_text_width(val_px, vb), r1y, val_px, 16, 22, 34, 255, vb);
    psz_draw_slanted_bar(ren, gx, r1y + half_h - bar_h - 1, gw, bar_h, pp_pct, 82, 196, 250, 255);
}

/* Authentic PSZ Asymmetric Bottom-Right Status Panel (SVG stepped bottom notch + ◄ [L] 1/4 [R] ►!) */
static void psz_draw_desktop_info_panel(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe,
                                        int info_page, int compact, int res_scale, int fps_mode,
                                        int confirm_south, const char *gpu_tag) {
    int w = fe_vw(vp, compact ? 268 : 374);
    int h = fe_vh(vp, compact ? 228 : 246);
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
    int row_px = (rh * 58) / 100;
    if (row_px < 13) row_px = 13;
    if (row_px > 24) row_px = 24;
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

    /* Left PSZ Icy-Blue Menu Box below Status Card (SVG 9-slice with scanlines!) */
    int lx = fe_vx(vp, 6);
    int ly = fe_vy(vp, 104);
    int lw = fe_vw(vp, 226);
    if (lw < 210) lw = 210;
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
        if (dpx > 24) dpx = 24;
        int pad_x = fe_vw(vp, 22);
        int pad_y = fe_vh(vp, 26);
        int max_w = dw - pad_x * 2;
        if (psz_hd_text_width(dpx, desc) <= max_w) {
            psz_hd_draw_text(ren, dx + pad_x, dy + pad_y, dpx, 18, 24, 38, 255, desc);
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
            psz_hd_draw_text(ren, dx + pad_x, dy + pad_y - 3, dpx, 18, 24, 38, 255, l1);
            if (l2[0]) psz_hd_draw_text(ren, dx + pad_x, dy + pad_y - 3 + dpx + 3, dpx, 18, 24, 38, 255, l2);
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

    if (fe->hud_id != 3) {
        psz_draw_desktop_info_panel(ren, vp, fe, info_page, 1, res_scale, fps_mode, confirm_south, gpu_tag);
    }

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

/* Draw positional button badges (West / South / East) + compact R Flip pill anchored to dst_pal (#102). */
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
        int ty = ry + ((ts == 2) ? 5 : 4);
        psz_ui_draw_text(ren, tx, ty, ts,
                         is_ko ? 186 : (is_away ? 84 : 20),
                         is_ko ? 32  : (is_away ? 102 : 30),
                         is_ko ? 40  : (is_away ? 124 : 48), 255, nm);

        char val[24];
        if (is_ko) snprintf(val, sizeof(val), "KO");
        else if (is_away) snprintf(val, sizeof(val), "AWAY");
        else snprintf(val, sizeof(val), "%d/%d", hp, pm->max_hp);
        int vw = psz_ui_text_width(val, 1);
        psz_ui_draw_text(ren, x0 + card_w - vw - cut - 4, ry + ((ts == 2) ? 9 : 4), 1,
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

/* Native PSZ-Style Target Lock-On Bar (Top-Center for Enemies; Bottom-Left for Items/NPCs) */
static void psz_draw_desktop_target_hud(SDL_Renderer *ren, SDL_Rect vp, const PszFrontendUiState *fe) {
    if (!fe || fe->target_mode <= 0 || !fe->target_name[0]) return;
    int mode = fe->target_mode;
    int ts = (vp.w >= 1400) ? 2 : 1;

    /* Enemies: sleek PSZ icy-blue top-center chamfered lock-on bar */
    if (mode == 1) {
        const char *sub_pill = NULL;
        uint8_t pr = 216, pg = 58, pb = 64;
        if (fe->target_attr == 0)      { sub_pill = "NATIVE";  pr = 34;  pg = 148; pb = 74; }
        else if (fe->target_attr == 1) { sub_pill = "BEAST";   pr = 212; pg = 122; pb = 14; }
        else if (fe->target_attr == 2) { sub_pill = "MACHINE"; pr = 36;  pg = 126; pb = 198; }
        else if (fe->target_attr == 3) { sub_pill = "DARK";    pr = 138; pg = 58;  pb = 204; }

        int card_w = fe_vw(vp, 274);
        if (card_w < 216) card_w = 216;
        int card_h = (ts == 2) ? 48 : 34;
        int x0 = vp.x + (vp.w - card_w) / 2;
        int y0 = fe_vy(vp, 12);
        int cut = (ts == 2) ? 8 : 6;

        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        psz_draw_glass_panel(ren, x0, y0, card_w, card_h, cut);

        int name_w = psz_ui_text_width(fe->target_name, ts);
        int pill_w = sub_pill ? (psz_ui_text_width(sub_pill, 1) + 12) : 0;
        int total_w = name_w + (pill_w ? (pill_w + 8) : 0);
        int sx = x0 + (card_w - total_w) / 2;
        int sy = y0 + ((ts == 2) ? 7 : 5);
        if (sub_pill) {
            int ph = (ts == 2) ? 15 : 12;
            psz_fill_chamfer(ren, sx, sy, pill_w, ph, 3, pr, pg, pb, 245);
            psz_ui_draw_text(ren, sx + 6, sy + (ph - 7) / 2, 1, 252, 254, 255, 255, sub_pill);
            sx += pill_w + 8;
        }
        psz_ui_draw_text(ren, sx, sy + ((ts == 2) ? 1 : 2), ts, 20, 30, 48, 255, fe->target_name);

        int bx = x0 + cut + 10;
        int bw = card_w - (cut + 10) * 2;
        int bh = (ts == 2) ? 8 : 6;
        int by = y0 + card_h - bh - ((ts == 2) ? 7 : 5);
        psz_draw_slanted_bar(ren, bx, by, bw, bh, 100, 226, 62, 70, 255);
        return;
    }

    /* Dropped Items / Objects / NPC Interact: sleek PSZ icy-blue + white bottom-left card */
    int pad = fe_vw(vp, 14);
    int card_w = fe_vw(vp, 304);
    if (card_w < 236) card_w = 236;
    int has_desc = (fe->target_desc[0] != '\0');
    int hdr_h = (ts == 2) ? 24 : 18;
    int body_h = (ts == 2) ? (has_desc ? 66 : 36) : (has_desc ? 50 : 28);
    int card_h = hdr_h + body_h;
    int x0 = vp.x + pad;
    int y0 = vp.y + vp.h - card_h - pad;
    int cut = (ts == 2) ? 8 : 6;

    const char *tag = "TARGET";
    const char *sub_pill = NULL;
    char extra_pill[20];
    extra_pill[0] = '\0';

    if (mode == 3) {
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
        psz_fill_chamfer(ren, px, py, pw, ph, 3, 244, 152, 24, 245);
        psz_ui_draw_text(ren, px + 5, py + (ph - 7) / 2, 1, 20, 24, 36, 255, sub_pill);
    }

    psz_draw_psz_inner_box(ren, x0 + 6, y0 + hdr_h + 2, card_w - 12, body_h - 8);

    int nx = x0 + 14;
    int ny = y0 + hdr_h + ((ts == 2) ? 8 : 6);
    psz_ui_draw_text(ren, nx, ny, ts, 20, 30, 48, 255, fe->target_name);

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
