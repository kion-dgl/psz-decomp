// FUN_overlay_12__02128f5c - readable. matched: src/ov012/FUN_overlay_12__02128f5c.c
/* Handle up/down cursor wrapping across the four Storage options and confirm. */
#define OV_SELF_02128F5C
#include "psz_ov012_b.h"

int CityFacB_StorageCtrl_PollNavInput(int *ctx) {
    if(Pad_IsHeld(64)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        ctx[3]--;
    } else if(Pad_IsHeld(128)) {
        StageAudio_PlayCue(0,2,0,0,-1);
        ctx[3]++;
    }
    if(ctx[3]>=4)ctx[3]=0;
    else if(ctx[3]<0)ctx[3]=3;
    if(Pad_IsRepeatPressed(1)) {
        StageAudio_PlayCue(0,0,0,0,-1);
        return 1;
    }
    return 0;
}
