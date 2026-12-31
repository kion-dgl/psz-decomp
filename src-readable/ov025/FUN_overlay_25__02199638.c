// FUN_overlay_25__02199638 - readable. matched: src/ov025/FUN_overlay_25__02199638.c
/* Update the Seal breath attack: release effect when attack animation ends, then wait through recovery. */
#define OV_SELF_02199638
#include "psz_ov025.h"

void EnemyOzette_SealBreathUpdate(EnemyOzetteTimedState *state)
{
    void *actor = state->actor;
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        if (state->timer == 0) {
            EnemyOzette_SealReleaseAttackFx(actor);
            StageEvent_StartTrack(actor, 0, 1, ENEMY_OZETTE_FX_ONE, 0);
            state->timer = 1;
            state->extra = 0;
        }
    } else if (state->timer == 1 && state->extra > 245760)
        StageStateMachine_QueueDefault(state->ai_ctrl);
    state->extra += G8EnemyActor_GetSpeed(actor);
}
