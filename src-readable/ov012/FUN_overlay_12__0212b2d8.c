// FUN_overlay_12__0212b2d8 - readable. matched: src/ov012/FUN_overlay_12__0212b2d8.c
/* Handle an incoming trade rejection packet for the active partner. */
#define OV_SELF_0212B2D8
#include "psz_ov012_b.h"

void CityFacB_TradeNet_OnRejectPacket(const short *record) {
    int *ptr=g_CityFacB_TradeMgrPtr;
    if(ptr&&CityFacB_TradeMgr_MatchesPartner(ptr,record[3],record[2]))ptr[113]=1;
}
