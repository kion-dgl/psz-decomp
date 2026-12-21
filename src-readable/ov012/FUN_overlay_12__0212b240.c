// FUN_overlay_12__0212b240 - readable. matched: src/ov012/FUN_overlay_12__0212b240.c
/* Handle a partner-left packet by clearing lobby status and flagging drop. */
#define OV_SELF_0212B240
#include "psz_ov012_b.h"

void CityFacB_TradeNet_OnPartnerLeave(const short *record) {
    int *ptr;
    CityFacB_TradeLobby_MarkPartnerGone(record[2]);
    ptr=g_CityFacB_TradeMgrPtr;
    if(ptr&&ptr[111]==record[2])ptr[117]=1;
}
