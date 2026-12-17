// FUN_overlay_31__02197f94 - readable. matched: src/ov031/FUN_overlay_31__02197f94.c
/* Return Mother Core to idle state (cmd 2) and play track 0 when cast animation finishes. */
#define OV_SELF_02197F94
#include "psz_ov031.h"

void BossMother_CoreCastUpdate(BossMotherStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0) && !BossMother_CoreAiQueueCmd(state->ai_ctrl, 2))
        StageEvent_StartTrack(state->actor, 0, 0, BOSS_MOTHER_FX_ONE, 0);
}
