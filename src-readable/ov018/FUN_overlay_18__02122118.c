// FUN_overlay_18__02122118 - readable. matched: src/ov018/FUN_overlay_18__02122118.c
/* Redraw dirty keyboard text and submit all soft keyboard UI sprites, caret, and cursor. */
#define OV_SELF_02122118
#define OV018_ARM_G2D_MTX
#include "psz_ov018.h"

void WirelessMenu_KbRender(char *kb)
{
    WirelessMenuSpriteDraw title_spr, bg_spr, tab_spr, btn_spr, caret_spr;
    WirelessMenuSpriteDraw sel_spr, arrow_spr, cursor_spr, special_spr, cover_spr;
    int caret_idx, is_wide_caret, char_step;
    unsigned int col, row, key_code;
    if (OV_U32_AT(kb, 164)) {
        int is_wide;
        TextBoxCanvas_ClearSurface(kb + 176, 0);
        is_wide = 0;
        if (WIRELESSMENU_KB_IS_WIDE(OV_U32_AT(kb, 0)))
            is_wide = 1;
        if (is_wide == 0)
            TextLayer_DrawControlStr(kb + 176, OV_VPTR_AT(kb, 140), 8, 0, 2);
        else
            TextLayer_DrawWideStr(kb + 176, OV_VPTR_AT(kb, 136), 8, 0, 2);
    }
    NNS_G2dPushMtx();
    {
        int show_title;
        switch (OV_U32_AT(kb, 0)) {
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
            SubHudSprite_Submit(&title_spr, OV_U32_AT(kb, 236));
        }
    }
    vec16_zero(&bg_spr);
    G10_IconApplyDefaults(&bg_spr);
    bg_spr.x = 0x1c000;
    bg_spr.y = 0xfa000;
    bg_spr.glyph = 0;
    SubHudSprite_Submit(&bg_spr, WirelessMenu_KbGetActiveSprite(kb));
    vec16_zero(&tab_spr);
    G10_IconApplyDefaults(&tab_spr);
    tab_spr.x = 0x47000;
    tab_spr.y = 0xe6000;
    if (OV_U32_AT(kb, 0) != 3)
        tab_spr.glyph = 1;
    else
        tab_spr.glyph = 16;
    SubHudSprite_Submit(&tab_spr, OV_U32_AT(kb, 236));
    vec16_zero(&btn_spr);
    G10_IconApplyDefaults(&btn_spr);
    btn_spr.x = 0x22000;
    btn_spr.y = 0x14c000;
    btn_spr.glyph = 2;
    SubHudSprite_Submit(&btn_spr, OV_U32_AT(kb, 236));
    OV_S16_AT(kb, 254) = OV_S16_AT(kb, 254) + 1;
    if (OV_S16_AT(kb, 254) > 10) {
        caret_idx = OV_S16_AT(kb, 162);
        if (caret_idx >= OV_S32_AT(kb, 144))
            caret_idx = OV_S32_AT(kb, 144) - 1;
        is_wide_caret = OV_U32_AT(kb, 0) == 1 || OV_U32_AT(kb, 0) == 3;
        char_step = is_wide_caret ? 10 : 5;
        vec16_zero(&caret_spr);
        G10_IconApplyDefaults(&caret_spr);
        caret_spr.x = (OV_U32(caret_idx) * OV_U32(char_step) + 98 + OV_U32(WirelessMenu_KbGetTextXOffset(kb))) << 12;
        caret_spr.y = 0xce000;
        caret_spr.glyph = is_wide_caret ? 18 : 11;
        SubHudSprite_Submit(&caret_spr, OV_U32_AT(kb, 236));
        if (OV_S16_AT(kb, 254) > 20)
            OV_S16_AT(kb, 254) = 0;
    }
    vec16_zero(&sel_spr);
    G10_IconApplyDefaults(&sel_spr);
    sel_spr.x = (OV_U32_AT(kb, 152) * 58 + 71) << 12;
    sel_spr.y = 0xe6000;
    sel_spr.glyph = 6;
    SubHudSprite_Submit(&sel_spr, OV_U32_AT(kb, 236));
    if (OV_U32_AT(kb, 0) != 3) {
        vec16_zero(&arrow_spr);
        G10_IconApplyDefaults(&arrow_spr);
        if (OV_S16_AT(kb, 252) > 0) {
            arrow_spr.x = 0xd1000;
            OV_S16_AT(kb, 252) = OV_S16_AT(kb, 252) - 1;
        } else
            arrow_spr.x = 0xcd000;
        arrow_spr.y = 0xe7000;
        arrow_spr.glyph = 13;
        SubHudSprite_Submit(&arrow_spr, OV_U32_AT(kb, 236));
        G10_IconApplyDefaults(&arrow_spr);
        if (OV_S16_AT(kb, 252) < 0) {
            arrow_spr.x = 0x25000;
            OV_S16_AT(kb, 252) = OV_S16_AT(kb, 252) + 1;
        } else
            arrow_spr.x = 0x29000;
        arrow_spr.y = 0xe7000;
        arrow_spr.glyph = 14;
        SubHudSprite_Submit(&arrow_spr, OV_U32_AT(kb, 236));
    }
    vec16_zero(&cursor_spr);
    G10_IconApplyDefaults(&cursor_spr);
    col = WirelessMenu_KbGetActiveCursor(kb)->col;
    row = WirelessMenu_KbGetActiveCursor(kb)->row;
    key_code = WirelessMenu_KbGetSelectedKeyCode(kb);
    if (OV_U16(key_code + WIRELESSMENU_KB_ACTION_WRAP) <= 1) {
        cursor_spr.glyph = 4;
        cursor_spr.x = (80 * col + 28) << 12;
        cursor_spr.y = 0x14c000;
    } else if (key_code == WIRELESSMENU_KB_KEY_SPACE || key_code == WIRELESSMENU_KB_KEY_SHIFT) {
        cursor_spr.glyph = 7;
        cursor_spr.x = (16 * col + 28) << 12;
        cursor_spr.y = (16 * row + 251) << 12;
    } else {
        cursor_spr.glyph = 10;
        cursor_spr.x = (16 * col + 28) << 12;
        cursor_spr.y = (16 * row + 251) << 12;
    }
    SubHudSprite_Submit(&cursor_spr, OV_U32_AT(kb, 236));
    if (OV_U32_AT(kb, 0) == 3) {
        vec16_zero(&special_spr);
        G10_IconApplyDefaults(&special_spr);
        special_spr.x = 0x13000;
        special_spr.y = 0x172000;
        special_spr.glyph = 15;
        SubHudSprite_Submit(&special_spr, OV_U32_AT(kb, 236));
    }
    if (OV_U32_AT(kb, 0) != 3) {
        vec16_zero(&cover_spr);
        G10_IconApplyDefaults(&cover_spr);
        cover_spr.x = 0x47000;
        cover_spr.y = 0xe6000;
        cover_spr.glyph = 17;
        SubHudSprite_Submit(&cover_spr, OV_U32_AT(kb, 236));
    }
    NNS_G2dPopMtx();
    if (OV_U32_AT(kb, 0) == 3 && OV_VPTR_AT(kb, 256)) {
        if (GameConfig_GetMode(g_WirelessMenu_GameConfig) == 2)
            UiV6_PromptSpriteSetVisible(OV_VPTR_AT(kb, 256), 0);
        else if (GameConfig_GetMode(g_WirelessMenu_GameConfig) == 1)
            UiV6_PromptSpriteSetVisible(OV_VPTR_AT(kb, 256), 0);
    }
}
