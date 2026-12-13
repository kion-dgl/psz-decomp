// FUN_overlay_12__02135c88 - readable. matched: src/ov012/FUN_overlay_12__02135c88.c
/* Allocate and construct the global shop-sell controller singleton. */
#define OV_SELF_02135C88
#include "psz_ov012_c.h"

void CityFacC_ShopSell_CreateGlobal(void)
{
    if(!*g_CityFacC_ShopSellInst.f) {
        void *ptr=psz_new(44);
        if(ptr)ptr=CityFacC_ShopSell_Ctor(ptr);
        *g_CityFacC_ShopSellInst.f=ptr;
    }
}
