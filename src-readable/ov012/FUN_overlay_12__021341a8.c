// FUN_overlay_12__021341a8 - readable. matched: src/ov012/FUN_overlay_12__021341a8.c
/* Clamp a secondary attribute percentage to 1..99, returning 0 when out of range. */
#define OV_SELF_021341A8
#include "psz_ov012_c.h"

int CityFacC_ShopStock_ClampPercentB(int value)
{
    if(value<=0 || value>99) return 0;
    return value;
}
