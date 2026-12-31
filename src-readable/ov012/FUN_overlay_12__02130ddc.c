// FUN_overlay_12__02130ddc - readable. matched: src/ov012/FUN_overlay_12__02130ddc.c
/* Return to play-record categories or fade out to close the play-record viewer. */
#define OV_SELF_02130DDC
#include "psz_ov012_c.h"

int CityFacC_PlayRecord_OnCancel(int *obj)
{
    if(obj[16]!=1)return 0;
    if(obj[17]==1) {
        CityFacC_PlayRecord_EnterCategoryList(obj);
        return 1;
    }
    obj[16]=2;
    CityFacC_FacTask_StartFadeOut(obj,1);
    return 1;
}
