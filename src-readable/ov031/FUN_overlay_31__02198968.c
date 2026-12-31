// FUN_overlay_31__02198968 - readable. matched: src/ov031/FUN_overlay_31__02198968.c
/* Compute the home hover offset position for the Blade orbiting orb. */
#define OV_SELF_02198968
#include "psz_ov031.h"

void BossMother_OrbPartCalcHomePos(int *out_pos, BossMotherOrbPart *orb)
{
    BossMotherVec3 actor_pos;
    int rx, sx, cx, rz, sz, cz, ry, sy, cy, home_y, home_z;

    if (orb->owner_actor) {
        actor_pos = OV_PTR_AT(BossMotherVec3, orb->owner_actor, 56);
        cy = 2458;
        sy = actor_pos.y;
        Fx32_MulToDst(&ry, &sy, &cy);
        home_y = ry - 61440;
        cz = -2458;
        sz = actor_pos.z;
        Fx32_MulToDst(&rz, &sz, &cz);
        home_z = rz + 24576;
        cx = 2458;
        sx = actor_pos.x;
        Fx32_MulToDst(&rx, &sx, &cx);
        out_pos[0] = rx;
        out_pos[1] = home_z;
        out_pos[2] = home_y;
    } else {
        *OV_PTR(BossMotherVec3 *, out_pos) = g_BossMother_ZeroVec3;
    }
}
