// FUN_overlay_31__0219aad0 - readable. matched: src/ov031/FUN_overlay_31__0219aad0.c
/* Enter Mother Core multi-hit beam state by starting animation track 9. */
#define OV_SELF_0219AAD0
#include "psz_ov031.h"

void BossMother_CoreBeamEnter(BossMotherStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 9, BOSS_MOTHER_FX_ONE, 0);
}
