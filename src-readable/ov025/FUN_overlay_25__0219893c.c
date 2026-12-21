// FUN_overlay_25__0219893c - readable. matched: src/ov025/FUN_overlay_25__0219893c.c
/* Resolve the world position of the Roc AI controller's current target handle. */
#define OV_SELF_0219893C
#include "psz_ov025.h"

int EnemyOzette_RocAiGetTargetPos(EnemyOzetteRocAi *ai_ctrl, void *out_pos)
{
    return OV025_CALL_GET_ACTOR_POS(ai_ctrl->target_handle, out_pos);
}
