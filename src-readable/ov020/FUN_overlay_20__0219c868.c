// FUN_overlay_20__0219c868 - readable. matched: src/ov020/FUN_overlay_20__0219c868.c
/* Build a turning arc spline across the arena during an aerial flyby pass. */
#define OV_SELF_0219C868
#include "psz_ov020.h"

void BossReyburn_AerialFlybyBuildTurn(void *self) {
    BossReyburnVec3 *p2; BossReyburnVec3 *pos; char *actor;
    BossReyburnVec3 path[6];
    BossReyburnVec3 target;
    BossReyburnVec3 dir;
    BossReyburnVec3 res1, scaled1;
    BossReyburnVec3 res2, scaled2;
    BossReyburnVec3 res3, scaled3;
    int delta, abs1, neg1, abs2, neg2, half_delta, half, side1, side2;
    int scale1, range1, abs_x, px, abs_dx1, dx1;
    int scale2, abs_dx2, dx2;
    int scale3, range3, abs_dx3, dx3;
    unsigned b;

    actor = *OV_PTR(char **, (OV_CPTR(self) + 4));
    pos = (BossReyburnVec3 *)(actor + 56);
    BossReyburn_AerialFlybyGetCenterPos(self, &target);
    delta = target.z - pos->z;
    Fx32_AbsToDst(&abs1, &delta);
    b = (abs1 < g_BossReyburn_FlybyParams[5]);
    if (b) {
        const int *p;
        b = (delta > g_BossReyburn_ZeroFx);
        if (b)
            p = &g_BossReyburn_FlybyParams[5];
        else {
            neg1 = -g_BossReyburn_FlybyParams[5];
            p = &neg1;
        }
        delta = *p;
    } else {
        Fx32_AbsToDst(&abs2, &delta);
        b = (abs2 < g_BossReyburn_FlybyParams[6]);
        if (b) {
            const int *p;
            b = (delta > g_BossReyburn_ZeroFx);
            if (b)
                p = &g_BossReyburn_FlybyParams[6];
            else {
                neg2 = -g_BossReyburn_FlybyParams[6];
                p = &neg2;
            }
            delta = *p;
        }
    }
    path[0] = *pos;
    path[1] = *pos;
    half = 0x800;
    Fx32_MulToDst(&half_delta, &delta, &half);
    path[1].z += half_delta;
    b = (pos->x > g_BossReyburn_ZeroFx);
    if (b) {
        Fx32_AbsToDst(&side1, &delta);
        path[1].x += side1;
    } else {
        Fx32_AbsToDst(&side2, &delta);
        path[1].x -= side2;
    }
    path[2] = *pos; p2 = &path[2];
    path[2].z += delta;
    G10_Vec3Sub(&dir, &target, p2);
    dir.y = g_BossReyburn_ZeroFx;
    G8Vec3_NormalizeInPlace(&dir);

    dx1 = dir.x;
    px = p2->x;
    Fx32_AbsToDst(&abs_x, &px);
    range1 = abs_x - g_BossReyburn_FlybyParams[14];
    Fx32_AbsToDst(&abs_dx1, &dx1);
    Fx32_DivPtr(&scale1, &range1, &abs_dx1);
    VecFx32_Scale(&scaled1, &scale1, &dir);
    G10_Vec3Add(&res1, p2, &scaled1);
    path[3] = res1;
    path[3].y = g_BossReyburn_FlybyParams[11];

    dx2 = dir.x;
    Fx32_AbsToDst(&abs_dx2, &dx2);
    Fx32_DivPtr(&scale2, &g_BossReyburn_FlybyParams[15], &abs_dx2);
    VecFx32_Scale(&scaled2, &scale2, &dir);
    G10_Vec3Add(&res2, &path[3], &scaled2);
    path[4] = res2;

    dx3 = dir.x;
    range3 = g_BossReyburn_FlybyParams[10] - g_BossReyburn_FlybyParams[14];
    Fx32_AbsToDst(&abs_dx3, &dx3);
    Fx32_DivPtr(&scale3, &range3, &abs_dx3);
    VecFx32_Scale(&scaled3, &scale3, &dir);
    G10_Vec3Add(&res3, &path[4], &scaled3);
    path[5] = res3;
    path[5].y = g_BossReyburn_FlybyParams[9];

    BossReyburn_FlightSetSplinePath(actor, path, 6);
}
