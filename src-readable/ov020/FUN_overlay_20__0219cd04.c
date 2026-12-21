// FUN_overlay_20__0219cd04 - readable. matched: src/ov020/FUN_overlay_20__0219cd04.c
/* Build the two-point landing descent spline from current altitude to ground. */
#define OV_SELF_0219CD04
#include "psz_ov020.h"

void BossReyburn_LandingBuildSpline(BossReyburnLandingState *land_state)
{
    int *owner_actor = land_state->owner;
    BossReyburnVec3 points[2];
    BossReyburnVec3 *dest_pos = &land_state->pos;
    points[0] = *OV020_PTR_VEC3(owner_actor + 14);
    vec3_set(points + 1, land_state->pos.x, dest_pos->y + 20480, dest_pos->z);
    BossReyburn_FlightSetSplinePath(owner_actor, points, 2);
    BossReyburn_FlightSetTargetSpeed(owner_actor, 2048);
    BossReyburn_FlightSetAccel(owner_actor, 20);
    BossReyburn_FlightSetAutoYaw(owner_actor, 1);
    BossReyburn_FlightSetAutoPitch(owner_actor, 1);
    BossReyburn_SetAirborneFlag(owner_actor, 1);
}
