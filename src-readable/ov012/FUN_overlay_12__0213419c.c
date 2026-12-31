// FUN_overlay_12__0213419c - readable. matched: src/ov012/FUN_overlay_12__0213419c.c
/* Clamp an element/attribute percentage to 1..99, returning 0 when out of range. */
#define OV_SELF_0213419C
#include "psz_ov012_c.h"

int CityFacC_ShopStock_ClampPercentA(int value)
{
    if(value<=0 || value>99) return 0;
    return value;
}
