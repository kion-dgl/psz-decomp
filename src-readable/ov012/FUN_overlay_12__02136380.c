// FUN_overlay_12__02136380 - readable. matched: src/ov012/FUN_overlay_12__02136380.c
/* Allocate and construct the global password/mission reward handler singleton. */
#define OV_SELF_02136380
#include "psz_ov012_c.h"

void CityFacC_PassReward_CreateGlobal(void)
{
    if(!*g_CityFacC_PassRewardInst.f) {
        void *ptr=psz_new(92);
        if(ptr)ptr=CityFacC_PassReward_Ctor(ptr);
        *g_CityFacC_PassRewardInst.f=ptr;
    }
}
