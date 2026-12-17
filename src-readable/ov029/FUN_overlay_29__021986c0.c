// FUN_overlay_29__021986c0 - readable. matched: src/ov029/FUN_overlay_29__021986c0.c
/* Update Finjer idle state: wait cooldown then commit next action or reacquire target. */
#define OV_SELF_021986C0
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyArca_FinjerIdleUpdate(EnemyArcaTimedState *state)
{
    void *actor = state->actor;
    int timer_ready = OV_BOOL_TEST(g_EnemyArca_ZeroFx >= state->extra);
    if (timer_ready) {
        EnemyArcaFinjerAi *ai = OV_PTR(EnemyArcaFinjerAi *, state->ai_ctrl);
        if (ActorQuery_IsValidTargetId(ai->target_id) == 1) {
            ai->next_action = state->timer;
            StageStateMachine_QueueDefault(ai);
        } else {
            state->extra = (FieldRand_Mod(41u) + 30u) << 12;
            EnemyArca_FinjerAiAcquireTarget(ai);
        }
    }
    state->extra -= G8EnemyActor_GetSpeed(actor);
}

#ifdef __cplusplus
}
#endif
