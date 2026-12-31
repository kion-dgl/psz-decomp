// FUN_overlay_20__0219e154 - readable. matched: src/ov020/FUN_overlay_20__0219e154.c
/* Return the rounded fixed-point squared magnitude of a 3D fixed-point vector. */
#define OV_SELF_0219E154
#include "psz_ov020.h"

int BossReyburn_Vec3MagSqFx(int *v) {
    return (int)(((long long)v[0] * v[0] + 2048) >> 12)
         + (int)(((long long)v[1] * v[1] + 2048) >> 12)
         + (int)(((long long)v[2] * v[2] + 2048) >> 12);
}
