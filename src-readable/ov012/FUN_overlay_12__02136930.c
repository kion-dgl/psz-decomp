// FUN_overlay_12__02136930 - readable. matched: src/ov012/FUN_overlay_12__02136930.c
/* Handle up/down yes-no cursor selection when the facility dialog is focused. */
#define OV_SELF_02136930
#include "psz_ov012_c.h"

void CityFacC_FacDialog_UpdateInput(int *obj)
{
    if(obj[9]&&obj[24]<=0&&g_CityFacC_DialogInputMaskTable[obj[20]].field[0]) {
        if(Pad_IsRepeatPressed(128)) {
            if(!obj[16]) {
                StageAudio_PlayCue(0,2,0,0,-1);
                obj[16]++;
            }
            
        } else if(Pad_IsRepeatPressed(64)) {
            if(obj[16]) {
                StageAudio_PlayCue(0,2,0,0,-1);
                obj[16]=0;
            }
            
        }
        
    }
}
