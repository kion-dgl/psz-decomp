// FUN_overlay_25__0219a34c - readable. matched: src/ov025/FUN_overlay_25__0219a34c.c
/* Handle Frog hit events by queuing the flinch state when the hit kind is valid. */
#define OV_SELF_0219A34C
#include "psz_ov025.h"

void EnemyOzette_FrogAiOnHit(EnemyOzetteFrogAi *ai_ctrl, unsigned int unused_a,
                             unsigned int unused_b, unsigned int hit_kind)
{
    if (hit_kind != ENEMY_OZETTE_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
}
