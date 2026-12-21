// FUN_overlay_25__0219a3f0 - readable. matched: src/ov025/FUN_overlay_25__0219a3f0.c
/* Resolve the world position of the Frog AI controller's current target handle. */
#define OV_SELF_0219A3F0
#include "psz_ov025.h"

int EnemyOzette_FrogAiGetTargetPos(EnemyOzetteFrogAi *ai_ctrl, void *out_pos)
{
    return OV025_CALL_GET_ACTOR_POS(ai_ctrl->target_handle, out_pos);
}
