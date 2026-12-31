// FUN_overlay_12__02134868 - readable. matched: src/ov012/FUN_overlay_12__02134868.c
/* Store the secondary shop status flag into the shop controller state block. */
#define OV_SELF_02134868
#include "psz_ov012_c.h"

void CityFacC_ShopStock_SetShopFlag(int val)
{
    G[1] = val;
}
