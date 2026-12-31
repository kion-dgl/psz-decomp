// FUN_overlay_15__02132334 - readable. matched: src/ov015/FUN_overlay_15__02132334.c
/* Slide banner sprites 1..4 right until sprite 1 reaches x=80. */
#define OV_SELF_02132334
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideInStep1(void *task) {
    int x, y, i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.sprites[1], 0, &x, &y);
    x += 8;
    if (x < 80 || x > 256) {
        for (i = 1; i < 5; i++)
            WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
        return;
    }
    x = 80;
    for (i = 1; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerSlideInStep2);
}
