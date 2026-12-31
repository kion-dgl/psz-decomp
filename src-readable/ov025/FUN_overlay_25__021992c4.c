// FUN_overlay_25__021992c4 - readable. matched: src/ov025/FUN_overlay_25__021992c4.c
/* Resolve the world position of the Seal AI controller's target handle when valid. */
#define OV_SELF_021992C4
#include "psz_ov025.h"

int EnemyOzette_SealAiGetTargetPos(EnemyOzetteSealAi *ai_ctrl, void *out_pos)
{
    unsigned int handle = OV_U32(ai_ctrl->target_handle);
    if (handle != ENEMY_OZETTE_HANDLE_NONE_U)
        return G10_ActorGetWorldPos(handle, out_pos);
    return 0;
}
