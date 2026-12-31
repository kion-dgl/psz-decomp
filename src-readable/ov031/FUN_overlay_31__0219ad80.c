// FUN_overlay_31__0219ad80 - readable. matched: src/ov031/FUN_overlay_31__0219ad80.c
/* Update Mother Core meteor state: queue swipe cmd 7 and track 1 when animation ends. */
#define OV_SELF_0219AD80
#include "psz_ov031.h"

void BossMother_CoreMeteorUpdate(BossMotherStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0) && !BossMother_CoreAiQueueCmd(state->ai_ctrl, 7))
        StageEvent_StartTrack(state->actor, 0, 1, BOSS_MOTHER_FX_ONE, 0);
}
