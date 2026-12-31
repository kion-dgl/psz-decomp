// FUN_overlay_26__0219a138 - readable. matched: src/ov026/FUN_overlay_26__0219a138.c
/* Enter Reyhound wait state: reset loop counter, pick random limit, and start animation 1. */
#define OV_SELF_0219A138
#include "psz_ov026.h"

void EnemyRioh_ReyhoundWaitEnter(EnemyRiohCountState *state)
{
    void *actor = state->actor;
    state->count = 0;
    state->limit = StageActor_RandRange(actor, 2);
    StageEvent_StartTrack(actor, 0, 1, ENEMY_RIOH_FX_ONE, 0);
}
