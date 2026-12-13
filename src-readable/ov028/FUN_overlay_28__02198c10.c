// FUN_overlay_28__02198c10 - readable. matched: src/ov028/FUN_overlay_28__02198c10.c
/* Query the world position of Pobomma's current target handle. */
#define OV_SELF_02198C10
#include "psz_ov028.h"

int EnemyParu_PobommaAiGetTargetPos(EnemyParuPobommaAi *ai, void *out_pos)
{
    return OV028_CALL_GET_ACTOR_POS(ai->target_handle, out_pos);
}
