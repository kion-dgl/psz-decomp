// FUN_overlay_26__0219af7c - readable. matched: src/ov026/FUN_overlay_26__0219af7c.c
/* Enter Stagg idle state: reset loop counter, pick random limit, and start animation 1. */
#define OV_SELF_0219AF7C
#include "psz_ov026.h"

void EnemyRioh_StaggIdleEnter(EnemyRiohCountState *state)
{
    void *actor = state->actor;
    state->count = 0;
    state->limit = StageActor_RandRange(actor, 2);
    StageEvent_StartTrack(actor, 0, 1, ENEMY_RIOH_FX_ONE, 0);
}
