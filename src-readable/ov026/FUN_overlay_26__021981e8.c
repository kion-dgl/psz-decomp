// FUN_overlay_26__021981e8 - readable. matched: src/ov026/FUN_overlay_26__021981e8.c
/* Update the Usanny AI controller: when idle in default state, acquire target and dispatch next action. */
#define OV_SELF_021981E8
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyRioh_UsannyAiUpdate(EnemyRiohUsannyAi *ai_ctrl)
{
    if (OV026_CPP_TRUE(ai_ctrl->current_state == ai_ctrl->default_state)) {
        if (ai_ctrl->actor)
            ai_ctrl->target_handle = EnemyAI_FindNearestTarget(ai_ctrl->actor, &OV_PTR(EnemyRiohBaseActor *, ai_ctrl->actor)->pos);
        switch (ai_ctrl->next_action) {
        case 0:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_idle);
            break;
        case 1:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_attack);
            break;
        case 2:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_chase);
            break;
        case 3:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_wander);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
