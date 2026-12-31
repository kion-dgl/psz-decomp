// FUN_overlay_12__0212d42c - readable. matched: src/ov012/FUN_overlay_12__0212d42c.c
/* Clear a single 10-slot record-log entry's flags and auxiliary counter. */
#define OV_SELF_0212D42C
#include "psz_ov012_b.h"

void CityFacB_RecordLog_ClearEntry(unsigned int *ctx, int index) {
    if (index >= 0 && index < 10) {
        ctx[index] &= 0x80000000;
        ctx[index] &= 0x7fffffff;
        (OV_U16PTR((ctx + 10)))[index] = 0;
    }
}
