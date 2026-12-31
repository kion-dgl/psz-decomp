// FUN_overlay_28__02198fc8 - readable. matched: src/ov028/FUN_overlay_28__02198fc8.c
/* Rotate Pobomma rapidly toward target after a short delay during turn-hop. */
#define OV_SELF_02198FC8
#include "psz_ov028.h"

void EnemyParu_PobommaTurnHopUpdate(EnemyParuPobommaTurnHopState *state)
{
    void *actor = state->actor;
    if (state->elapsed > 10)
        EnemyParu_PobommaTurnTowardTarget(actor, &state->target_pos, 61440, 0);
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    state->elapsed += G8EnemyActor_GetSpeed(actor);
}
