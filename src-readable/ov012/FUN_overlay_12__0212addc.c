// FUN_overlay_12__0212addc - readable. matched: src/ov012/FUN_overlay_12__0212addc.c
/* Show confirmation notice and send accept packet for remote ready state. */
#define OV_SELF_0212ADDC
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_OnRemoteReadyPrompt(void *self) {
    CityFacB_TradeMgr_ShowDialog(self,1,1,-1,CityFacB_TradeMgr_ShowRollbackNotice,0);
    CityFacB_TradeMgr_ClearHandlers(self);
    CityFacB_TradeNet_SendAccept(self);
}
