// FUN_overlay_12__02123b5c - readable. matched: src/ov012/FUN_overlay_12__02123b5c.c
/* Set the cursor column if within the grid width. */
#define OV_SELF_02123B5C
#include "psz_ov012_a.h"

void CityFacA_SoftKbdCursorSetX(void *a, ov_s32 b) {
    if (b >= 0 && b < OV012A_DEREF_S32(OV_U8PTR(a) + 4))
        OV012A_DEREF_S32(OV_U8PTR(a) + 12) = b;
}
