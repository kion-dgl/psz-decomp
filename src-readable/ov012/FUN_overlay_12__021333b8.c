// FUN_overlay_12__021333b8 - readable. matched: src/ov012/FUN_overlay_12__021333b8.c
/* Handle D-pad up/down digit increment/decrement and left/right digit selection. */
#define OV_SELF_021333B8
#include "psz_ov012_c.h"

void CityFacC_QtyPopup_UpdateInput(int *self)
{
    int cur_previous_digit=self[24],previous_value=self[23],direction=-1;
    if(Pad_IsHeld(128)) {
        int value=self[23];direction=1;
        if(self[19]==value)self[23]=self[18];
        else self[23]=value-CityFacC_QtyPopup_GetDigitStep(self);
    } else if(Pad_IsHeld(64)) {
        int value=self[23];direction=0;
        if(self[18]==value)self[23]=self[19];
        else self[23]=value+CityFacC_QtyPopup_GetDigitStep(self);
    } else if(Pad_IsHeld(16)) {
        self[24]--;
        if(self[24]<0){self[24]=0;self[23]=self[19];}
    } else if(Pad_IsHeld(32)) {
        self[24]++;
        if(self[24]>=self[25]){self[24]=self[25]-1;self[23]=self[18];}
    }
    if(self[18]<self[23])self[23]=self[18];
    if(self[23]<self[19])self[23]=self[19];
    if(direction!=-1) {
        if(previous_value!=self[23]) {
            StageAudio_PlayCue(0,2,0,0,-1);
            CityFacC_QtyPopup_TriggerArrowAnim(self,direction);
        } else StageAudio_PlayCue(0,5,0,0,-1);
    } else if(cur_previous_digit!=self[24] || previous_value!=self[23])StageAudio_PlayCue(0,2,0,0,-1);
}
