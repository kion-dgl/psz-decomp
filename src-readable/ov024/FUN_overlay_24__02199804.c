// FUN_overlay_24__02199804 - readable. matched: src/ov024/FUN_overlay_24__02199804.c
/* Query the Lion AI's current target world position through the ARM9 actor registry. */
#define OV_SELF_02199804
#include "psz_ov024.h"

int EnemyGurhacia_LionAi_GetTargetPos(EnemyGurhaciaLionAi *ai_ctrl, void *out_pos)
{
    return OV024_CALL_GET_ACTOR_POS(ai_ctrl->target_id, out_pos);
}
