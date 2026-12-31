// FUN_overlay_12__021363e8 - readable. matched: src/ov012/FUN_overlay_12__021363e8.c
/* Free the global password/mission reward handler singleton. */
#define OV_SELF_021363E8
#include "psz_ov012_c.h"

void CityFacC_PassReward_DestroyGlobal(void)
{
    void *cur_object=g_CityFacC_PassRewardInst;
    if(cur_object) {
        if(cur_object) psz_delete(cur_object);
        g_CityFacC_PassRewardInst=0;
    }
}
