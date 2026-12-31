// FUN_overlay_27__0219bec4 - readable. matched: src/ov027/FUN_overlay_27__0219bec4.c
/* Enter the Tiger idle state: pick random loop count (0..1) and start track 1. */
#define OV_SELF_0219BEC4
#include "psz_ov027.h"

void EnemyMakara_TigerIdleEnter(EnemyMakaraTigerIdleState *state)
{
    void *actor = state->actor;
    state->loop_count = 0;
    state->loop_limit = StageActor_RandRange(actor, 2);
    StageEvent_StartTrack(actor, 0, 1, ENEMY_MAKARA_FX_ONE, 0);
}
