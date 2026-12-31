// FUN_overlay_27__021986f0 - readable. matched: src/ov027/FUN_overlay_27__021986f0.c
/* Return the Armadillo spawn AI controller to default state once the track empties. */
#define OV_SELF_021986F0
#include "psz_ov027.h"

void EnemyMakara_ArmadilloSpawnUpdate(EnemyMakaraStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
