// FUN_overlay_31__02198700 - readable. matched: src/ov031/FUN_overlay_31__02198700.c
/* Construct a Blade orbiting orb part controller with zeroed default positions. */
#define OV031_ZERO_VEC3_STRUCT
#define OV_SELF_02198700
#include "psz_ov031.h"

void *BossMother_OrbPartCtor(BossMotherOrbPart *orb)
{
    orb->state = 0;
    orb->owner_actor = 0;
    orb->part_index = BOSS_MOTHER_HANDLE_NONE;
    orb->frame_timer = 0;
    orb->move_delay = 0;
    orb->current_pos = g_BossMother_ZeroVec3.value;
    orb->target_pos = g_BossMother_ZeroVec3.value;
    return orb;
}
