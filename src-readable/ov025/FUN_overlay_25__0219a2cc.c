// FUN_overlay_25__0219a2cc - readable. matched: src/ov025/FUN_overlay_25__0219a2cc.c
/* Select the next Frog AI state when idle after refreshing the nearest target handle. */
#define OV_SELF_0219A2CC
#include "psz_ov025.h"

void EnemyOzette_FrogAiUpdate(EnemyOzetteFrogAi *ai_ctrl)
{
    if (OV025_IS_TRUE(ai_ctrl->current_state == ai_ctrl->default_state)) {
        ai_ctrl->target_handle = EnemyAI_FindNearestTarget(ai_ctrl->actor,
            &OV_PTR(EnemyOzetteFrogActor *, ai_ctrl->actor)->pos);
        switch (ai_ctrl->next_action) {
        case 0:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_decide);
            break;
        case 1:
            ai_ctrl->move_count = 0;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_spit);
            break;
        case 2:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_tongue);
            break;
        case 3:
            ai_ctrl->move_count += 1;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_hop);
            break;
        case 4:
            ai_ctrl->move_count++;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_turn);
            break;
        }
    }
}
