// FUN_overlay_12__021341d4 - readable. matched: src/ov012/FUN_overlay_12__021341d4.c
/* Enable the global loot override table with the specified mode and region bytes. */
#define OV_SELF_021341D4
#include "psz_ov012_c.h"

void CityFacC_ShopStock_SetLootOverride(unsigned int first_val, unsigned int second_val)
{
    *g_LootOverrideActiveData=1;
    *g_LootOverrideModeData=first_val;
    *g_LootOverrideRegionData=second_val;
}
