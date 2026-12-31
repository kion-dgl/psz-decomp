// FUN_overlay_12__02135750 - readable. matched: src/ov012/FUN_overlay_12__02135750.c
/* Handle up/down cursor movement and confirm input on the Buy/Sell shop root menu. */
#define OV_SELF_02135750
#include "psz_ov012_c.h"

int CityFacC_ShopScene_PollMenuInput(int *obj)
{
    if(Pad_IsRepeatPressed(1)) {
        if(!ScreenFade_IsAnyActive()) {
            StageAudio_PlayCue(0,0,0,0,-1);
            return 1;
        }
        
    } else if(Pad_IsHeld(64)||Pad_IsHeld(128)) {
        obj[5]^=1;
        StageAudio_PlayCue(0,2,0,0,-1);
    }
    return 0;
}
