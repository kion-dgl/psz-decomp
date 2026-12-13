// FUN_overlay_12__0212b6bc - readable. matched: src/ov012/FUN_overlay_12__0212b6bc.c
/* Move the trade UI cursor right into the action buttons and play sound cue. */
#define OV_SELF_0212B6BC
#include "psz_ov012_b.h"

void CityFacB_TradeCursor_MoveRight(int *ctx) {
    int sound=2;
    if(!ctx[2]) {
        if(ctx[0]<3)ctx[0]++;
        else ctx[2]=1;
    } else
    sound=5;
    StageAudio_PlayCue(0,sound,0,0,-1);
}
