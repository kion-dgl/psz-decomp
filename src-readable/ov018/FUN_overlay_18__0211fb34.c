// FUN_overlay_18__0211fb34 - readable. matched: src/ov018/FUN_overlay_18__0211fb34.c
/* Rotate the current 2D animation matrix and its rotation basis by fixed-point (sin, cos). */
#define OV_SELF_0211FB34
#include "psz_ov018.h"

void WirelessMenu_AnimRotate(int **player, int sin_fx, int cos_fx)
{
    int *mtx = player[225];
    ov_s64 wide_sin = sin_fx, wide_cos = cos_fx;
    int m00 = OV_INT((wide_cos * mtx[0] + wide_sin * mtx[2]) >> 12);
    int m01 = OV_INT((wide_cos * mtx[1] + wide_sin * mtx[3]) >> 12);
    int m10 = OV_INT((wide_cos * mtx[2] - wide_sin * mtx[0]) >> 12);
    int m11 = OV_INT((wide_cos * mtx[3] - wide_sin * mtx[1]) >> 12);
    mtx[0] = m00;
    mtx[1] = m01;
    mtx[2] = m10;
    mtx[3] = m11;
    m00 = OV_INT((wide_cos * mtx[6] + wide_sin * mtx[8]) >> 12);
    m01 = OV_INT((wide_cos * mtx[7] + wide_sin * mtx[9]) >> 12);
    m10 = OV_INT((wide_cos * mtx[8] - wide_sin * mtx[6]) >> 12);
    m11 = OV_INT((wide_cos * mtx[9] - wide_sin * mtx[7]) >> 12);
    mtx[6] = m00;
    mtx[7] = m01;
    mtx[8] = m10;
    mtx[9] = m11;
}
