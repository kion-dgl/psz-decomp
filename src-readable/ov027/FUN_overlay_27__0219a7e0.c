// FUN_overlay_27__0219a7e0 - readable. matched: src/ov027/FUN_overlay_27__0219a7e0.c
/* Update the Mole rock-throw attack: transition from windup to throw and track target. */
#define OV_SELF_0219A7E0
#include "psz_ov027.h"

void EnemyMakara_MoleRockUpdate(EnemyMakaraTimedState *state)
{
    void *actor = state->actor;
    EnemyMakaraVec3 target_pos;
    if (state->timer != 1) {
        if (state->phase > 0x1e000) {
            StageEvent_StartTrack(actor, 0, 5, ENEMY_MAKARA_FX_ONE, 0);
            state->timer = 1;
            state->phase = 0;
        }
    } else {
        void *ai = state->ai_ctrl;
        if (state->phase < 0xa000 && EnemyMakara_MoleAiGetTargetPos(ai, &target_pos))
            EnemyMakara_MoleTurnTowardTarget(actor, &target_pos);
        if (StageEvent_IsTrackEmpty(actor, 0))
            StageStateMachine_QueueDefault(state->ai_ctrl);
    }
    state->phase += G8EnemyActor_GetSpeed(actor);
}
