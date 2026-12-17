// FUN_overlay_27__0219b334 - readable. matched: src/ov027/FUN_overlay_27__0219b334.c
/* Update the Mole spin-guard state: face target, hold guard stance, then recover. */
#define OV_SELF_0219B334
#include "psz_ov027.h"

void EnemyMakara_MoleGuardUpdate(EnemyMakaraMoleGuardState *state)
{
    void *actor = state->actor;
    EnemyMakaraMoleAi *ai = OV_PTR(EnemyMakaraMoleAi *, state->ai_ctrl);
    EnemyMakaraVec3 target_pos;
    if (state->aligned == 0 && EnemyMakara_MoleAiGetTargetPos(ai, &target_pos))
        state->aligned = EnemyMakara_MoleTurnTowardFixed(actor, &target_pos);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        if (state->phase == 0) {
            state->phase = 1;
            StageEvent_StartTrack(actor, 0, 7, ENEMY_MAKARA_FX_ONE, 0);
        } else {
            ai->ai_flags &= ~2u;
            ai->next_action = 1;
            StageStateMachine_QueueDefault(state->ai_ctrl);
        }
    }
    if (state->phase == 1 && state->timer > 90) {
        state->phase = 2;
        StageEvent_StartTrack(actor, 0, 8, ENEMY_MAKARA_FX_ONE, 0);
    }
    state->timer++;
}
