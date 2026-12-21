// FUN_overlay_25__0219a864 - readable. matched: src/ov025/FUN_overlay_25__0219a864.c
/* Update the Frog spit attack: turn toward target until projectile fires, then exit when animation ends. */
#define OV_SELF_0219A864
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_FrogSpitUpdate(EnemyOzetteTargetState *state)
{
    EnemyOzetteFrogActor *actor = OV_PTR(EnemyOzetteFrogActor *, state->actor);
    if (OV025_IS_ZERO_TEST(actor->spit_state))
        EnemyOzette_FrogTurnToward(actor, &state->target_pos, 0x5000, 0);
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}

#ifdef __cplusplus
}
#endif
