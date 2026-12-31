// FUN_overlay_25__02198814 - readable. matched: src/ov025/FUN_overlay_25__02198814.c
/* Select the next Roc AI state when idle after refreshing the nearest target handle. */
#define OV_SELF_02198814
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_RocAiUpdate(EnemyOzetteRocAi *ai_ctrl)
{
    int is_idle = OV_BOOL_TEST(ai_ctrl->current_state == ai_ctrl->default_state);
    if (is_idle) {
        if (ai_ctrl->actor)
            ai_ctrl->target_handle = EnemyAI_FindNearestTarget(ai_ctrl->actor, &OV_PTR(EnemyOzetteRocActor *, ai_ctrl->actor)->pos);
        switch (ai_ctrl->next_action) {
        case 0:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_hover);
            break;
        case 1:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_circle);
            break;
        case 2:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_attack);
            break;
        }
    }
}

#ifdef __cplusplus
}
#endif
