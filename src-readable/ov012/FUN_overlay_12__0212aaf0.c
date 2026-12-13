// FUN_overlay_12__0212aaf0 - readable. matched: src/ov012/FUN_overlay_12__0212aaf0.c
/* Monitor partner connection and commit flags during final trade execution. */
#define OV_SELF_0212AAF0
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_StateFinalizing(void *obj) {
    if(!CityFacB_TradeMgr_CheckFinalizeFlags(obj)) {
        if(CityFac_UiInput_IsBlocked()) {
            CityFacB_TradeMgr_ClearHandlers(obj);
            CityFacB_TradeMgr_ShowDialog(obj,26,1,-1,CityFacB_TradeMgr_CloseSession,0);
        } else if(!CityFacB_TradeMgr_IsPartnerConnected(obj)) {
            CityFacB_TradeMgr_ClearHandlers(obj);
            CityFacB_TradeMgr_ShowDialog(obj,14,1,-1,CityFacB_TradeMgr_CloseSession,0);
        }
    }
}
