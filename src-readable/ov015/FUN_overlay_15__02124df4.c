// FUN_overlay_15__02124df4 - readable. matched: src/ov015/FUN_overlay_15__02124df4.c
/* Create the bottom button banner sprites and slide-in task. */
#define OV_SELF_02124DF4
#define OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_4
#include "psz_ov015_a.h"

void WifiPlayA_FooterBarCreate(int idx) {
    int count = g_WifiPlayA_FooterBarBtnCounts[idx];
    int i;

    g_WifiPlayA_FooterBarState = (struct WifiPlayA_S0213e788_02124DF4 *)WifiPlayB_HeapAlloc(0x1c, 4);
    g_WifiPlayA_FooterBarState->fld_16 = -2;
    g_WifiPlayA_FooterBarState->fld_17 = idx;
    for (i = 0; i < count; i++) {
        g_WifiPlayA_FooterBarState->arr[i] = WifiPlayB_SpriteCreate(0, g_WifiPlayA_FooterBarCellIds[idx * 2 + i], 1);
        WifiPlayB_SpriteSetPalette(g_WifiPlayA_FooterBarState->arr[i], -1, 1);
    }
    g_WifiPlayA_FooterBarState->sub = WifiPlayB_SpriteCreate(0, 1, 1);
    WifiPlayB_SpriteSetPalette(g_WifiPlayA_FooterBarState->sub, -1, 1);
    WifiPlayA_FooterBarSetY(0xc0);
    g_WifiPlayA_FooterBarState->task = WifiPlayB_TaskCreate(0, WifiPlayA_FooterBarSlideInTask, 0, 0x78);
}
