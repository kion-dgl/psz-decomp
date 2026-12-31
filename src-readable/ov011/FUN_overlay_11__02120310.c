// FUN_overlay_11__02120310 - readable. matched: src/ov011/FUN_overlay_11__02120310.c
/* Scale the current 2D animation affine and scale-only matrices by fixed-point (scale_x, scale_y). */
#define OV_SELF_02120310
#include "psz_ov011.h"

void CharCreate_AnimScale(char *player, int scale_x, int scale_y)
{
    int *mtx = OV_PTR_AT(int *, player, 900);
    mtx[0] = OV_S32((OV_S64(scale_x) * mtx[0] + 2048) >> 12);
    mtx[1] = OV_S32((OV_S64(scale_x) * mtx[1] + 2048) >> 12);
    mtx[2] = OV_S32((OV_S64(scale_y) * mtx[2] + 2048) >> 12);
    mtx[3] = OV_S32((OV_S64(scale_y) * mtx[3] + 2048) >> 12);
    mtx[10] = OV_S32((OV_S64(scale_x) * mtx[10] + 2048) >> 12);
    mtx[11] = OV_S32((OV_S64(scale_x) * mtx[11] + 2048) >> 12);
    mtx[12] = OV_S32((OV_S64(scale_y) * mtx[12] + 2048) >> 12);
    mtx[13] = OV_S32((OV_S64(scale_y) * mtx[13] + 2048) >> 12);
}
