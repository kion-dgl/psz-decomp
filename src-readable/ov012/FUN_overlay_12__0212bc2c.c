// FUN_overlay_12__0212bc2c - readable. matched: src/ov012/FUN_overlay_12__0212bc2c.c
/* Map the trade cursor coordinates to local offer slot index 0..7, or -1. */
#define OV_SELF_0212BC2C
#include "psz_ov012_b.h"

void *CityFacB_TradeMgr_GetLocalOfferSlot(unsigned int *ctx) {
    int index=OV_S32(ctx[109]);
    if(index>=0 && index<=1)return OV_U32PTR(ctx[108])+index;
    return OV_VPTR(~0U);
}
