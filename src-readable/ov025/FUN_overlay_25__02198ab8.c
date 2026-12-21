// FUN_overlay_25__02198ab8 - readable. matched: src/ov025/FUN_overlay_25__02198ab8.c
/* Finish the Roc attack state once its animation ends and queue circling next. */
#define OV_SELF_02198AB8
#include "psz_ov025.h"

void EnemyOzette_RocAttackUpdate(EnemyOzetteStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0)) {
        EnemyOzetteRocAi *ai_ctrl = OV_PTR(EnemyOzetteRocAi *, state->ai_ctrl);
        ai_ctrl->next_action = 1;
        StageStateMachine_QueueDefault(ai_ctrl);
    }
}
