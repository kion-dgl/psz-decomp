// FUN_overlay_15__02132704 - readable. matched: src/ov015/FUN_overlay_15__02132704.c
/* Slide banner sprites 2..4 left until x=80 then advance slide-out stage. */
#define OV_SELF_02132704
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideOutStep2(void *task) {
    int x, y, i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.sprites[2], 0, &x, &y);
    x -= 8;
    if (x > 80) {
        for (i = 2; i < 5; i++)
            WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
        return;
    }
    x = 80;
    for (i = 2; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerSlideOutStep3);
}
