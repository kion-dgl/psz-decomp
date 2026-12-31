// FUN_overlay_30__021989b0 - readable. matched: src/ov030/FUN_overlay_30__021989b0.c
/* Fetch the world position of Eulid's current AI target. */
#define OV_SELF_021989B0
#include "psz_ov030.h"

int EnemyShrine_EulidAiGetTargetPos(EnemyShrineSimpleAi *ai, void *out_pos)
{
    return OV030_CALL_GET_ACTOR_POS(ai->target_id, out_pos);
}
