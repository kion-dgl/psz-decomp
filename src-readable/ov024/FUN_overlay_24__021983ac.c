// FUN_overlay_24__021983ac - readable. matched: src/ov024/FUN_overlay_24__021983ac.c
/* Query the Snake's current target velocity delta through the ARM9 actor registry. */
#define OV_SELF_021983AC
#include "psz_ov024.h"

int EnemyGurhacia_SnakeAi_GetTargetVel(EnemyGurhaciaSnakeAi *ai_ctrl, void *out_vel)
{
    return OV024_CALL_GET_ACTOR_VEL(ai_ctrl->target_id, out_vel);
}
