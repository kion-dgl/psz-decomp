// FUN_overlay_12__0212adbc - readable. matched: src/ov012/FUN_overlay_12__0212adbc.c
/* Show a brief status notice and return to active trade negotiation. */
#define OV_SELF_0212ADBC
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_OnResumeNegotiate(void *ctx) {
    CityFacB_TradeMgr_ShowDialog(ctx,1,1,-1,0,0);
    CityFacB_TradeMgr_EnterNegotiate(ctx);
}
