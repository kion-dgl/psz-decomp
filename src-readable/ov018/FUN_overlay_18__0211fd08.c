// FUN_overlay_18__0211fd08 - readable. matched: src/ov018/FUN_overlay_18__0211fd08.c
/* Scale the current 2D animation matrix and its scale basis by fixed-point (sx, sy). */
#define OV_SELF_0211FD08
#include "psz_ov018.h"

void WirelessMenu_AnimScale(unsigned char *player, int scale_x, int scale_y)
{
    int *mtx = OV_PTR_AT(int *, player, 900);
    mtx[0] = OV_INT((OV_S64(scale_x) * mtx[0] + 2048) >> 12);
    mtx[1] = OV_INT((OV_S64(scale_x) * mtx[1] + 2048) >> 12);
    mtx[2] = OV_INT((OV_S64(scale_y) * mtx[2] + 2048) >> 12);
    mtx[3] = OV_INT((OV_S64(scale_y) * mtx[3] + 2048) >> 12);
    mtx[10] = OV_INT((OV_S64(scale_x) * mtx[10] + 2048) >> 12);
    mtx[11] = OV_INT((OV_S64(scale_x) * mtx[11] + 2048) >> 12);
    mtx[12] = OV_INT((OV_S64(scale_y) * mtx[12] + 2048) >> 12);
    mtx[13] = OV_INT((OV_S64(scale_y) * mtx[13] + 2048) >> 12);
}
