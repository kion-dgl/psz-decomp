// FUN_overlay_12__0212dd78 - readable. matched: src/ov012/FUN_overlay_12__0212dd78.c
/* Poll up/down input to move the cursor across the seven Collector categories. */
#define OV_SELF_0212DD78
#include "psz_ov012_b.h"

void CityFacB_CatalogHub_Update(int *ctx) {
    if(ctx[16]==1&&ctx[9]) {
        if(Pad_IsHeld(128)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            ctx[17]++;
            if(ctx[17]>=7)ctx[17]=0;
        } else if(Pad_IsHeld(64)) {
            StageAudio_PlayCue(0,2,0,0,-1);
            ctx[17]--;
            if(ctx[17]<0)ctx[17]=6;
        }
    }
}
