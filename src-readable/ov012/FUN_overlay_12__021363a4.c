// FUN_overlay_12__021363a4 - readable. matched: src/ov012/FUN_overlay_12__021363a4.c
/* Clear a single 20-byte reward slot entry in the password/mission reward handler. */
#define OV_SELF_021363A4
#include "psz_ov012_c.h"

void *CityFacC_PassReward_ClearSlot(unsigned int *obj)
{
    int idx;
    obj[4]=0;
    ItemIdKey_Clear(obj);
    for(idx=0;idx<3;idx++)obj[idx+1]=0;
    return obj;
}
