// FUN_overlay_17__0211eae0 - readable. matched: src/ov017/FUN_overlay_17__0211eae0.c
/* Post-rotate the top StorySprite affine and rotation-only submatrices by (sin_fx, cos_fx). */
#define OV_SELF_0211EAE0
#include "psz_ov017.h"

void StorySprite_RotateMtx(int **sprite, int sin_fx, int cos_fx)
{
    int *mtx = sprite[225];
    long long sin_wide = sin_fx;
    int col0 = OV_S32((OV_S64(cos_fx) * mtx[0] + sin_wide * mtx[2]) >> 12);
    int col1 = OV_S32((OV_S64(cos_fx) * mtx[1] + sin_wide * mtx[3]) >> 12);
    int col2 = OV_S32((OV_S64(cos_fx) * mtx[2] - sin_wide * mtx[0]) >> 12);
    int col3 = OV_S32((OV_S64(cos_fx) * mtx[3] - sin_wide * mtx[1]) >> 12);

    mtx[0] = col0;
    mtx[1] = col1;
    mtx[2] = col2;
    mtx[3] = col3;
    col0 = OV_S32((OV_S64(cos_fx) * mtx[6] + sin_wide * mtx[8]) >> 12);
    col1 = OV_S32((OV_S64(cos_fx) * mtx[7] + sin_wide * mtx[9]) >> 12);
    col2 = OV_S32((OV_S64(cos_fx) * mtx[8] - sin_wide * mtx[6]) >> 12);
    col3 = OV_S32((OV_S64(cos_fx) * mtx[9] - sin_wide * mtx[7]) >> 12);
    mtx[6] = col0;
    mtx[7] = col1;
    mtx[8] = col2;
    mtx[9] = col3;
}
