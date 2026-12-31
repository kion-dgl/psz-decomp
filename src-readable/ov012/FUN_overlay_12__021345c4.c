// FUN_overlay_12__021345c4 - readable. matched: src/ov012/FUN_overlay_12__021345c4.c
/* Look up the 8-byte price entry for an item key inside its category sub-table. */
#define OV_SELF_021345C4
#include "psz_ov012_c.h"

void *CityFacC_ShopStock_FindPriceEntry(unsigned int *obj, const unsigned char *entry_key)
{
    int idx;
    if(CityFacC_ShopStock_IsSpecialWeapon(entry_key))idx=entry_key[3];
    else idx=entry_key[2];
    if(obj[1] && idx<*OV012C_S16PTR(obj))return OV_CPTR(obj[1])+idx*8;
    return OV_VPTR(((unsigned int)g_CityFacC_PriceEntryFallback));
}
