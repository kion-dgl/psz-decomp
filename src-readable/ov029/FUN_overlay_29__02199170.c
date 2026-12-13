// FUN_overlay_29__02199170 - readable. matched: src/ov029/FUN_overlay_29__02199170.c
/* Fetch the world position of the Finjer AI's current target handle. */
#define OV_SELF_02199170
#include "psz_ov029.h"

int EnemyArca_FinjerAiGetTargetPos(EnemyArcaFinjerAi *ai, EnemyArcaVec3 *out_pos)
{
    return OV029_CALL_GET_ACTOR_POS(ai->target_id, out_pos);
}
