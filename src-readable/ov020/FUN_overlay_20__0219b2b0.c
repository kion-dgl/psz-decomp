// FUN_overlay_20__0219b2b0 - readable. matched: src/ov020/FUN_overlay_20__0219b2b0.c
/* Construct the swoop-dive spline waypoints mirrored by current Z side. */
#define OV_SELF_0219B2B0
#include "psz_ov020.h"

void BossReyburn_SwoopDiveBuildSpline(int *self)
{
    BossReyburnVec3 first, second, third, path[4];
    int *owner = OV_PTR(int *, self[1]);
    BossReyburnVec3 *position = (BossReyburnVec3 *)(owner + 14);
    int flag;

    self[4] = 0;
    first = OV020_CONST_VEC3(g_BossReyburn_DivePt0);
    second = OV020_CONST_VEC3(g_BossReyburn_DivePt1);
    third = OV020_CONST_VEC3(g_BossReyburn_DivePt2);
    flag = !(position->z >= g_BossReyburn_ZeroFx);
    if (OV020_IS_NONZERO(flag)) {
        first.z = -first.z;
        second.z = -second.z;
        third.z = -third.z;
    }
    second.x = position->x;
    third.x = position->x;
    path[0] = *position;
    G10_Vec3Add(&path[1], position, &first);
    path[2] = second;
    path[3] = third;
    BossReyburn_FlightSetSplinePath(owner, path, 4);
    BossReyburn_FlightSetTargetSpeed(owner, g_BossReyburn_DiveParams[14]);
    BossReyburn_FlightSetAccel(owner, g_BossReyburn_DiveParams[12]);
    BossReyburn_SetAirborneFlag(owner, 1);
}
