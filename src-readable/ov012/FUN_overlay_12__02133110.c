// FUN_overlay_12__02133110 - readable. matched: src/ov012/FUN_overlay_12__02133110.c
/* Copy a 6-word shop list auxiliary metadata structure. */
#define OV_SELF_02133110
#include "psz_ov012_c.h"

void CityFacC_ShopList_CopyAuxData(int *first_val, int *second_val)
{
    first_val[0] = second_val[0];
    first_val[1] = second_val[1];
    first_val[2] = second_val[2];
    first_val[3] = second_val[3];
    first_val[4] = second_val[4];
    first_val[5] = second_val[5];
}
