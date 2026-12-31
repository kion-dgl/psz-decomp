// FUN_overlay_12__02135430 - readable. matched: src/ov012/FUN_overlay_12__02135430.c
/* Allocate and construct the global shop-buy controller singleton. */
#define OV_SELF_02135430
#include "psz_ov012_c.h"

void CityFacC_ShopBuy_CreateGlobal(void)
{
    if(!*g_CityFacC_ShopBuyInst.f) {
        void *ptr=psz_new(40);
        if(ptr)ptr=CityFacC_ShopBuy_Ctor(ptr);
        *g_CityFacC_ShopBuyInst.f=ptr;
    }
}
