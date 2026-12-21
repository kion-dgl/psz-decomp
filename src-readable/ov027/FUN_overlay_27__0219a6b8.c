// FUN_overlay_27__0219a6b8 - readable. matched: src/ov027/FUN_overlay_27__0219a6b8.c
/* Return the Mole flinch AI controller to default state once the track empties. */
#define OV_SELF_0219A6B8
#include "psz_ov027.h"

void EnemyMakara_MoleFlinchUpdate(EnemyMakaraStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
