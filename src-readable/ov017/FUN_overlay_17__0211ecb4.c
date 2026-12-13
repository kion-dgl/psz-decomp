// FUN_overlay_17__0211ecb4 - readable. matched: src/ov017/FUN_overlay_17__0211ecb4.c
/* Post-scale the top StorySprite affine and scale-only submatrices with rounded 20.12 fixed math. */
#define OV_SELF_0211ECB4
#include "psz_ov017.h"

void StorySprite_ScaleMtx(unsigned char *sprite, int scale_x, int scale_y)
{
    int *mtx = OV17_S32PTR_AT(sprite, 900);

    mtx[0] = OV_S32((OV_S64(scale_x) * mtx[0] + 2048) >> 12);
    mtx[1] = OV_S32((OV_S64(scale_x) * mtx[1] + 2048) >> 12);
    mtx[2] = OV_S32((OV_S64(scale_y) * mtx[2] + 2048) >> 12);
    mtx[3] = OV_S32((OV_S64(scale_y) * mtx[3] + 2048) >> 12);
    mtx[10] = OV_S32((OV_S64(scale_x) * mtx[10] + 2048) >> 12);
    mtx[11] = OV_S32((OV_S64(scale_x) * mtx[11] + 2048) >> 12);
    mtx[12] = OV_S32((OV_S64(scale_y) * mtx[12] + 2048) >> 12);
    mtx[13] = OV_S32((OV_S64(scale_y) * mtx[13] + 2048) >> 12);
}
