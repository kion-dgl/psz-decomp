// FUN_overlay_15__021322a8 - readable. matched: src/ov015/FUN_overlay_15__021322a8.c
/* Slide all 5 banner sprites right until sprite 0 reaches x=32. */
#define OV_SELF_021322A8
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideInStep0(void *task) {
    int x, y, i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.sprites[0], 0, &x, &y);
    x += 8;
    if (x < 32 || x > 256) {
        for (i = 0; i < 5; i++)
            WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
        return;
    }
    x = 32;
    for (i = 0; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerSlideInStep1);
}
