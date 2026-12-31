// FUN_overlay_26__021982f4 - readable. matched: src/ov026/FUN_overlay_26__021982f4.c
/* Query the world position of the Usanny AI's tracked target handle. */
#define OV_SELF_021982F4
#include "psz_ov026.h"

int EnemyRioh_UsannyAiGetTargetPos(EnemyRiohUsannyAi *ai_ctrl, EnemyRiohVec3 *out_pos)
{
    return OV026_CALL_GET_ACTOR_POS(ai_ctrl->target_handle, out_pos);
}
