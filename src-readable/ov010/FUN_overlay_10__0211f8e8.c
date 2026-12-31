// FUN_overlay_10__0211f8e8 - readable. matched: src/ov010/FUN_overlay_10__0211f8e8.c
/* Redraw the entered text when dirty and submit all software-keyboard UI sprites. */
#define OV_SELF_0211F8E8
#define OV10_ARM_CALLS
#include "psz_ov010.h"

void WifiMenu_Kb_Render(char *kb)
{
    WifiMenuSpriteDesc titleIcon, bgSprite, tabSprite, bottomBtn, caretSprite, pageHighlight, arrowSprite, cursorSprite, specialSprite, coverSprite;
    int caretCol, isWide, charStep;
    unsigned int cursorX, cursorY, keyCode;

    if (OV_U32_AT(kb, 164)) {
        int isWideText;
        TextBoxCanvas_ClearSurface(kb + 176, 0);
        isWideText = 0;
        if (OV_U32_AT(kb, 0) <= 3 && ((1U << OV_U32_AT(kb, 0)) & 11))
            isWideText = 1;
        if (isWideText == 0)
            TextLayer_DrawControlStr(kb + 176, OV_VPTR_AT(kb, 140), 8, 0, 2);
        else
            TextLayer_DrawWideStr(kb + 176, OV_VPTR_AT(kb, 136), 8, 0, 2);
    }
    NNS_G2dPushMtx();
    {
        int showHeader;
        switch (OV_U32_AT(kb, 0)) {
        case 1:
        case 3:
            showHeader = 1;
            break;
        default:
            showHeader = 0;
            break;
        }
        if (showHeader) {
            vec16_zero(&titleIcon);
            G10_IconApplyDefaults(&titleIcon);
            titleIcon.x = 0x5a000;
            titleIcon.y = 0xd8000;
            titleIcon.glyph = 12;
            SubHudSprite_Submit(&titleIcon, OV_U32_AT(kb, 236));
        }
    }
    vec16_zero(&bgSprite);
    G10_IconApplyDefaults(&bgSprite);
    bgSprite.x = 0x1c000;
    bgSprite.y = 0xfa000;
    bgSprite.glyph = 0;
    SubHudSprite_Submit(&bgSprite, WifiMenu_Kb_GetPageSpriteHandle(kb));

    vec16_zero(&tabSprite);
    G10_IconApplyDefaults(&tabSprite);
    tabSprite.x = 0x47000;
    tabSprite.y = 0xe6000;
    if (OV_U32_AT(kb, 0) != 3)
        tabSprite.glyph = 1;
    else
        tabSprite.glyph = 16;
    SubHudSprite_Submit(&tabSprite, OV_U32_AT(kb, 236));

    vec16_zero(&bottomBtn);
    G10_IconApplyDefaults(&bottomBtn);
    bottomBtn.x = 0x22000;
    bottomBtn.y = 0x14c000;
    bottomBtn.glyph = 2;
    SubHudSprite_Submit(&bottomBtn, OV_U32_AT(kb, 236));

    OV_S16_AT(kb, 254) = OV_S16_AT(kb, 254) + 1; /* note: short add matches twin scheduling */
    if (OV_S16_AT(kb, 254) > 10) {
        caretCol = OV_S16_AT(kb, 162);
        if (caretCol >= OV_S32_AT(kb, 144))
            caretCol = OV_S32_AT(kb, 144) - 1;
        isWide = OV_U32_AT(kb, 0) == 1 || OV_U32_AT(kb, 0) == 3;
        charStep = isWide ? 10 : 5;
        vec16_zero(&caretSprite);
        G10_IconApplyDefaults(&caretSprite);
        caretSprite.x = (OV_U32(caretCol) * OV_U32(charStep) + 98 + OV_U32(WifiMenu_Kb_GetTextOffsetX(kb))) << 12;
        caretSprite.y = 0xce000;
        caretSprite.glyph = isWide ? 18 : 11;
        SubHudSprite_Submit(&caretSprite, OV_U32_AT(kb, 236));
        if (OV_S16_AT(kb, 254) > 20)
            OV_S16_AT(kb, 254) = 0;
    }

    vec16_zero(&pageHighlight);
    G10_IconApplyDefaults(&pageHighlight);
    pageHighlight.x = (OV_U32_AT(kb, 152) * 58 + 71) << 12;
    pageHighlight.y = 0xe6000;
    pageHighlight.glyph = 6;
    SubHudSprite_Submit(&pageHighlight, OV_U32_AT(kb, 236));

    if (OV_U32_AT(kb, 0) != 3) {
        vec16_zero(&arrowSprite);
        G10_IconApplyDefaults(&arrowSprite);
        if (OV_S16_AT(kb, 252) > 0) {
            arrowSprite.x = 0xd1000;
            OV_S16_AT(kb, 252) = OV_S16_AT(kb, 252) - 1; /* note: short sub matches twin scheduling */
        } else
            arrowSprite.x = 0xcd000;
        arrowSprite.y = 0xe7000;
        arrowSprite.glyph = 13;
        SubHudSprite_Submit(&arrowSprite, OV_U32_AT(kb, 236));
        G10_IconApplyDefaults(&arrowSprite);
        if (OV_S16_AT(kb, 252) < 0) {
            arrowSprite.x = 0x25000;
            OV_S16_AT(kb, 252) = OV_S16_AT(kb, 252) + 1; /* note: short add matches twin scheduling */
        } else
            arrowSprite.x = 0x29000;
        arrowSprite.y = 0xe7000;
        arrowSprite.glyph = 14;
        SubHudSprite_Submit(&arrowSprite, OV_U32_AT(kb, 236));
    }

    vec16_zero(&cursorSprite);
    G10_IconApplyDefaults(&cursorSprite);
    cursorX = WifiMenu_Kb_GetActiveCursor(kb)->curX;
    cursorY = WifiMenu_Kb_GetActiveCursor(kb)->curY;
    keyCode = WifiMenu_Kb_GetSelectedKeyCode(kb);
    if (OV_U16(keyCode + WIFI_KB_BOTTOM_KEY_BIAS) <= 1) {
        cursorSprite.glyph = 4;
        cursorSprite.x = (80 * cursorX + 28) << 12;
        cursorSprite.y = 0x14c000;
    } else if (keyCode == 50 || keyCode == 54) {
        cursorSprite.glyph = 7;
        cursorSprite.x = (16 * cursorX + 28) << 12;
        cursorSprite.y = (16 * cursorY + 251) << 12;
    } else {
        cursorSprite.glyph = 10;
        cursorSprite.x = (16 * cursorX + 28) << 12;
        cursorSprite.y = (16 * cursorY + 251) << 12;
    }
    SubHudSprite_Submit(&cursorSprite, OV_U32_AT(kb, 236));

    if (OV_U32_AT(kb, 0) == 3) {
        vec16_zero(&specialSprite);
        G10_IconApplyDefaults(&specialSprite);
        specialSprite.x = 0x13000;
        specialSprite.y = 0x172000;
        specialSprite.glyph = 15;
        SubHudSprite_Submit(&specialSprite, OV_U32_AT(kb, 236));
    }
    if (OV_U32_AT(kb, 0) != 3) {
        vec16_zero(&coverSprite);
        G10_IconApplyDefaults(&coverSprite);
        coverSprite.x = 0x47000;
        coverSprite.y = 0xe6000;
        coverSprite.glyph = 17;
        SubHudSprite_Submit(&coverSprite, OV_U32_AT(kb, 236));
    }
    NNS_G2dPopMtx();
    if (OV_U32_AT(kb, 0) == 3 && OV_VPTR_AT(kb, 256)) {
        if (GameConfig_GetMode(g_GameConfig) == 2)
            UiV6_PromptSpriteSetVisible(OV_VPTR_AT(kb, 256), 0);
        else if (GameConfig_GetMode(g_GameConfig) == 1)
            UiV6_PromptSpriteSetVisible(OV_VPTR_AT(kb, 256), 0);
    }
}
