// FUN_overlay_15__02126b38 - readable. matched: src/ov015/FUN_overlay_15__02126b38.c
/* Allocate and initialize the numeric soft keyboard sprites and tasks. */
#define OV_SELF_02126B38
#define OV015A_V_G_WIFIPLAYA_NUMKBDLAYOUTINFO_1
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_4
#define OV015A_V_WIFIPLAYB_HEAPALLOC_3
#define OV015A_V_WIFIPLAYB_SPRITEGETCELLBASE_3
#define OV015A_V_WIFIPLAYB_TASKCREATE_1
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdCreate(void) {
    WifiPlayA_Rect_02126B38 rect = g_WifiPlayA_NumKbdLayoutInfo.rect;
    unsigned int size;
    unsigned short text[2];
    int i, j;

    rect.w = 28;
    rect.h = 20;
    g_WifiPlayA_NumKbdState = WifiPlayB_HeapAlloc(108, 4);
    g_WifiPlayA_NumKbdState->fld_60 = 31;
    g_WifiPlayA_NumKbdState->fld_63 = 0;
    g_WifiPlayA_NumKbdState->fld_66 = 1;
    g_WifiPlayA_NumKbdState->fld_67 = 1;
    g_WifiPlayA_NumKbdState->fld_68 = 1;
    for (i = 0; i < 10; i++) {
        g_WifiPlayA_NumKbdState->fld_10[i] = WifiPlayB_SpriteGetCellBase(0, 54);
        *OV_PTR(unsigned int *, g_WifiPlayA_NumKbdState->fld_10[i]) = (*OV_PTR(unsigned int *, g_WifiPlayA_NumKbdState->fld_10[i]) & 0xc1fffcff) | 0x200;
        OV_U16_AT(g_WifiPlayA_NumKbdState->fld_10[i], 4) = (OV_U16_AT(g_WifiPlayA_NumKbdState->fld_10[i], 4) & 0xfffff3ff) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        g_WifiPlayA_NumKbdState->fld_38[i] = WifiPlayB_SpriteGetCellBase(0, g_WifiPlayA_NumKbdDigitLabels[i]);
        *OV_PTR(unsigned int *, g_WifiPlayA_NumKbdState->fld_38[i]) = (*OV_PTR(unsigned int *, g_WifiPlayA_NumKbdState->fld_38[i]) & 0xc1fffcff) | 0x200;
        OV_U16_AT(g_WifiPlayA_NumKbdState->fld_38[i], 4) = (OV_U16_AT(g_WifiPlayA_NumKbdState->fld_38[i], 4) & 0xfffff3ff) | 0xc00;
    }
    for (i = 0; i < 2; i++) {
        g_WifiPlayA_NumKbdState->fld_40[i] = WifiPlayB_SpriteCreate(0, g_WifiPlayA_NumKbdSpecialSize[i], 1);
        WifiPlayB_SpriteSetAttrs(g_WifiPlayA_NumKbdState->fld_40[i], -1, 0x200, 0);
        WifiPlayB_SpriteSetPalette(g_WifiPlayA_NumKbdState->fld_40[i], -1, 3);
    }
    text[1] = 0;
    for (i = 0; i < 4; i++) {
        g_WifiPlayA_NumKbdState->fld_00[i] = WifiPlayB_CanvasCreate(0, 12, 4, 0, &size, 0);
        for (j = 0, rect.x = 0; j < 3; j++, rect.x += 32) {
            text[0] = g_WifiPlayA_NumKbdKeySizes[i * 3 + j];
            WifiPlayB_CanvasDrawWrapped(g_WifiPlayA_NumKbdState->fld_00[i], rect.x, rect.y, rect.w, rect.h, 2, 0x480, text);
        }
        g_WifiPlayA_NumKbdState->fld_48[i] = WifiPlayB_OamPoolAlloc(0, size, 0);
    }
    g_WifiPlayA_NumKbdState->fld_58 = WifiPlayB_SpriteCreate(0, 68, 1);
    WifiPlayB_SpriteSetAttrs(g_WifiPlayA_NumKbdState->fld_58, -1, 0x200, 0);
    WifiPlayB_SpriteSetPalette(g_WifiPlayA_NumKbdState->fld_58, -1, 2);
    g_WifiPlayA_NumKbdState->f5c = WifiPlayB_TaskCreate(0, WifiPlayA_NumKbdSlideInRow0, 0, 120);
    WifiPlayA_NumKbdPositionGroup(0, 192);
}
