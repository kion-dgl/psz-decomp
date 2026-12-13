// FUN_overlay_12__0212d454 - readable. matched: src/ov012/FUN_overlay_12__0212d454.c
/* Count leading non-zero entries in a 10-slot record-log array. */
#define OV_SELF_0212D454
#include "psz_ov012_b.h"

int CityFacB_RecordLog_CountUsed(struct Entry *ctx) {
    int i;
    for (i = 0; i < 10; i++) {
        if (ctx[i].val == 0)
            return i;
    }
    return 10;
}
