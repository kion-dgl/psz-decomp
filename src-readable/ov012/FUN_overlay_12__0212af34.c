// FUN_overlay_12__0212af34 - readable. matched: src/ov012/FUN_overlay_12__0212af34.c
/* Abort an active negotiation, notify the partner, and close the trade session. */
#define OV_SELF_0212AF34
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_CancelAndClose(void) {
    int *self=g_CityFacB_TradeMgrPtr;
    if(self && self[16]==2) {
        CityFacB_TradeMgr_ClearHandlers(self);
        self[16]=4;
        CityFac_Task_RequestClose(self,1);
        CityFacB_TradeMgr_ClearHandlers(self);
        CityFacB_TradeNet_SendCancel(self);
    }
}
