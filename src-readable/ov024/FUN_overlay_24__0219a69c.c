// FUN_overlay_24__0219a69c - readable. matched: src/ov024/FUN_overlay_24__0219a69c.c
/* Select the Lizard's next state: spit, bite, chase, or re-acquire target and taunt. */
#define OV_SELF_0219A69C
#include "psz_ov024.h"

void EnemyGurhacia_LizardAi_SelectState(EnemyGurhaciaLizardAi *ai_ctrl)
{
    void *actor = ai_ctrl->actor;
    if (EnemyGurhacia_LizardAi_IsAtDefaultState(ai_ctrl)) {
        int target_id = ai_ctrl->target_id;
        EnemyGurhaciaVec3 delta;
        int dist;
        if (StageActor_GetDeltaToTarget(actor, target_id, &delta) == 1) {
            G10_Vec3Length(&dist, &delta);
            if (EnemyGurhacia_LizardAi_CanSpitTarget(ai_ctrl, &dist) == 1) {
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_attack);
                ai_ctrl->attack_kind = 0;
            } else if (EnemyGurhacia_LizardAi_CanBiteTarget(ai_ctrl, &delta) == 1) {
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_attack);
                if (target_id <= 3)
                    g_EnemyGurhacia_LizardParams[1] = target_id;
                ai_ctrl->attack_kind = 1;
            } else
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_move);
        } else {
            EnemyGurhacia_LizardAi_AcquireTarget(ai_ctrl);
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_taunt);
        }
    }
}
