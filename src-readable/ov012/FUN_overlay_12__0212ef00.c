// FUN_overlay_12__0212ef00 - readable. matched: src/ov012/FUN_overlay_12__0212ef00.c
/* Step 2D Bestiary list navigation and flag text redraw when selection changes. */
#define OV_SELF_0212EF00
#include "psz_ov012_b.h"

void CityFacB_Bestiary_UpdateListMode(int *ctx) {
    if(ctx[18]>0) {
        int old=ctx[59];
        CityFacB_Bestiary_PollListScroll(ctx);
        if(old!=ctx[59])ctx[63]=1;
    }
}
