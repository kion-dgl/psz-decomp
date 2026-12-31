// FUN_overlay_15__02132788 - readable. matched: src/ov015/FUN_overlay_15__02132788.c
/* Slide banner sprites 1..4 left until x=32 then advance slide-out stage. */
#define OV_SELF_02132788
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideOutStep3(void *task) {
    int x, y, i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.sprites[1], 0, &x, &y);
    x -= 8;
    if (x > 32) {
        for (i = 1; i < 5; i++)
            WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
        return;
    }
    x = 32;
    for (i = 1; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerSlideOutFinish);
}
