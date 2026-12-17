// FUN_overlay_24__0219ae18 - readable. matched: src/ov024/FUN_overlay_24__0219ae18.c
/* Select the Vulture's next behavior state: swoop attack if in range, else orbit wander. */
#define OV_SELF_0219AE18
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyGurhacia_VultureAi_SelectState(EnemyGurhaciaVultureAi *ai_ctrl)
{
    EnemyGurhaciaVec3 delta;
    if (OV_BOOL_TEST(ai_ctrl->cur_state == ai_ctrl->default_state)) {
        if (StageActor_GetDeltaToTarget(ai_ctrl->actor, ai_ctrl->target_id, &delta) == 1) {
            if (EnemyGurhacia_VultureAi_CanSwoopTarget(ai_ctrl, &delta) == 1)
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_attack);
            else
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_wander);
        } else {
            EnemyGurhacia_VultureAi_AcquireTarget(ai_ctrl);
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_wander);
        }
    }
}

#ifdef __cplusplus
}
#endif
