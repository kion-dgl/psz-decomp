// FUN_overlay_15__02132680 - readable. matched: src/ov015/FUN_overlay_15__02132680.c
/* Slide banner sprites 3..4 left until x=104 then advance slide-out stage. */
#define OV_SELF_02132680
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideOutStep1(void *task) {
    int x, y, i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.sprites[3], 0, &x, &y);
    x -= 8;
    if (x > 104) {
        for (i = 3; i < 5; i++)
            WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
        return;
    }
    x = 104;
    for (i = 3; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerSlideOutStep2);
}
