// FUN_overlay_24__0219827c - readable. matched: src/ov024/FUN_overlay_24__0219827c.c
/* Acquire the nearest target and dispatch the Snake's queued action state when idle. */
#define OV_SELF_0219827C
#include "psz_ov024.h"

void EnemyGurhacia_SnakeAi_SelectState(EnemyGurhaciaSnakeAi *ai_ctrl)
{
    int at_default = !(ai_ctrl->cur_state != ai_ctrl->default_state);
    if (OV024_NONZERO(at_default)) {
        if (ai_ctrl->actor)
            ai_ctrl->target_id = EnemyAI_FindNearestTarget(
                ai_ctrl->actor,
                &OV_PTR(EnemyGurhaciaActorCommon *, ai_ctrl->actor)->pos
            );
        switch (ai_ctrl->next_action) {
        case 0:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_approach);
            break;
        case 1:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_burrow);
            break;
        case 2:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_bite);
            break;
        case 3:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_lunge);
            break;
        case 4:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_emerge);
            break;
        case 5:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_submerge);
            break;
        }
    }
}
