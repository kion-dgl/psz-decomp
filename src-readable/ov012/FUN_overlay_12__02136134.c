// FUN_overlay_12__02136134 - readable. matched: src/ov012/FUN_overlay_12__02136134.c
/* Close the Photon Collector dialog, clear the pending reward buffer, and rebuild the list. */
#define OV_SELF_02136134
#include "psz_ov012_c.h"

void CityFacC_PhotonColl_FinishExchange(void)
{
    char *cur_self=g_CityFacC_PhotonCollInst;
    if(cur_self) {
        CityFacC_ShopUi_CloseDialog(OV012C_S32PTR((cur_self+12)));
        BattleItemEntry_Clear(cur_self+28);
        CityFacC_ShopList_ClearAllTabs();
        CityFacC_PhotonColl_PopulateList(cur_self);
    }
}
