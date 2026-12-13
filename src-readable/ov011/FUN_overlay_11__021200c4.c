// FUN_overlay_11__021200c4 - readable. matched: src/ov011/FUN_overlay_11__021200c4.c
/* Translate the current 2D animation affine matrix by fixed-point (dx, dy). */
#define OV_SELF_021200C4
#include "psz_ov011.h"

void CharCreate_AnimTranslate(char *player, int dx, int dy)
{
    int *mtx = OV_PTR_AT(int *, player, 900);
    long long lx = dx;
    long long ly = dy;
    mtx[4] += OV_S32((lx * mtx[0] + ly * mtx[2]) >> 12);
    mtx[5] += OV_S32((lx * mtx[1] + ly * mtx[3]) >> 12);
}
