// FUN_overlay_12__02136404 - readable. matched: src/ov012/FUN_overlay_12__02136404.c
/* Tick the global password/mission reward handler if present. */
#define OV_SELF_02136404
#include "psz_ov012_c.h"

int CityFacC_PassReward_UpdateGlobal(void)
{
    void *cur_object=g_CityFacC_PassRewardInst;
    if(cur_object) return CityFacC_PassReward_Update(cur_object);
    return 0;
}
