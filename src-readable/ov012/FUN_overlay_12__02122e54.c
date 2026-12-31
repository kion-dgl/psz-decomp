// FUN_overlay_12__02122e54 - readable. matched: src/ov012/FUN_overlay_12__02122e54.c
/* Decrement the cursor column, wrapping to the last column from zero. */
#define OV_SELF_02122E54
#include "psz_ov012_a.h"

void CityFacA_SoftKbdCursorLeft(int *s) {
    if (s[3] > 0)
        s[3] = s[3] - 1;
    else
        s[3] = s[1] - 1;
}
