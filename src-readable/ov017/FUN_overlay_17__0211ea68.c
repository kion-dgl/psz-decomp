// FUN_overlay_17__0211ea68 - readable. matched: src/ov017/FUN_overlay_17__0211ea68.c
/* Post-translate the top StorySprite 2D transform matrix by (dx, dy) in 20.12 fixed point. */
#define OV_SELF_0211EA68
#include "psz_ov017.h"

void StorySprite_TranslateMtx(int **sprite, int dx, int dy)
{
    int *mtx = sprite[225];
    long long fx_dx = dx;
    long long fx_dy = dy;

    mtx[4] += OV_S32((fx_dx * mtx[0] + fx_dy * mtx[2]) >> 12);
    mtx[5] += OV_S32((fx_dx * mtx[1] + fx_dy * mtx[3]) >> 12);
}
