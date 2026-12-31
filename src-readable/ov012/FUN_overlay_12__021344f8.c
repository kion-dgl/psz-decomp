// FUN_overlay_12__021344f8 - readable. matched: src/ov012/FUN_overlay_12__021344f8.c
/* Compute the sell/buy price for an item using the global shop stock manager. */
#define OV_SELF_021344F8
#include "psz_ov012_c.h"

int CityFacC_ShopStock_GetSellPriceGlobal(unsigned int selector)
{
    void *ptr=g_CityFacC_ShopStockInst;
    if(ptr)return CityFacC_ShopStock_CalcItemPrice(ptr,selector);
    return 0;
}
