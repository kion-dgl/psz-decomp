// FUN_overlay_31__02199bcc - readable. matched: src/ov031/FUN_overlay_31__02199bcc.c
/* Compute the cardinal yaw (0, 90, 180, or 270 deg) facing the Blade's current target. */
#define OV_SELF_02199BCC
#include "psz_ov031.h"

unsigned short BossMother_BladeCalcCardinalYaw(BossMotherBladeActor *blade)
{
    unsigned short heading = blade->yaw;
    BossMotherBladeAi *ai = OV_PTR(BossMotherBladeAi *, blade->ai_ctrl);
    BossMotherVec3 target_pos = g_BossMother_ZeroVec3;
    BossMotherVec3 origin;
    BossMotherVec3 delta;

    if (!G10_ActorGetWorldPos(ai->target_handle, &target_pos))
        return heading;
    origin = blade->pos;
    G10_Vec3Sub(&delta, &target_pos, &origin);
    if (OV031_IS_TRUE(delta.x < delta.z)) {
        if (OV031_IS_TRUE(-delta.x < delta.z))
            return 0;
        return 49152;
    }
    if (OV031_IS_TRUE(-delta.x < delta.z))
        return 16384;
    return 32768;
}
