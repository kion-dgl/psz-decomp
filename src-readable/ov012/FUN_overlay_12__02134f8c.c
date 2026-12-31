// FUN_overlay_12__02134f8c - readable. matched: src/ov012/FUN_overlay_12__02134f8c.c
/* Execute the confirmed purchase, close the dialog, and refresh the shop list stock. */
#define OV_SELF_02134F8C
#include "psz_ov012_c.h"

void CityFacC_ShopBuy_ConfirmPurchase(void)
{
    int *cur_self=CityFacC_ShopBuy_GetGlobal();
    if(cur_self&&CityFacC_ShopBuy_ExecutePurchase(cur_self)){
        CityFacC_FacDialog_DestroyById(cur_self[4],g_CityFacC_ShopListInst);cur_self[4]=-1;
        CityFacC_ShopList_ClearAllTabs();CityFacC_ShopBuy_PopulateList(cur_self);
    }
}
