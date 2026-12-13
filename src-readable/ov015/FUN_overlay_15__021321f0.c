// FUN_overlay_15__021321f0 - readable. matched: src/ov015/FUN_overlay_15__021321f0.c
/* Allocate 5 subscreen banner sprites off-screen and launch slide-in task. */
#define OV_SELF_021321F0
#include "psz_ov015_b.h"

void WifiPlayB_StartBannerSlideIn(unsigned mode) {
    int i;
    g_WifiPlayB_BannerCtx.state = (WifiPlayB_021321F0_State *)WifiPlayB_HeapCalloc(28, 4);
    for (i = 0; i < 5; i++) {
        g_WifiPlayB_BannerCtx.state->sprite[i] = WifiPlayB_CreateCellSprite(1, g_WifiPlayB_BannerCellIds[mode][i], 1);
        WifiPlayB_SetSpritePriority(g_WifiPlayB_BannerCtx.state->sprite[i], -1, 0);
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.state->sprite[i], -1, -42, g_WifiPlayB_BannerSpritePos[i][1]);
        WifiPlayB_SetSpriteBlendAndPal(g_WifiPlayB_BannerCtx.state->sprite[i], -1, 0, g_WifiPlayB_BannerPalIds[mode][i]);
    }
    g_WifiPlayB_BannerCtx.state->task = WifiPlayB_SpawnTask(0, WifiPlayB_BannerSlideInStep0, 0, 120);
    WifiPlayB_LoadBannerBgScr(mode);
    WifiPlayB_PlaySfx(13);
}
