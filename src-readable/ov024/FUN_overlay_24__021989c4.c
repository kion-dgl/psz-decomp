// FUN_overlay_24__021989c4 - readable. matched: src/ov024/FUN_overlay_24__021989c4.c
/* Enter Snake burrow state: start underground idle animation and roll burrow timer. */
#define OV_SELF_021989C4
#include "psz_ov024.h"

void EnemyGurhacia_SnakeBurrowState_Enter(EnemyGurhaciaTimerState *state)
{
    unsigned long long rng_next;
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_GURHACIA_FX_ONE, 0);
    OV024_RNG_ADVANCE(rng_next);
    state->value = OV_INT((OV024_RNG_BOUND(rng_next, 21ull) + 60u) << 12);
}
