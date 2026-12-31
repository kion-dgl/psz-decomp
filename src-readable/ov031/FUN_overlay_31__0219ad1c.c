// FUN_overlay_31__0219ad1c - readable. matched: src/ov031/FUN_overlay_31__0219ad1c.c
/* Update Mother Core summon state: queue idle cmd 2 and track 0 when animation ends. */
#define OV_SELF_0219AD1C
#include "psz_ov031.h"

void BossMother_CoreSummonUpdate(BossMotherStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0) && !BossMother_CoreAiQueueCmd(state->ai_ctrl, 2))
        StageEvent_StartTrack(state->actor, 0, 0, BOSS_MOTHER_FX_ONE, 0);
}
