// FUN_overlay_12__021323b0 - readable. matched: src/ov012/FUN_overlay_12__021323b0.c
/* Insert an item and metadata row into the global shop item list panel if present. */
#define OV_SELF_021323B0
#include "psz_ov012_c.h"

int CityFacC_ShopList_AddEntryGlobal(unsigned int first_val, unsigned int second_val)
{
    void *ptr=g_CityFacC_ShopListInst;
    if(ptr)return CityFacC_ShopList_AddEntry(ptr,first_val,second_val);
    return 0;
}
