// FUN_overlay_12__02134074 - readable. matched: src/ov012/FUN_overlay_12__02134074.c
/* Query the equip category tab group (0..3) for an item record via the info window. */
#define OV_SELF_02134074
#include "psz_ov012_c.h"

int CityFacC_ShopInfoWin_GetEquipGroup(const void *record)
{
    if(CityFacC_ShopInfoWin_IsReady())return ItemDesc_GetEquipGroup(ItemInfoWin_GetInstance(),record);
    return 3;
}
