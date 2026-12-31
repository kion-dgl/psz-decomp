// FUN_overlay_24__0219bef4 - readable. matched: src/ov024/FUN_overlay_24__0219bef4.c
/* Enter Hyena bark state: roll loop target count and start the standing bark animation. */
#define OV_SELF_0219BEF4
#include "psz_ov024.h"

void EnemyGurhacia_HyenaBarkState_Enter(EnemyGurhaciaHyenaBarkState *state)
{
    void *actor = state->actor;
    state->loop_count = 0;
    state->loop_target = OV_U32(StageActor_RandRange(actor, 2));
    StageEvent_StartTrack(actor, 0, 1, ENEMY_GURHACIA_FX_ONE, 0);
}
