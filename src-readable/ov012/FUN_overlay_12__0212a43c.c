// FUN_overlay_12__0212a43c - readable. matched: src/ov012/FUN_overlay_12__0212a43c.c
/* Lazily allocate the 1-byte global trade overlay active marker. */
#define OV_SELF_0212A43C
#include "psz_ov012_b.h"

void *CityFacB_TradeOverlayFlag_Ensure(void) {
    void *object=g_Arm9_TradeActiveFlag;
    if(!object) {
        object=psz_new(1);
        g_Arm9_TradeActiveFlag=object;
    }
    return object;
}
