// FUN_overlay_31__0219ad08 - readable. matched: src/ov031/FUN_overlay_31__0219ad08.c
/* Enter Mother Core summon state by starting animation track 6. */
#define OV_SELF_0219AD08
#include "psz_ov031.h"

void BossMother_CoreSummonEnter(BossMotherStateBase *state)
{
    StageEvent_StartTrack(state->actor, 0, 6, BOSS_MOTHER_FX_ONE, 0);
}
