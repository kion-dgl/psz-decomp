// FUN_overlay_26__02199054 - readable. matched: src/ov026/FUN_overlay_26__02199054.c
/* Handle Reyhound hit event by queuing flinch state unless the hit code is invalid. */
#define OV_SELF_02199054
#include "psz_ov026.h"

void EnemyRioh_ReyhoundAiOnHit(EnemyRiohReyhoundAi *ai_ctrl, unsigned int hit_kind, unsigned int hit_flags, unsigned int hit_code)
{
    if (hit_code != ENEMY_RIOH_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
}
