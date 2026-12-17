// FUN_overlay_12__0212af9c - readable. matched: src/ov012/FUN_overlay_12__0212af9c.c
/* Show the waiting-for-partner notice and send the final commit ack. */
#define OV_SELF_0212AF9C
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_ConfirmFinalTrade(void) {
    int *self=g_CityFacB_TradeMgrPtr;
    if(self && self[16]==3) {
        CityFacB_TradeMgr_ShowDialog(self,23,0,-1,0,0);
        CityFacB_TradeNet_SendCommitAck(self);
    }
}
