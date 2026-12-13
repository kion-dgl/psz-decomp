// FUN_overlay_12__021360f0 - readable. matched: src/ov012/FUN_overlay_12__021360f0.c
/* Execute the confirmed photon exchange and refresh the list on completion or failure. */
#define OV_SELF_021360F0
#include "psz_ov012_c.h"

void CityFacC_PhotonColl_ConfirmExchange(void)
{
    char *cur_self=g_CityFacC_PhotonCollInst;
    if(cur_self && !CityFacC_PhotonColl_ExecuteExchange(cur_self)) {
        CityFacC_ShopUi_CloseDialog(cur_self+12);
        CityFacC_ShopList_ClearAllTabs();
        CityFacC_PhotonColl_PopulateList(cur_self);
    }
}
