// FUN_overlay_12__0213369c - readable. matched: src/ov012/FUN_overlay_12__0213369c.c
/* Invoke the quantity picker's confirm callback and close the popup on acceptance. */
#define OV_SELF_0213369C
#include "psz_ov012_c.h"

int CityFacC_QtyPopup_OnConfirm(int *self)
{
    int out_status=1;
    if(self[21])out_status=((int (*)(int))self[21])(self[23]);
    if(out_status){
        if(self[22]){self[15]=1;StageAudio_PlayCue(5,3,0,0,-1);}
        CityFacC_FacTask_InvokeDestroy(self);
    }else StageAudio_PlayCue(0,5,0,0,-1);
    return out_status;
}
