// FUN_overlay_12__0212a7a4 - readable. matched: src/ov012/FUN_overlay_12__0212a7a4.c
/* Leave the trade lobby, broadcast exit, and begin closing the trade session. */
#define OV_SELF_0212A7A4
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_ExitLobby(void) {
    int *self=g_CityFacB_TradeMgrPtr;
    if(self && self[16]==1) {
        CityFacB_TradeMgr_ClearHandlers(self);
        self[16]=4;
        CityFac_Task_RequestClose(self,1);
        CityFacB_TradeMgr_ClearHandlers(self);
        CityFacB_TradeNet_SendLobbyLeave();
    }
}
