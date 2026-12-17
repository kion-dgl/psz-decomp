// FUN_overlay_15__02136410 - readable. matched: src/ov015/FUN_overlay_15__02136410.c
/* Clear layer mask bits in the main or sub GX visible-plane control register. */
#define OV_SELF_02136410
#include "psz_ov015_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void WifiPlayB_DisableVisiblePlanes(int screen, int mask) {
    if (screen == 1)
        WifiPlayB_02136410_GXS_SetVisiblePlane(WifiPlayB_02136410_GXS_GetVisiblePlane() & ~mask);
    else
        WifiPlayB_02136410_GX_SetVisiblePlane(WifiPlayB_02136410_GX_GetVisiblePlane() & ~mask);
}

#ifdef __cplusplus
}
#endif
