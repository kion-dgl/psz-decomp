// FUN_overlay_12__0212db9c - readable. matched: src/ov012/FUN_overlay_12__0212db9c.c
/* Advance to the next non-empty unlock category (enemy, quest, or title). */
#define OV_SELF_0212DB9C
#include "psz_ov012_b.h"

int CityFacB_UnlockPopup_AdvanceCategory(int *ctx) {
    int i;
    for(i=ctx[17]+1;i<3;i++)if(ctx[67+i]>0) {
        ctx[17]=i;
        return 1;
    }
    return 0;
}
