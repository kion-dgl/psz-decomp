// FUN_overlay_24__02198464 - readable. matched: src/ov024/FUN_overlay_24__02198464.c
/* Enter Snake bite state: turn toward target, play bite animation, and roll repeat count. */
#define OV_SELF_02198464
#include "psz_ov024.h"

void EnemyGurhacia_SnakeBiteState_Enter(EnemyGurhaciaTimerState *state)
{
    EnemyGurhaciaVec3 target_pos;
    void *actor = state->actor;
    unsigned long long rng_next;
    if (EnemyGurhacia_SnakeAi_GetTargetPos(state->ai_ctrl, &target_pos) == 1)
        EnemyGurhacia_SnakeActor_TurnToward(actor, &target_pos, 2048, 0);
    StageEvent_StartTrack(actor, 0, 6, ENEMY_GURHACIA_FX_ONE, 0);
    OV024_RNG_ADVANCE(rng_next);
    state->value = OV_INT(OV024_RNG_BOUND(rng_next, 3ull) + 1u);
}
