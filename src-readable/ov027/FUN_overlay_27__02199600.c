// FUN_overlay_27__02199600 - readable. matched: src/ov027/FUN_overlay_27__02199600.c
/* Return the Armadillo flinch AI controller to default state once the track empties. */
#define OV_SELF_02199600
#include "psz_ov027.h"

void EnemyMakara_ArmadilloFlinchUpdate(EnemyMakaraStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
