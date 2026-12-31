// FUN_overlay_12__021323d0 - readable. matched: src/ov012/FUN_overlay_12__021323d0.c
/* Insert an item into the appropriate category tab of the shop list panel and mark it dirty. */
#define OV_SELF_021323D0
#include "psz_ov012_c.h"

int CityFacC_ShopList_AddEntry(int *obj, void *item, void *data)
{
    int cur_index;
    if(obj[20])cur_index=CityFacC_ShopInfoWin_GetEquipGroup(item);
    else cur_index=0;
    if(cur_index>=0&&cur_index<4) {
        CityFacC_ShopList_InsertSorted(OV_CPTR(obj)+196+cur_index*4012,item,data);
        obj[30]=1;
        return 1;
    }
    return 0;
}
