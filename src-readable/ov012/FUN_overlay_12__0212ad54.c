// FUN_overlay_12__0212ad54 - readable. matched: src/ov012/FUN_overlay_12__0212ad54.c
/* Show the trade-aborted notice and bind the session-close callback. */
#define OV_SELF_0212AD54
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_OnPartnerLeftNotice(void *ctx) {
    CityFacB_TradeMgr_ShowDialog(ctx,1,1,-1,OV012B_SYM_U32(CityFacB_TradeMgr_CloseSession),0);
    CityFacB_TradeMgr_ClearHandlers(ctx);
}
