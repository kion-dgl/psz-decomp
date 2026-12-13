// FUN_overlay_12__0212b684 - readable. matched: src/ov012/FUN_overlay_12__0212b684.c
/* Move the trade UI cursor down and play the cursor or boundary sound cue. */
#define OV_SELF_0212B684
#include "psz_ov012_b.h"

void CityFacB_TradeCursor_MoveDown(int *ctx) {
    int sound=2;
    switch(ctx[2]) {
    case 0:
        if(ctx[1]<3)ctx[1]++;
        else sound=5;
        break;
    case 1:
        ctx[2]=2;
        break;
    default:
        sound=5;
    }
    StageAudio_PlayCue(0,sound,0,0,-1);
}
