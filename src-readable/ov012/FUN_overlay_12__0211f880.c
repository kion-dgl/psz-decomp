// FUN_overlay_12__0211f880 - readable. matched: src/ov012/FUN_overlay_12__0211f880.c
/* Clamp the selected row index and scroll offset to valid bounds. */
#define OV_SELF_0211F880
#include "psz_ov012_a.h"

void CityFacA_ScrollWindowClamp(int *p) {
    if (p[2] >= p[0]) p[2] = p[0] - 1;
    if (p[2] - p[3] >= p[1])
        p[3] = p[2] - (p[1] - 1);
    else if (p[2] - p[3] < 0)
        p[3] = p[2];
    else if (p[3] < 0)
        p[3] = p[1] - 1;
    if (!p[0]) {
        p[2] = 0;
        p[3] = 0;
    }
}
