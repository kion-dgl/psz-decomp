// FUN_overlay_12__0212b6ec - readable. matched: src/ov012/FUN_overlay_12__0212b6ec.c
/* Move the trade UI cursor left back into the offer grid and play sound cue. */
#define OV_SELF_0212B6EC
#include "psz_ov012_b.h"

void CityFacB_TradeCursor_MoveLeft(int *ctx) {
    int sound=2;
    if(!ctx[2]) {
        if(ctx[0]>0)ctx[0]--;
        else sound=5;
    } else
    ctx[2]=0;
    StageAudio_PlayCue(0,sound,0,0,-1);
}
