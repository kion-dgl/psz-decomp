// FUN_overlay_30__02199ab4 - readable. matched: src/ov030/FUN_overlay_30__02199ab4.c
/* Fetch the world position of Phobos's current AI target. */
#define OV_SELF_02199AB4
#include "psz_ov030.h"

int EnemyShrine_PhobosAiGetTargetPos(EnemyShrinePhobosAi *ai, void *out_pos)
{
    return OV030_CALL_GET_ACTOR_POS(ai->target_id, out_pos);
}
