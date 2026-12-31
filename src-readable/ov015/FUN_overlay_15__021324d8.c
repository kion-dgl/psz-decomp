// FUN_overlay_15__021324d8 - readable. matched: src/ov015/FUN_overlay_15__021324d8.c
/* Slide banner sprite 4 right to x=176 then switch to banner hold task. */
#define OV_SELF_021324D8
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideInStep4(void *task) {
    int x, y;
    WifiPlayB_GetSpriteOamPos((*OV015B_VPPPTR((g_WifiPlayB_BannerCtx + 4)))[4], 0, &x, &y);
    x += 8;
    if (x < 176 || x > 256) {
        WifiPlayB_SetSpritePos((*OV015B_VPPPTR((g_WifiPlayB_BannerCtx + 4)))[4], -1, x, 33);
        return;
    }
    x = 176;
    WifiPlayB_SetSpritePos((*OV015B_VPPPTR((g_WifiPlayB_BannerCtx + 4)))[4], -1, x, 33);
    WifiPlayB_SetTaskCallback(task, WifiPlayB_BannerHoldTask);
}
