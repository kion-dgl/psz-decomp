// FUN_overlay_22__0219a41c - readable. matched: src/ov022/FUN_overlay_22__0219a41c.c
/* Linearly interpolate between two 3D fixed-point vectors using an fx32 weight. */
#define OV_SELF_0219A41C
#include "psz_ov022.h"

int BossMech_Vec3LerpFx(void *out, int *start, int *end, int weight) {
    struct V { int x, y, z; } result, scaled, delta;
    long long x, y, z;
    vec3_set(&delta, end[0] - start[0], end[1] - start[1], end[2] - start[2]);
    x = (long long)delta.x * weight;
    y = (long long)delta.y * weight;
    z = (long long)delta.z * weight;
    vec3_set(&scaled, (int)((x + 2048) >> 12), (int)((y + 2048) >> 12), (int)((z + 2048) >> 12));
    vec3_set(&result, scaled.x + start[0], scaled.y + start[1], scaled.z + start[2]);
    *(struct V *)out = result;
    return 1;
}
