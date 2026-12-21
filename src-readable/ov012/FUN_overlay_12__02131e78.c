// FUN_overlay_12__02131e78 - readable. matched: src/ov012/FUN_overlay_12__02131e78.c
/* Update focus state and dispatch confirm/cancel/shoulder/update virtual button handlers. */
#define OV_SELF_02131E78
#include "psz_ov012_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacC_FacTask_PollButtons(int *self)
{
    int cur_active=CityFacC_FacTask_IsTopMost(self);self[9]=cur_active;
    if(cur_active){
        if(!self[10])CALL_VOID(52);
        if(!ScreenFade_IsAnyActive()){
            if(Pad_IsRepeatPressed(1)&&CALL_BOOL(28)){
                if(!self[15])StageAudio_PlayCue(0,0,0,0,-1);return;
            }
            if(Pad_IsRepeatPressed(2)&&CALL_BOOL(32)){StageAudio_PlayCue(0,1,0,0,-1);return;}
            if(Pad_IsRepeatPressed(8)&&CALL_BOOL(40)){StageAudio_PlayCue(0,1,0,0,-1);return;}
            if(Pad_IsRepeatPressed(2048)&&CALL_BOOL(36)){StageAudio_PlayCue(0,0,0,0,-1);return;}
        }
    }
    if(Pad_IsRepeatPressed(256)&&CALL_BOOL(44))return;
    if(Pad_IsRepeatPressed(512)&&CALL_BOOL(48))return;
    CALL_VOID(20);self[10]=cur_active;
}

#ifdef __cplusplus
}
#endif
