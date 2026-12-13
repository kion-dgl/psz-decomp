// FUN_overlay_15__021323c0 - readable. matched: src/ov015/FUN_overlay_15__021323c0.c
/* Slide banner sprites 2..4 right until sprite 2 reaches x=104. */
#define OV_SELF_021323C0
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideInStep2(void *task) {
    int x, y, i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.sprites[2], 0, &x, &y);
    x += 8;
    if (x < 104 || x > 256) {
        for (i = 2; i < 5; i++)
            WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
        return;
    }
    x = 104;
    for (i = 2; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerSlideInStep3);
}
