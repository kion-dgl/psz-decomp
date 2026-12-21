// FUN_overlay_12__0212a788 - readable. matched: src/ov012/FUN_overlay_12__0212a788.c
/* Broadcast a trade-lobby presence ping when the manager is in lobby state. */
#define OV_SELF_0212A788
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_SendPresence(void) {
    unsigned int *object=g_CityFacB_TradeMgrPtr;
    if(object && object[16]==1) CityFacB_TradeNet_SendPresencePing();
}
