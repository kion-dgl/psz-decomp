// FUN_overlay_12__021344e4 - readable. matched: src/ov012/FUN_overlay_12__021344e4.c
/* Return the number of generated items in the active shop stock list. */
#define OV_SELF_021344E4
#include "psz_ov012_c.h"

unsigned int CityFacC_ShopStock_GetStockCount(void)
{
    unsigned int *ptr=g_CityFacC_ShopStockInst;
    if(ptr)return ptr[2];
    return 0;
}
