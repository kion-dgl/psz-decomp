// FUN_overlay_12__02134bac - readable. matched: src/ov012/FUN_overlay_12__02134bac.c
/* Construct the shop-buy controller with background layer, message bank, and item buffer. */
#define OV_SELF_02134BAC
#include "psz_ov012_c.h"

int *CityFacC_ShopBuy_Ctor(int *obj)
{
    obj[0]=0;
    CityFacC_ShopBg_Ctor(obj+1);
    obj[2]=0;
    CityFacC_ShopMsg_LoadBank(obj+3);
    obj[4]=-1;
    BattleItemEntry_Clear(obj+5);
    obj[9]=0;
    return obj;
}
