// FUN_overlay_12__0213312c - readable. matched: src/ov012/FUN_overlay_12__0213312c.c
/* Reset a shop list tab's item count to zero and clear the previously selected slot. */
#define OV_SELF_0213312C
#include "psz_ov012_c.h"

void CityFacC_ShopList_ClearTab(char *obj)
{
    int cur_index;
    *OV012C_S32PTR((obj+4000))=0;
    cur_index=*OV012C_S32PTR((obj+4008));
    if(cur_index>=0&&cur_index<100)BattleItemEntry_Clear(obj+cur_index*40);
}
