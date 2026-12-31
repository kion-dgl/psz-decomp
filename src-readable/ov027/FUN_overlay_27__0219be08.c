// FUN_overlay_27__0219be08 - readable. matched: src/ov027/FUN_overlay_27__0219be08.c
/* Return the Tiger flinch AI controller to default state once the track ends. */
#define OV_SELF_0219BE08
#include "psz_ov027.h"

void EnemyMakara_TigerFlinchUpdate(EnemyMakaraStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
