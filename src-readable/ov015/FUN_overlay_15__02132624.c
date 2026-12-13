// FUN_overlay_15__02132624 - readable. matched: src/ov015/FUN_overlay_15__02132624.c
/* Slide banner sprite 4 left until x=152 then advance slide-out stage. */
#define OV_SELF_02132624
#include "psz_ov015_b.h"

void WifiPlayB_BannerSlideOutStep0(void *s) {
    int x, y;
    WifiPlayB_GetSpriteOamPos((*OV015B_VPPTR((*OV015B_CPPPTR((g_WifiPlayB_BannerCtx + 4)) + 16))), 0, &x, &y);
    x -= 8;
    if (x > 152) WifiPlayB_SetSpritePos((*OV015B_VPPTR((*OV015B_CPPPTR((g_WifiPlayB_BannerCtx + 4)) + 16))), -1, x, 33);
    else {
        x = 152;
        WifiPlayB_SetSpritePos((*OV015B_VPPTR((*OV015B_CPPPTR((g_WifiPlayB_BannerCtx + 4)) + 16))), -1, x, 33);
        WifiPlayB_SetTaskCallback(s, WifiPlayB_BannerSlideOutStep1);
    }
}
