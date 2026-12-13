// FUN_overlay_12__02123b6c - readable. matched: src/ov012/FUN_overlay_12__02123b6c.c
/* Set the cursor row if within the grid height. */
#define OV_SELF_02123B6C
#include "psz_ov012_a.h"

void CityFacA_SoftKbdCursorSetY(void *a, ov_s32 b) {
    if (b >= 0 && b < OV012A_DEREF_S32(OV_U8PTR(a) + 8))
        OV012A_DEREF_S32(OV_U8PTR(a) + 16) = b;
}
