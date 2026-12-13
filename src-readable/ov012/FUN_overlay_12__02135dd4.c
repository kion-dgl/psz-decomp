// FUN_overlay_12__02135dd4 - readable. matched: src/ov012/FUN_overlay_12__02135dd4.c
/* Step the Photon Collector loop, drawing icons/currency and polling until the list closes. */
#define OV_SELF_02135DD4
#include "psz_ov012_c.h"

int CityFacC_PhotonColl_Update(unsigned *self)
{
    unsigned cur_sum, cur_flag;
    int idx;
    Id id;
    CityFacC_ShopUi_DrawFacilityIcon(6);
    StageObjTarget_Dispatch();
    CityFacC_ShopUi_DrawCurrencyAndBag();
    cur_flag = !g_CityFacC_ShopListInst;
    if (cur_flag)
        return 0;
    cur_sum = 0;
    for (idx = 0; idx < 3; idx++)
        cur_sum += self[8 + idx];
    id = *(Id *)(self + 7);
    cur_flag = (G8ItemKey_Hash(&id) == 0xffffffffu);
    cur_flag = (cur_flag != 0 && cur_sum == 0);
    if (cur_flag == 0) {
        CityFacC_PhotonColl_SetListFlag(0);
        CityFacC_ShopInfoWin_SetItem(self + 7);
    } else
        CityFacC_PhotonColl_SetListFlag(1);
    return 1;
}
