// FUN_overlay_12__02135cac - readable. matched: src/ov012/FUN_overlay_12__02135cac.c
/* Return the global shop-sell controller singleton pointer, or null. */
#define OV_SELF_02135CAC
#include "psz_ov012_c.h"

void *CityFacC_ShopSell_GetGlobal(void)
{
    void *cur_value=g_CityFacC_ShopSellInst;
    if(cur_value) return cur_value;
    return 0;
}
