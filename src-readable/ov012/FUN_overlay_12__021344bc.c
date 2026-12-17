// FUN_overlay_12__021344bc - readable. matched: src/ov012/FUN_overlay_12__021344bc.c
/* Return a pointer to generated shop stock entry at index, or a fallback empty entry. */
#define OV_SELF_021344BC
#include "psz_ov012_c.h"

void *CityFacC_ShopStock_GetStockEntry(int index)
{
    unsigned int *ptr = g_CityFacC_ShopStockInst;
    if (ptr) {
        int num_items = (int)ptr[2];
        if (index >= 0 && index < num_items) return OV_CPTR(ptr[3])+ 20 * index;
    }
    return g_CityFacC_EmptyStockEntry;
}
