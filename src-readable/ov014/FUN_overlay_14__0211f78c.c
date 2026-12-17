// FUN_overlay_14__0211f78c - readable. matched: src/ov014/FUN_overlay_14__0211f78c.c
/* Redraw text canvas when edited and submit all soft keyboard UI sprites for the frame. */
#define OV_SELF_0211F78C
#define OV014_ARM_G2D_MTX
#include "psz_ov014.h"

void MainMenu_KbRender(MainMenuKb *kb)
{
    MainMenuSpriteDraw title_spr, bg_spr, tab_spr, bar_spr, caret_spr;
    MainMenuSpriteDraw sel_spr, arrow_spr, cursor_spr, extra_spr, cover_spr;
    unsigned int col, row, key_code;

    if (kb->pending_action) {
        int wide_mode;
        TextBoxCanvas_ClearSurface(kb->text_canvas, 0);
        wide_mode = 0;
        if (kb->input_mode <= 3u && ((1u << kb->input_mode) & MAINMENU_KB_WIDE_MODE_MASK))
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
            title_spr.x = 0x5a000;
            title_spr.y = 0xd8000;
            title_spr.glyph = 12;
            SubHudSprite_Submit(&title_spr, OV_U32(kb->sprite_handles[0]));
        }
    }

    vec16_zero(&bg_spr);
    G10_IconApplyDefaults(&bg_spr);
    bg_spr.x = 0x1c000;
    bg_spr.y = 0xfa000;
    bg_spr.glyph = 0;
    SubHudSprite_Submit(&bg_spr, MainMenu_KbGetActiveSprite(kb));

    vec16_zero(&tab_spr);
    G10_IconApplyDefaults(&tab_spr);
    tab_spr.x = 0x47000;
    tab_spr.y = 0xe6000;
    if (kb->input_mode != 3u)
        tab_spr.glyph = 1;
    else
        tab_spr.glyph = 16;
    SubHudSprite_Submit(&tab_spr, OV_U32(kb->sprite_handles[0]));

    vec16_zero(&bar_spr);
    G10_IconApplyDefaults(&bar_spr);
    bar_spr.x = 0x22000;
    bar_spr.y = 0x14c000;
    bar_spr.glyph = 2;
    SubHudSprite_Submit(&bar_spr, OV_U32(kb->sprite_handles[0]));

    kb->caret_blink++;
    if (kb->caret_blink > 10) {
        int caret_idx = kb->cursor_pos;
        int is_wide_caret;
        int char_step;
        if (caret_idx >= kb->max_len)
            caret_idx = kb->max_len - 1;
        is_wide_caret = kb->input_mode == 1u || kb->input_mode == 3u;
        char_step = is_wide_caret ? 10 : 5;
        vec16_zero(&caret_spr);
        G10_IconApplyDefaults(&caret_spr);
        caret_spr.x = (OV_U32(caret_idx) * OV_U32(char_step) + 98u + OV_U32(MainMenu_KbGetTextXOffset(kb))) << 12;
        caret_spr.y = 0xce000;
        caret_spr.glyph = is_wide_caret ? 18 : 11;
        SubHudSprite_Submit(&caret_spr, OV_U32(kb->sprite_handles[0]));
        if (kb->caret_blink > 20)
            kb->caret_blink = 0;
    }

    vec16_zero(&sel_spr);
    G10_IconApplyDefaults(&sel_spr);
    sel_spr.x = (OV_U32(kb->active_page) * 58u + 71u) << 12;
    sel_spr.y = 0xe6000;
    sel_spr.glyph = 6;
    SubHudSprite_Submit(&sel_spr, OV_U32(kb->sprite_handles[0]));

    if (kb->input_mode != 3u) {
        vec16_zero(&arrow_spr);
        G10_IconApplyDefaults(&arrow_spr);
        if (kb->page_arrow_anim > 0) {
            arrow_spr.x = 0xd1000;
            kb->page_arrow_anim--;
        } else
            arrow_spr.x = 0xcd000;
        arrow_spr.y = 0xe7000;
        arrow_spr.glyph = 13;
        SubHudSprite_Submit(&arrow_spr, OV_U32(kb->sprite_handles[0]));

        G10_IconApplyDefaults(&arrow_spr);
        if (kb->page_arrow_anim < 0) {
            arrow_spr.x = 0x25000;
            kb->page_arrow_anim++;
        } else
            arrow_spr.x = 0x29000;
        arrow_spr.y = 0xe7000;
        arrow_spr.glyph = 14;
        SubHudSprite_Submit(&arrow_spr, OV_U32(kb->sprite_handles[0]));
    }

    vec16_zero(&cursor_spr);
    G10_IconApplyDefaults(&cursor_spr);
    col = OV_U32(MainMenu_KbGetActiveCursor(kb)->col);
    row = OV_U32(MainMenu_KbGetActiveCursor(kb)->row);
    key_code = MainMenu_KbGetSelectedKeyCode(kb);
    if (OV_U16(key_code + MAINMENU_KB_ACTION_WRAP) <= 1u) {
        cursor_spr.glyph = 4;
        cursor_spr.x = (80u * col + 28u) << 12;
        cursor_spr.y = 0x14c000;
    } else if (key_code == MAINMENU_KB_KEY_SPACE || key_code == MAINMENU_KB_KEY_SHIFT) {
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
        vec16_zero(&extra_spr);
        G10_IconApplyDefaults(&extra_spr);
        extra_spr.x = 0x13000;
        extra_spr.y = 0x172000;
        extra_spr.glyph = 15;
        SubHudSprite_Submit(&extra_spr, OV_U32(kb->sprite_handles[0]));
    }
    if (kb->input_mode != 3u) {
        vec16_zero(&cover_spr);
        G10_IconApplyDefaults(&cover_spr);
        cover_spr.x = 0x47000;
        cover_spr.y = 0xe6000;
        cover_spr.glyph = 17;
        SubHudSprite_Submit(&cover_spr, OV_U32(kb->sprite_handles[0]));
    }
    NNS_G2dPopMtx();

    if (kb->input_mode == 3u && kb->prompt_sprite) {
        if (GameConfig_GetMode(g_MainMenu_GameConfig) == 2u)
            UiV6_PromptSpriteSetVisible(kb->prompt_sprite, 0);
        else if (GameConfig_GetMode(g_MainMenu_GameConfig) == 1u)
            UiV6_PromptSpriteSetVisible(kb->prompt_sprite, 0);
    }
}
