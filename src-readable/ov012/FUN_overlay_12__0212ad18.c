// FUN_overlay_12__0212ad18 - readable. matched: src/ov012/FUN_overlay_12__0212ad18.c
/* Reset negotiation flags and switch the manager into negotiation state. */
#define OV_SELF_0212AD18
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_EnterNegotiate(unsigned char *ctx) {
    *OV_S32PTR((ctx + 460)) = 0;
    *OV_S32PTR((ctx + 484)) = 0;
    *OV_S32PTR((ctx + 496)) = 0;
    CityFacB_TradeMgr_ClearHandlers(ctx);
    *OV_S32PTR((ctx + 64)) = 2;
    *OV_PTR(Pair *, (ctx + 72)) = *OV_PTR(Pair *, (g_CityFacB_TradeStateHandlers + 88));
    *OV_PTR(Pair *, (ctx + 80)) = g_Arm9_NullMemberPtr;
}
