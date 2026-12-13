// FUN_overlay_31__0219acb0 - readable. matched: src/ov031/FUN_overlay_31__0219acb0.c
/* Enter Mother Core phase-2 swipe state by starting animation track 8. */
#define OV_SELF_0219ACB0
#include "psz_ov031.h"

void BossMother_CoreSwipeEnter(BossMotherStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 8, BOSS_MOTHER_FX_ONE, 0);
}
