// FUN_overlay_25__02199290 - readable. matched: src/ov025/FUN_overlay_25__02199290.c
/* Handle Seal hit events: queue flinch on valid hit kind, reset combo phase, and increment hit counter. */
#define OV_SELF_02199290
#include "psz_ov025.h"

unsigned int EnemyOzette_SealAiOnHit(EnemyOzetteSealAi *ai_ctrl, unsigned int unused_a,
                                     unsigned int unused_b, unsigned int hit_kind)
{
    if (hit_kind != ENEMY_OZETTE_HANDLE_NONE_U) {
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
        ai_ctrl->phase = 1;
    }
    return ++ai_ctrl->hit_count;
}
