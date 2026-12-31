// FUN_overlay_12__0212a458 - readable. matched: src/ov012/FUN_overlay_12__0212a458.c
/* Free and clear the global trade overlay active marker. */
#define OV_SELF_0212A458
#include "psz_ov012_b.h"

void CityFacB_TradeOverlayFlag_Free(void) {
    void *object=g_Arm9_TradeActiveFlag;
    if(object) {
        psz_delete(object);
        g_Arm9_TradeActiveFlag=0;
    }
}
