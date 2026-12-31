// FUN_overlay_31__0219b488 - readable. matched: src/ov031/FUN_overlay_31__0219b488.c
/* Scale a 3D fixed-point vector by a fixed-point scalar with half-LSB rounding. */
#define OV_SELF_0219B488
#include "psz_ov031.h"

void BossMother_Vec3ScaleFx(void *out_vec, int *vec, int *scale_ptr)
{
    int scale = *scale_ptr;
    long long sx = OV_S64(vec[0]) * scale;
    long long sy = OV_S64(vec[1]) * scale;
    long long sz = OV_S64(vec[2]) * scale;

    vec3_set(out_vec, OV_S32((sx + 2048) >> 12), OV_S32((sy + 2048) >> 12), OV_S32((sz + 2048) >> 12));
}
