// FUN_overlay_15__021363c4 - readable. matched: src/ov015/FUN_overlay_15__021363c4.c
/* OR layer mask bits into the main or sub GX visible-plane control register. */
#define OV_SELF_021363C4
#include "psz_ov015_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void WifiPlayB_EnableVisiblePlanes(int screen, int mask) {
    if (screen == 1)
        WifiPlayB_021363C4_GXS_SetVisiblePlane(WifiPlayB_021363C4_GXS_GetVisiblePlane() | mask);
    else
        WifiPlayB_021363C4_GX_SetVisiblePlane(WifiPlayB_021363C4_GX_GetVisiblePlane() | mask);
}

#ifdef __cplusplus
}
#endif
