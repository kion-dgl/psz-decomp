// FUN_overlay_12__021319b0 - readable. matched: src/ov012/FUN_overlay_12__021319b0.c
/* Close the active confirmation dialog owned by the title-reward UI. */
#define OV_SELF_021319B0
#include "psz_ov012_c.h"

void CityFacC_TitleReward_CloseDialog(void)
{
    int *cur_self=g_CityFacC_TitleRewardInst;
    if(cur_self){CityFacC_FacDialog_DestroyById(cur_self[118],cur_self);cur_self[118]=-1;}
}
