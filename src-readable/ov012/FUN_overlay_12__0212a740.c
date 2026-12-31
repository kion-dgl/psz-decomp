// FUN_overlay_12__0212a740 - readable. matched: src/ov012/FUN_overlay_12__0212a740.c
/* Invite the selected partner and enter the waiting-for-response dialog. */
#define OV_SELF_0212A740
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_StartInvite(int subject) {
    int *self=g_CityFacB_TradeMgrPtr;
    if(self && self[16]==1) {
        self[111]=subject;
        CityFacB_TradeNet_SendInvite(subject);
        self[27]=1;
        CityFacB_TradeMgr_EnterNegotiate(self);
        CityFacB_TradeMgr_ShowPartnerDialog(self,subject,13,1,-1,0,0);
    }
}
