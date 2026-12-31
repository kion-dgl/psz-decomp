// FUN_overlay_15__02133344 - readable. matched: src/ov015/FUN_overlay_15__02133344.c
/* Hide individual popup OAM entries outside the visible vertical window. */
#define OV_SELF_02133344
#include "psz_ov015_b.h"

void WifiPlayB_ClipPopupSpriteY(void *sprite, int lower) {
    int n = WifiPlayB_GetSpriteOamCount(sprite);
    int i;
    for (i = 0; i < n; i++) {
        int x, y, flag;
        WifiPlayB_GetSpriteOamPos(sprite, i, &x, &y);
        if (y >= lower && y < 192) flag = 0;
        else flag = 512;
        WifiPlayB_SetSpriteObjMode(sprite, i, flag, 0);
    }
}
