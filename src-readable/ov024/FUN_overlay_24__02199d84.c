// FUN_overlay_24__02199d84 - readable. matched: src/ov024/FUN_overlay_24__02199d84.c
/* Update Lion roar state: hold windup for 30 frames, trigger roar animation, then exit. */
#define OV_SELF_02199D84
#include "psz_ov024.h"

void EnemyGurhacia_LionRoarState_Update(EnemyGurhaciaTwoStepState *state)
{
    void *actor = state->actor;
    switch (state->phase) {
    case 0:
        state->aux += G8EnemyActor_GetSpeed(actor);
        if (state->aux > 0x1e000) {
            StageEvent_StartTrack(actor, 0, 6, ENEMY_GURHACIA_FX_ONE, 0);
            state->phase = 1;
        }
        break;
    case 1:
        if (StageEvent_IsTrackEmpty(actor, 0))
            StageStateMachine_QueueDefault(state->ai_ctrl);
        break;
    }
}
