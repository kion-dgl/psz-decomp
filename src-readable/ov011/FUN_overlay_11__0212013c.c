// FUN_overlay_11__0212013c - readable. matched: src/ov011/FUN_overlay_11__0212013c.c
/* Rotate the current 2D animation affine and rotation-only matrices by fixed-point (sin_val, cos_val). */
#define OV_SELF_0212013C
#include "psz_ov011.h"

void CharCreate_AnimRotate(char *player, int sin_val, int cos_val)
{
    int *mtx = OV_PTR_AT(int *, player, 900);
    long long lsin = sin_val;
    long long lcos = cos_val;
    int r0, r1, r2, r3;

    r0 = OV_S32((lcos * mtx[0] + lsin * mtx[2]) >> 12);
    r1 = OV_S32((lcos * mtx[1] + lsin * mtx[3]) >> 12);
    r2 = OV_S32((lcos * mtx[2] - lsin * mtx[0]) >> 12);
    r3 = OV_S32((lcos * mtx[3] - lsin * mtx[1]) >> 12);
    mtx[0] = r0;
    mtx[1] = r1;
    mtx[2] = r2;
    mtx[3] = r3;

    r0 = OV_S32((lcos * mtx[6] + lsin * mtx[8]) >> 12);
    r1 = OV_S32((lcos * mtx[7] + lsin * mtx[9]) >> 12);
    r2 = OV_S32((lcos * mtx[8] - lsin * mtx[6]) >> 12);
    r3 = OV_S32((lcos * mtx[9] - lsin * mtx[7]) >> 12);
    mtx[6] = r0;
    mtx[7] = r1;
    mtx[8] = r2;
    mtx[9] = r3;
}
