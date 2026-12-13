// FUN_overlay_15__0213280c - readable. matched: src/ov015/FUN_overlay_15__0213280c.c
/* Slide all 5 banner sprites off-screen left, then free sprites and state. */
#define OV_SELF_0213280C
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideOutFinish(void *task) {
    int x, y;
    int i;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_BannerCtx.arr[0], 0, &x, &y);
    x -= 8;
    for (i = 0; i < 5; i++)
        WifiPlayB_SetSpritePos(g_WifiPlayB_BannerCtx.arr[i], -1, x, g_WifiPlayB_BannerSpritePos[i].b);
    if (x <= 470 && x >= 256) {
        WifiPlayB_QueueTaskRemoval(0, task);
        for (i = 0; i < 5; i++)
            WifiPlayB_FreeOamSprite(g_WifiPlayB_BannerCtx.arr[i]);
        WifiPlayB_HeapFreeSlot(&g_WifiPlayB_BannerCtx.arr);
    }
}
