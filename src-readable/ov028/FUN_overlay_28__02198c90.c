// FUN_overlay_28__02198c90 - readable. matched: src/ov028/FUN_overlay_28__02198c90.c
/* Enter Pobomma idle state and roll a randomized idle wait duration. */
#define OV_SELF_02198C90
#define OV028_RNG_ARRAY_API
#include "psz_ov028.h"

void EnemyParu_PobommaIdleEnter(EnemyParuPobommaIdleState *state)
{
    unsigned long long rng_next;
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_PARU_FX_ONE, 0);
    rng_next = OV028_RNG_STEP(g_EnemyParu_GlobalRng);
    g_EnemyParu_GlobalRng[0] = rng_next;
    state->wait_limit = (OV028_RNG_SCALE(rng_next, 15ull) + 15) << 12;
    state->elapsed = 0;
}
