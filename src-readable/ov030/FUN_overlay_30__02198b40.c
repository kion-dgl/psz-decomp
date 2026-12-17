// FUN_overlay_30__02198b40 - readable. matched: src/ov030/FUN_overlay_30__02198b40.c
/* Update Eulad idle state: track target and repeat idle cycles before queuing strafe. */
#define OV_SELF_02198B40
#include "psz_ov030.h"

void EnemyShrine_EuladIdleUpdate(EnemyShrineTimedState *state)
{
    EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
    EnemyShrineActor *actor = state->actor;
    EnemyShrineVec3 target_pos;

    if (EnemyShrine_EuladAiGetTargetPos(ai, &target_pos) == 1)
        EnemyShrine_EuladTurnToward(actor, &target_pos, 768u, 0u);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        if (--state->timer == 0) {
            ai->next_action = 1;
            StageStateMachine_QueueDefault(ai);
        } else
            StageEvent_StartTrack(actor, 0, 1, ENEMY_SHRINE_FX_ONE, 0);
    }
}
