// FUN_overlay_12__0212b648 - readable. matched: src/ov012/FUN_overlay_12__0212b648.c
/* Move the trade UI cursor up and play the cursor or boundary sound cue. */
#define OV_SELF_0212B648
#include "psz_ov012_b.h"

void CityFacB_TradeCursor_MoveUp(int *ctx) {
    int feedback=2;
    switch(ctx[2]) {
    case 0:
        if(ctx[1]>0)ctx[1]--;
        else feedback=5;
        break;
    case 2:
        ctx[2]=1;
        break;
    default:
        feedback=5;
        break;
    }
    StageAudio_PlayCue(0,feedback,0,0,-1);
}
