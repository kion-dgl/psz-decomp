// FUN_overlay_12__0212a8d0 - readable. matched: src/ov012/FUN_overlay_12__0212a8d0.c
/* Monitor partner connection and trade flags during item negotiation. */
#define OV_SELF_0212A8D0
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_StateNegotiate(void *obj) {
    if(!CityFacB_TradeMgr_CheckNegotiateFlags(obj)) {
        if(CityFac_UiInput_IsBlocked()) {
            CityFac_MesetaPrompt_Close();
            CityFacB_TradeMgr_ClearHandlers(obj);
            CityFacB_TradeMgr_ShowDialog(obj,26,1,-1,CityFacB_TradeMgr_CloseSession,0);
        } else if(!CityFacB_TradeMgr_IsPartnerConnected(obj)) {
            CityFacB_TradeMgr_ClearHandlers(obj);
            CityFacB_TradeMgr_ShowDialog(obj,14,1,-1,CityFacB_TradeMgr_CloseSession,0);
        }
    }
}
