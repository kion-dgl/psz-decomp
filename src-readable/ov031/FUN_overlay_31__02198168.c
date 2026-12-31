// FUN_overlay_31__02198168 - readable. matched: src/ov031/FUN_overlay_31__02198168.c
/* Return Mother Core to idle state (cmd 2) and play track 1 when flinch animation finishes. */
#define OV_SELF_02198168
#include "psz_ov031.h"

void BossMother_CoreFlinchUpdate(BossMotherStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0) && !BossMother_CoreAiQueueCmd(state->ai_ctrl, 2))
        StageEvent_StartTrack(state->actor, 0, 1, BOSS_MOTHER_FX_ONE, 0);
}
