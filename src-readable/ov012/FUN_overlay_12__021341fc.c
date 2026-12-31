// FUN_overlay_12__021341fc - readable. matched: src/ov012/FUN_overlay_12__021341fc.c
/* Return the active shop kind identifier from the global stock manager, or ~0u. */
#define OV_SELF_021341FC
#include "psz_ov012_c.h"

unsigned int CityFacC_ShopStock_GetShopKind(void)
{
    unsigned int *object=g_CityFacC_ShopStockInst;
    if(object) return object[1];
    return ~0u;
}
