// FUN_overlay_20__0219c7a4 - readable. matched: src/ov020/FUN_overlay_20__0219c7a4.c
/* Build the opening aerial flyby spline toward the arena pass height. */
#define OV_SELF_0219C7A4
#include "psz_ov020.h"

void BossReyburn_AerialFlybyBuildEntry(int *state_words)
{
    BossReyburnVec3 target_pos;
    BossReyburnVec3 path_pts[4];
    int *owner_actor = OV_PTR(int *, state_words[1]);
    BossReyburnVec3 *actor_pos = OV020_PTR_VEC3(owner_actor + 14);
    int bound_lo;
    int bound_hi;
    int pass_height;

    BossReyburn_AerialFlybyGetCenterPos(state_words, &target_pos);
    path_pts[0] = *actor_pos;
    path_pts[1] = *actor_pos;
    pass_height = OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 11);
    path_pts[1].y = pass_height;
    if (OV020_ENUM_RAW(actor_pos->z > g_BossReyburn_ZeroFx)) {
        OV020_VOL_S32(path_pts[1].z) = OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 12);
        bound_lo = OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 7);
        bound_hi = OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 8);
    } else {
        path_pts[1].z = -OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 12);
        bound_lo = -OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 8);
        bound_hi = -OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 7);
    }
    path_pts[2] = target_pos;
    path_pts[2].y = pass_height;
    path_pts[2].x = OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 14);
    if (OV020_ENUM_RAW(target_pos.z < bound_lo))
        path_pts[2].z = bound_lo;
    else if (OV020_ENUM_RAW(target_pos.z > bound_hi))
        path_pts[2].z = bound_hi;
    path_pts[3] = path_pts[2];
    OV020_VOL_S32(path_pts[3].x) = OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 10);
    path_pts[3].y = OV020_VOL_S32_AT(g_BossReyburn_FlybyParams, 9);
    BossReyburn_FlightSetSplinePath(owner_actor, path_pts, 4);
}
