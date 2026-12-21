// FUN_overlay_15__02126314 - readable. matched: src/ov015/FUN_overlay_15__02126314.c
/* Reposition all sprites belonging to an alpha keyboard row group. */
#define OV_SELF_02126314
#define OV015A_V_FX_MODS32_1
#define OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_6
#define OV015A_V_WIFIPLAYB_SPRITESETPOS_1
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdPositionGroup(int layout, int group, int y) {
    WifiPlayA_Counts_02126314 first = g_WifiPlayA_AlphaKbdGroupCounts.first;
    WifiPlayA_Counts_02126314 middle = g_WifiPlayA_AlphaKbdGroupCounts.middle;
    WifiPlayA_Counts_02126314 last = g_WifiPlayA_AlphaKbdGroupCounts.last;
    int start = group * 12;
    int i, idx;
    unsigned int special;
    for (i = 0, idx = start; i < first.count[group]; i++, idx++) {
        unsigned int x;
        unsigned int *record;
        *OV_PTR(unsigned int *, g_WifiPlayA_AlphaKbdState->keys[idx]) &= 0xc1fffcffU;
        x = g_WifiPlayA_AlphaKbdKeyCoords[idx][0];
        record = OV_PTR(unsigned int *, g_WifiPlayA_AlphaKbdState->keys[idx]);
        *record = (*record & 0xfe00ff00U) | (y & 0xffU) | ((x & 0x1ffU) << 16);
    }
    if (group < 4) {
        WifiPlayB_CanvasBindSprite(g_WifiPlayA_AlphaKbdState->row[layout][group], g_WifiPlayA_AlphaKbdKeyCoords[start][0], y,
            g_WifiPlayA_AlphaKbdState->extra[group], 2);
    }
    special = FX_ModS32(group + 3, 4);
    for (i = 0; i < middle.count[group]; i++) {
        unsigned int x;
        unsigned int *record;
        *OV_PTR(unsigned int *, g_WifiPlayA_AlphaKbdState->mid[special]) &= 0xc1fffcffU;
        x = g_WifiPlayA_AlphaKbdActionCoords[special][0];
        record = OV_PTR(unsigned int *, g_WifiPlayA_AlphaKbdState->mid[special]);
        *record = (*record & 0xfe00ff00U) | (y & 0xffU) | ((x & 0x1ffU) << 16);
    }
    for (i = 0; i < last.count[group]; i++) {
        WifiPlayB_SpriteSetAttrs(g_WifiPlayA_AlphaKbdState->last[i], -1, 0, 0);
        WifiPlayB_SpriteSetPos(g_WifiPlayA_AlphaKbdState->last[i], -1, g_WifiPlayA_AlphaKbdMidCoords[i][0], y);
    }
}
