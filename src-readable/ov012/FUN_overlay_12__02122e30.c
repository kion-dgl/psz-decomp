// FUN_overlay_12__02122e30 - readable. matched: src/ov012/FUN_overlay_12__02122e30.c
/* Decrement the cursor row, wrapping to the last row from zero. */
#define OV_SELF_02122E30
#include "psz_ov012_a.h"

void CityFacA_SoftKbdCursorUp(int *s) {
    if (s[4] > 0)
        s[4] = s[4] - 1;
    else
        s[4] = s[2] - 1;
}
