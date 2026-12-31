// FUN_overlay_28__02199a50 - readable. matched: src/ov028/FUN_overlay_28__02199a50.c
/* Enter Frunaked walk state, starting track 3 and rolling a randomized walk duration. */
#define OV_SELF_02199A50
#define OV028_RNG_ARRAY_API
#include "psz_ov028.h"

void EnemyParu_FrunakedWalkEnter(EnemyParuFrunakedWalkState *state)
{
    unsigned long long rng_next;
    StageEvent_StartTrack(state->actor, 0, 3, ENEMY_PARU_FX_ONE, 10);
    rng_next = OV028_RNG_STEP(g_EnemyParu_GlobalRng);
    g_EnemyParu_GlobalRng[0] = rng_next;
    state->duration = (OV028_RNG_SCALE(rng_next, 60ull) + 60) << 12;
    state->elapsed = 0;
}
