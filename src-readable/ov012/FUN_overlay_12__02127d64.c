// FUN_overlay_12__02127d64 - readable. matched: src/ov012/FUN_overlay_12__02127d64.c
/* Handle up/down cursor wrapping and confirm input for the Custom Shop menu. */
#define OV_SELF_02127D64
#include "psz_ov012_b.h"

int CityFacB_CustomMenu_PollNavInput(int *ctx) {
    if(Pad_IsHeld(64)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        ctx[3]--;
    } else if(Pad_IsHeld(128)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        ctx[3]++;
    }
    if(ctx[3]>=2)ctx[3]=0;
    else if(ctx[3]<0)ctx[3]=1;
    if(Pad_IsRepeatPressed(1)) {
        StageAudio_PlayCue(0,0,0,0,-1);
        return 1;
    }
    return 0;
}
