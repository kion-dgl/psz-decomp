// FUN_overlay_30__02199454 - readable. matched: src/ov030/FUN_overlay_30__02199454.c
/* Fetch the world position of Eulad's current AI target. */
#define OV_SELF_02199454
#include "psz_ov030.h"

int EnemyShrine_EuladAiGetTargetPos(EnemyShrineSimpleAi *ai, void *out_pos)
{
    return OV030_CALL_GET_ACTOR_POS(ai->target_id, out_pos);
}
