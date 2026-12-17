// FUN_overlay_31__0219ab60 - readable. matched: src/ov031/FUN_overlay_31__0219ab60.c
/* Enter Mother Core rage state: play transition track 3 and trigger phase-2 rage. */
#define OV_SELF_0219AB60
#include "psz_ov031.h"

void BossMother_CoreRageEnter(BossMotherStateBase *state)
{
    void *core = state->actor;

    StageEvent_StartTrack(core, 0, 3, BOSS_MOTHER_FX_ONE, 0);
    BossMother_CoreTriggerRage(core);
}
