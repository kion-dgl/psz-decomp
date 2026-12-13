// FUN_overlay_15__021257a8 - readable. matched: src/ov015/FUN_overlay_15__021257a8.c
/* Allocate and initialize the alphanumeric soft keyboard sprites and tasks. */
#define OV_SELF_021257A8
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_3
#define OV015A_V_WIFIPLAYA_ALPHAKBDPOSITIONGROUP_1
#define OV015A_V_WIFIPLAYB_TASKCREATE_1
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdCreate(void) {
    unsigned short rect[4] = {0};
    unsigned int size;
    unsigned short text[2];
    int i, j, l;
    unsigned char *sprite;

    rect[2] = 17;
    rect[3] = 18;
    g_WifiPlayA_AlphaKbdState = (WifiPlayA_State_021257A8 *)WifiPlayB_HeapAlloc(sizeof(WifiPlayA_State_021257A8), 4);
    g_WifiPlayA_AlphaKbdState->f11c = 255;
    g_WifiPlayA_AlphaKbdState->fld_121 = 0;
    g_WifiPlayA_AlphaKbdState->fld_123 = 1;
    g_WifiPlayA_AlphaKbdState->fld_124 = 1;

    for (i = 0; i < 47; i++) {
        g_WifiPlayA_AlphaKbdState->sprites1[i] = WifiPlayB_SpriteGetCellBase(0, 52);
        sprite = OV_PTR(unsigned char *, g_WifiPlayA_AlphaKbdState->sprites1[i]);
        *OV_PTR(unsigned int *, sprite) = (*OV_PTR(unsigned int *, sprite) & 0xc1fffcff) | 0x200;
        sprite = OV_PTR(unsigned char *, g_WifiPlayA_AlphaKbdState->sprites1[i]);
        OV_U16_AT(sprite, 4) = (OV_U16_AT(sprite, 4) & 0xfffff3ff) | 0xc00;
    }
    for (i = 0; i < 4; i++) {
        g_WifiPlayA_AlphaKbdState->sprites2[i] = WifiPlayB_SpriteGetCellBase(0, g_WifiPlayA_AlphaKbdSpecialSize[i]);
        sprite = OV_PTR(unsigned char *, g_WifiPlayA_AlphaKbdState->sprites2[i]);
        *OV_PTR(unsigned int *, sprite) = (*OV_PTR(unsigned int *, sprite) & 0xc1fffcff) | 0x200;
        sprite = OV_PTR(unsigned char *, g_WifiPlayA_AlphaKbdState->sprites2[i]);
        OV_U16_AT(sprite, 4) = (OV_U16_AT(sprite, 4) & 0xfffff3ff) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        g_WifiPlayA_AlphaKbdState->sprites3[i] = WifiPlayB_SpriteCreate(0, g_WifiPlayA_AlphaKbdKeyRectSize[i], 1);
        WifiPlayB_SpriteSetAttrs(g_WifiPlayA_AlphaKbdState->sprites3[i], -1, 0x200, 0);
        WifiPlayB_SpriteSetPalette(g_WifiPlayA_AlphaKbdState->sprites3[i], -1, 3);
    }

    text[1] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            g_WifiPlayA_AlphaKbdState->canvas[i][j] = WifiPlayB_CanvasCreate(0, 28, 2, 0, &size, 0);
            { int k = j * 12; for (l = 0, rect[0] = 0; l < 12; l++, k++) {
                text[0] = g_WifiPlayA_AlphaKbdGlyphTable[i][k];
                WifiPlayB_CanvasDrawWrapped(g_WifiPlayA_AlphaKbdState->canvas[i][j], rect[0], rect[1], rect[2], rect[3], 2, 0x480, text);
                rect[0] += 18;
            }}
            if (i == 0)
                g_WifiPlayA_AlphaKbdState->sprites4[j] = WifiPlayB_OamPoolAlloc(0, size, 1);
        }
    }

    g_WifiPlayA_AlphaKbdState->sprite5 = WifiPlayB_SpriteCreate(0, 64, 1);
    WifiPlayB_SpriteSetAttrs(g_WifiPlayA_AlphaKbdState->sprite5, -1, 0x200, 0);
    WifiPlayB_SpriteSetPalette(g_WifiPlayA_AlphaKbdState->sprite5, -1, 2);
    g_WifiPlayA_AlphaKbdState->task = WifiPlayB_TaskCreate(0, WifiPlayA_AlphaKbdSlideInRow0, 0, 120);
    WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState->f11d, 0, 192);
}
