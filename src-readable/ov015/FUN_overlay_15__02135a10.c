// FUN_overlay_15__02135a10 - readable. matched: src/ov015/FUN_overlay_15__02135a10.c
/* Set the 2-bit BG priority field on one or all OAM entries of a sprite. */
#define OV_SELF_02135A10
#include "psz_ov015_b.h"

void WifiPlayB_SetSpritePriority(WifiPlayB_02135A10_Obj *p, int index, unsigned int value) {
    WifiPlayB_02135A10_Rec *recs = p->recs;
    if (index >= 0) {
        unsigned int m = recs[index].attr2 & ~0xc00;
        recs[index].attr2 = m | (value << 10);
    } else {
        int i;
        for (i = 0; i < p->count; i++)
            recs[i].attr2 = (recs[i].attr2 & ~0xc00) | (value << 10);
    }
}
