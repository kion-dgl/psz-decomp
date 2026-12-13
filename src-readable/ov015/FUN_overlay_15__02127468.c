// FUN_overlay_15__02127468 - readable. matched: src/ov015/FUN_overlay_15__02127468.c
/* Reposition all sprites belonging to a numeric keyboard row group. */
#define OV_SELF_02127468
#define OV015A_V_G_WIFIPLAYA_NUMKBDLAYOUTINFO_2
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_9
#define OV015A_V_WIFIPLAYB_SPRITESETPOS_1
#include "psz_ov015_a.h"

static inline void ClearBits(unsigned int *p) {
    *p &= 0xc1fffcffU;
}

static inline void SetXY(unsigned int *p, int x, int y) {
    *p = (*p & 0xfe00ff00U) | (y & 0xffU) | ((x & 0x1ffU) << 16);
}

void WifiPlayA_NumKbdPositionGroup(int group, int y) {
    WifiPlayA_Counts_02127468 first = g_WifiPlayA_NumKbdLayoutInfo.first;
    WifiPlayA_Counts_02127468 middle = g_WifiPlayA_NumKbdLayoutInfo.middle;
    WifiPlayA_Counts_02127468 last = g_WifiPlayA_NumKbdLayoutInfo.last;
    int start = group * 3;
    int i, j;

    for (i = 0, j = start; i < first.count[group]; i++, j++) {
        ClearBits(g_WifiPlayA_NumKbdState->fld_10[j]);
        SetXY(g_WifiPlayA_NumKbdState->fld_10[j], g_WifiPlayA_NumKbdKeyCoords[j][0], y);
    }
    if (group < 4) {
        WifiPlayB_CanvasBindSprite(g_WifiPlayA_NumKbdState->fld_00[group], g_WifiPlayA_NumKbdKeyCoords[start][0], y, g_WifiPlayA_NumKbdState->fld_48[group], 2);
    }
    for (i = 0; i < middle.count[group]; i++) {
        ClearBits(g_WifiPlayA_NumKbdState->fld_38[i]);
        SetXY(g_WifiPlayA_NumKbdState->fld_38[i], g_WifiPlayA_NumKbdMidCoords[i][0], y);
    }
    for (i = 0; i < last.count[group]; i++) {
        WifiPlayB_SpriteSetAttrs(g_WifiPlayA_NumKbdState->fld_40[i], -1, 0, 0);
        WifiPlayB_SpriteSetPos(g_WifiPlayA_NumKbdState->fld_40[i], -1, g_WifiPlayA_NumKbdExtraCoords[i][0], y);
    }
}
