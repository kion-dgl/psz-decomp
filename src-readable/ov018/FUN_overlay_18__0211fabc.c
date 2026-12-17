// FUN_overlay_18__0211fabc - readable. matched: src/ov018/FUN_overlay_18__0211fabc.c
/* Translate the current 2D animation matrix top by a fixed-point (dx, dy) offset. */
#define OV_SELF_0211FABC
#include "psz_ov018.h"

void WirelessMenu_AnimTranslate(int **player, int dx, int dy)
{
    int *mtx = player[225];
    ov_s64 wide_x = dx, wide_y = dy;
    mtx[4] += OV_INT((wide_x * mtx[0] + wide_y * mtx[2]) >> 12);
    mtx[5] += OV_INT((wide_x * mtx[1] + wide_y * mtx[3]) >> 12);
}
