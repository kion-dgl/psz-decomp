// FUN_overlay_15__0213244c - readable. matched: src/ov015/FUN_overlay_15__0213244c.c
/* Slide banner sprites 3..4 right until sprite 3 reaches x=152. */
#define OV_SELF_0213244C
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideInStep3(void *task) {
    int x, y, i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.sprites[3], 0, &x, &y);
    x += 8;
    if (x < 152 || x > 256) {
        for (i = 3; i < 5; i++)
            WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
        return;
    }
    x = 152;
    for (i = 3; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.sprites[i], -1, x, g_WifiPlayB_BannerSpritePos[i].y);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerSlideInStep4);
}
