// FUN_overlay_31__0219ad6c - readable. matched: src/ov031/FUN_overlay_31__0219ad6c.c
/* Enter Mother Core meteor state by starting animation track 7. */
#define OV_SELF_0219AD6C
#include "psz_ov031.h"

void BossMother_CoreMeteorEnter(BossMotherStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, BOSS_MOTHER_FX_ONE, 0);
}
