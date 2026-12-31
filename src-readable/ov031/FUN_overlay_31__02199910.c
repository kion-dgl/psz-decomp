// FUN_overlay_31__02199910 - readable. matched: src/ov031/FUN_overlay_31__02199910.c
/* Forward a Trinity formation target position and delay to the Blade's orb controller. */
#define OV_SELF_02199910
#include "psz_ov031.h"

void BossMother_BladeLaunchOrb(BossMotherBladeActor *blade, const void *target_pos, int delay)
{
    OV031_CALL_ORB_LAUNCH(&blade->orb, target_pos, delay);
}
