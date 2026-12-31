// FUN_overlay_12__02133018 - readable. matched: src/ov012/FUN_overlay_12__02133018.c
/* Initialize a 6-word shop list auxiliary metadata block to sentinel defaults. */
#define OV_SELF_02133018
#include "psz_ov012_c.h"

void *CityFacC_ShopList_ResetAuxData(unsigned int *self)
{
    self[0]=~0u;
    self[1]=0;
    self[2]=~0u;
    self[3]=0;
    self[4]=~0u;
    self[5]=0;
    return self;
}
