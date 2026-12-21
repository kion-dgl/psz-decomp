// FUN_overlay_11__0211fa8c - readable. matched: src/ov011/FUN_overlay_11__0211fa8c.c
/* Redraw modified keyboard text and submit all soft keyboard UI sprites (tabs, arrows, caret, cursor). */
#define OV_SELF_0211FA8C
#define OV011_ARM_G2D_MTX
#include "psz_ov011.h"

void CharCreate_KbRender(CharCreateKb *kb)
{
    CharCreateSpriteDraw title_spr, bg_spr, tab_spr, action_spr, caret_spr;
    CharCreateSpriteDraw page_sel_spr, arrow_spr, cursor_spr, special_spr, cover_spr;
    int caret_idx, is_wide_caret, char_step;
    unsigned int col, row, key_code;

    if (kb->pending_action) {
        int wide_mode;
        TextBoxCanvas_ClearSurface(kb->text_canvas, 0);
        wide_mode = 0;
        if (kb->input_mode <= 3u && ((1u << kb->input_mode) & CHARCREATE_KB_WIDE_MODE_MASK))
            wide_mode = 1;
        if (wide_mode == 0)
            TextLayer_DrawControlStr(kb->text_canvas, kb->ascii_buf, 8, 0, 2);
        else
            TextLayer_DrawWideStr(kb->text_canvas, kb->wide_buf, 8, 0, 2);
    }

    NNS_G2dPushMtx();
    {
        int show_title;
        switch (kb->input_mode) {
        case 1:
        case 3:
            show_title = 1;
            break;
        default:
            show_title = 0;
            break;
        }
        if (show_title) {
            vec16_zero(&title_spr);
            G10_IconApplyDefaults(&title_spr);
            title_spr.x = 0x5a000u;
            title_spr.y = 0xd8000u;
            title_spr.glyph = 12;
            SubHudSprite_Submit(&title_spr, OV_U32(kb->sprite_handles[0]));
        }
    }

    vec16_zero(&bg_spr);
    G10_IconApplyDefaults(&bg_spr);
    bg_spr.x = 0x1c000u;
    bg_spr.y = 0xfa000u;
    bg_spr.glyph = 0;
    SubHudSprite_Submit(&bg_spr, CharCreate_KbGetActiveSprite(kb));

    vec16_zero(&tab_spr);
    G10_IconApplyDefaults(&tab_spr);
    tab_spr.x = 0x47000u;
    tab_spr.y = 0xe6000u;
    if (kb->input_mode != 3u)
        tab_spr.glyph = 1;
    else
        tab_spr.glyph = 16;
    SubHudSprite_Submit(&tab_spr, OV_U32(kb->sprite_handles[0]));

    vec16_zero(&action_spr);
    G10_IconApplyDefaults(&action_spr);
    action_spr.x = 0x22000u;
    action_spr.y = 0x14c000u;
    action_spr.glyph = 2;
    SubHudSprite_Submit(&action_spr, OV_U32(kb->sprite_handles[0]));

    kb->caret_blink = OV_S16(kb->caret_blink + 1);
    if (kb->caret_blink > 10) {
        caret_idx = kb->cursor_pos;
        if (caret_idx >= kb->max_len)
            caret_idx = kb->max_len - 1;
        is_wide_caret = kb->input_mode == 1u || kb->input_mode == 3u;
        char_step = is_wide_caret ? 10 : 5;
        vec16_zero(&caret_spr);
        G10_IconApplyDefaults(&caret_spr);
        caret_spr.x = (OV_U32(caret_idx) * OV_U32(char_step) + 98u + OV_U32(CharCreate_KbGetTextXOffset(kb))) << 12;
        caret_spr.y = 0xce000u;
        caret_spr.glyph = is_wide_caret ? 18 : 11;
        SubHudSprite_Submit(&caret_spr, OV_U32(kb->sprite_handles[0]));
        if (kb->caret_blink > 20)
            kb->caret_blink = 0;
    }

    vec16_zero(&page_sel_spr);
    G10_IconApplyDefaults(&page_sel_spr);
    page_sel_spr.x = (OV_U32(kb->active_page) * 58u + 71u) << 12;
    page_sel_spr.y = 0xe6000u;
    page_sel_spr.glyph = 6;
    SubHudSprite_Submit(&page_sel_spr, OV_U32(kb->sprite_handles[0]));

    if (kb->input_mode != 3u) {
        vec16_zero(&arrow_spr);
        G10_IconApplyDefaults(&arrow_spr);
        if (kb->page_arrow_anim > 0) {
            arrow_spr.x = 0xd1000u;
            kb->page_arrow_anim = OV_S16(kb->page_arrow_anim - 1);
        } else
            arrow_spr.x = 0xcd000u;
        arrow_spr.y = 0xe7000u;
        arrow_spr.glyph = 13;
        SubHudSprite_Submit(&arrow_spr, OV_U32(kb->sprite_handles[0]));

        G10_IconApplyDefaults(&arrow_spr);
        if (kb->page_arrow_anim < 0) {
            arrow_spr.x = 0x25000u;
            kb->page_arrow_anim = OV_S16(kb->page_arrow_anim + 1);
        } else
            arrow_spr.x = 0x29000u;
        arrow_spr.y = 0xe7000u;
        arrow_spr.glyph = 14;
        SubHudSprite_Submit(&arrow_spr, OV_U32(kb->sprite_handles[0]));
    }

    vec16_zero(&cursor_spr);
    G10_IconApplyDefaults(&cursor_spr);
    col = OV_U32(CharCreate_KbGetActiveCursor(kb)->col);
    row = OV_U32(CharCreate_KbGetActiveCursor(kb)->row);
    key_code = CharCreate_KbGetSelectedKeyCode(kb);
    if (OV_U16(key_code + CHARCREATE_KB_ACTION_WRAP) <= 1u) {
        cursor_spr.glyph = 4;
        cursor_spr.x = (80u * col + 28u) << 12;
        cursor_spr.y = 0x14c000u;
    } else if (key_code == CHARCREATE_KB_KEY_SPACE || key_code == CHARCREATE_KB_KEY_SHIFT) {
        cursor_spr.glyph = 7;
        cursor_spr.x = (16u * col + 28u) << 12;
        cursor_spr.y = (16u * row + 251u) << 12;
    } else {
        cursor_spr.glyph = 10;
        cursor_spr.x = (16u * col + 28u) << 12;
        cursor_spr.y = (16u * row + 251u) << 12;
    }
    SubHudSprite_Submit(&cursor_spr, OV_U32(kb->sprite_handles[0]));

    if (kb->input_mode == 3u) {
        vec16_zero(&special_spr);
        G10_IconApplyDefaults(&special_spr);
        special_spr.x = 0x13000u;
        special_spr.y = 0x172000u;
        special_spr.glyph = 15;
        SubHudSprite_Submit(&special_spr, OV_U32(kb->sprite_handles[0]));
    }
    if (kb->input_mode != 3u) {
        vec16_zero(&cover_spr);
        G10_IconApplyDefaults(&cover_spr);
        cover_spr.x = 0x47000u;
        cover_spr.y = 0xe6000u;
        cover_spr.glyph = 17;
        SubHudSprite_Submit(&cover_spr, OV_U32(kb->sprite_handles[0]));
    }
    NNS_G2dPopMtx();

    if (kb->input_mode == 3u && kb->prompt_sprite) {
        if (GameConfig_GetMode(g_CharCreate_GameConfig) == 2u)
            UiV6_PromptSpriteSetVisible(kb->prompt_sprite, 0);
        else if (GameConfig_GetMode(g_CharCreate_GameConfig) == 1u)
            UiV6_PromptSpriteSetVisible(kb->prompt_sprite, 0);
    }
}
