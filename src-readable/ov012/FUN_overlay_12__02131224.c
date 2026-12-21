// FUN_overlay_12__02131224 - readable. matched: src/ov012/FUN_overlay_12__02131224.c
/* Start the exit fade when cancelling out of the title list viewer. */
#define OV_SELF_02131224
#include "psz_ov012_c.h"

int CityFacC_TitleList_OnCancel(unsigned int *obj)
{
    if(obj[16]!=1)return 0;
    obj[16]=2;
    CityFacC_FacTask_StartFadeOut(obj,1);
    return 1;
}
