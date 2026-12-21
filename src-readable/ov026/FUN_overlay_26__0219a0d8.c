// FUN_overlay_26__0219a0d8 - readable. matched: src/ov026/FUN_overlay_26__0219a0d8.c
/* Enter Hildegigas idle state: reset loop counter, pick random limit, and start animation 1. */
#define OV_SELF_0219A0D8
#include "psz_ov026.h"

void EnemyRioh_HildegigasIdleEnter(EnemyRiohCountState *state)
{
    void *actor = state->actor;
    state->count = 0;
    state->limit = StageActor_RandRange(actor, 2);
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_RIOH_FX_ONE, 0);
}
