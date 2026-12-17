// FUN_overlay_26__0219a8b4 - readable. matched: src/ov026/FUN_overlay_26__0219a8b4.c
/* Handle Stagg hit event: queue flinch on valid hit and re-acquire target if not yet attacked. */
#define OV_SELF_0219A8B4
#include "psz_ov026.h"

void EnemyRioh_StaggAiOnHit(EnemyRiohStaggAi *ai_ctrl, unsigned int hit_kind, unsigned int hit_flags, unsigned int hit_code)
{
    if (hit_code != ENEMY_RIOH_HANDLE_NONE_U)
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_flinch);
    if (ai_ctrl->attacked_flag == 0)
        EnemyRioh_StaggAiAcquireTarget(ai_ctrl);
}
