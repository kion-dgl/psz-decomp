// FUN_overlay_24__021983a0 - readable. matched: src/ov024/FUN_overlay_24__021983a0.c
/* Query the Snake's current target world position through the ARM9 actor registry. */
#define OV_SELF_021983A0
#include "psz_ov024.h"

int EnemyGurhacia_SnakeAi_GetTargetPos(EnemyGurhaciaSnakeAi *ai_ctrl, void *out_pos)
{
    return OV024_CALL_GET_ACTOR_POS(ai_ctrl->target_id, out_pos);
}
