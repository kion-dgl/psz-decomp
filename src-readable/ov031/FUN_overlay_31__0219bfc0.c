// FUN_overlay_31__0219bfc0 - readable. matched: src/ov031/FUN_overlay_31__0219bfc0.c
/* Fetch the world position of Mother Core AI's current target player handle. */
#define OV_SELF_0219BFC0
#include "psz_ov031.h"

int BossMother_CoreAiGetTargetPos(BossMotherCoreAi *ai, void *out_pos)
{
    return OV031_CALL_GET_ACTOR_POS(ai->target_handle, out_pos);
}
