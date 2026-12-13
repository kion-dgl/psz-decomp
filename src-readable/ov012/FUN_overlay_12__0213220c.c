// FUN_overlay_12__0213220c - readable. matched: src/ov012/FUN_overlay_12__0213220c.c
/* Return how many Photon Drops the player currently holds in inventory. */
#define OV_SELF_0213220C
#include "psz_ov012_c.h"

int CityFacC_ShopItem_GetPhotonDropCount(void)
{
    unsigned cur_id;
    CityFacC_ShopItem_InitPhotonDropKey(&cur_id);
    return CityFacC_ShopItem_GetInventoryQty(&cur_id);
}
