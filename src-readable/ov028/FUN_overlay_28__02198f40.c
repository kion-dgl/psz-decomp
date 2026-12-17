// FUN_overlay_28__02198f40 - readable. matched: src/ov028/FUN_overlay_28__02198f40.c
/* Track target while winding up Pobomma bomb throw, then return to default state. */
#define OV_SELF_02198F40
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_PobommaBombThrowUpdate(EnemyParuPobommaBombState *state)
{
    EnemyParuPobommaActor *actor = OV_PTR(EnemyParuPobommaActor *, state->actor);
    if (OV028_CPP_IS_ZERO_NZ(actor->bomb_phase))
        EnemyParu_PobommaTurnTowardTarget(actor, &state->target_pos, 0x5000, 0);
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}

#ifdef __cplusplus
}
#endif
