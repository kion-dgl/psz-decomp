// FUN_overlay_31__02199cb0 - readable. matched: src/ov031/FUN_overlay_31__02199cb0.c
/* Return lock-on target position and radius for the Blade (phase-2 override or self). */
#define OV_SELF_02199CB0
#include "psz_ov031.h"

int BossMother_BladeGetLockTarget(BossMotherBladeActor *blade, BossMotherVec3 *out_pos, unsigned int *out_radius)
{
    int is_enraged = OV031_ENUM_BOOL(blade->phase_flags & 1);

    if (is_enraged == 1) {
        *out_pos = g_BossMother_Phase2LockPos;
        *out_radius = OV_U32(g_BossMother_BladeParams[2]);
    } else {
        *out_pos = blade->pos;
        *out_radius = OV_U32(g_BossMother_BladeParams[0]);
    }
    return 1;
}
