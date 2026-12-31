// FUN_overlay_12__0212a884 - readable. matched: src/ov012/FUN_overlay_12__0212a884.c
/* Broadcast lobby entry once and transition when a partner accepts. */
#define OV_SELF_0212A884
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_StateLobbyWait(int *self) {
    if(!self[17]) {
        self[17]=1;
        CityFacB_TradeNet_SendLobbyEnter();
    } else if(self[112]) {
        CityFacB_TradeLobby_RequestClose();
        CityFacB_TradeMgr_EnterNegotiate(self);
        self[27]=1;
        CityFacB_TradeMgr_ShowPartnerDialog(self,self[111],13,1,-1,0,0);
    }
}
