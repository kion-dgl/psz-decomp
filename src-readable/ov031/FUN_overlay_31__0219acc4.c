// FUN_overlay_31__0219acc4 - readable. matched: src/ov031/FUN_overlay_31__0219acc4.c
/* Update Mother Core swipe state: queue idle cmd 2 and track 1 when animation ends. */
#define OV_SELF_0219ACC4
#include "psz_ov031.h"

void BossMother_CoreSwipeUpdate(BossMotherStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0) && !BossMother_CoreAiQueueCmd(state->ai_ctrl, 2))
        StageEvent_StartTrack(state->actor, 0, 1, BOSS_MOTHER_FX_ONE, 0);
}
