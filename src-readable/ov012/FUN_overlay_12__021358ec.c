// FUN_overlay_12__021358ec - readable. matched: src/ov012/FUN_overlay_12__021358ec.c
/* Construct the shop-sell controller with background layer, message bank, and slot state. */
#define OV_SELF_021358EC
#include "psz_ov012_c.h"

int *CityFacC_ShopSell_Ctor(int *obj)
{
    obj[0]=0;
    CityFacC_ShopBg_Ctor(obj+1);
    obj[2]=0;
    CityFacC_ShopMsg_LoadBank(obj+3);
    obj[4]=-1;
    BattleItemEntry_Clear(obj+5);
    obj[9]=-1;
    obj[10]=0;
    return obj;
}
