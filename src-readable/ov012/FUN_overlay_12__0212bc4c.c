// FUN_overlay_12__0212bc4c - readable. matched: src/ov012/FUN_overlay_12__0212bc4c.c
/* Stage a chosen inventory item into the active trade slot and notify partner. */
#define OV_SELF_0212BC4C
#include "psz_ov012_b.h"

int CityFacB_TradeMgr_OnPickOfferItem(void *item, int index, int mode) {
    char *state=g_CityFacB_TradeMgrPtr;
    int slot;
    if(state&&mode==0) {
        slot=CityFacB_TradeMgr_GetLocalOfferSlot(state);
        if(slot!=-1&&CityFacB_TradeOfferTable_SetLocalSlot(state+112,slot,index,item)) {
            CityFacB_TradeMgr_ResetReadyState(state);
            CityFacB_TradeNet_SendOfferSlot(state,slot);
            CityFac_ItemList_Destroy();
            return 1;
        }
    }
    return 0;
}
