// FUN_overlay_12__02135454 - readable. matched: src/ov012/FUN_overlay_12__02135454.c
/* Return the global shop-buy controller singleton pointer, or null. */
#define OV_SELF_02135454
#include "psz_ov012_c.h"

void *CityFacC_ShopBuy_GetGlobal(void)
{
    void *cur_value=g_CityFacC_ShopBuyInst;
    if(cur_value) return cur_value;
    return 0;
}
