// FUN_overlay_25__02198224 - readable. matched: src/ov025/FUN_overlay_25__02198224.c
/* Enter the Roc hover state: start idle flight animation, pick random duration, and queue attack next. */
#define OV_SELF_02198224
#include "psz_ov025.h"

void EnemyOzette_RocHoverEnter(EnemyOzetteTimedState *state)
{
    EnemyOzetteRocAi *ai_ctrl = OV_PTR(EnemyOzetteRocAi *, state->ai_ctrl);
    unsigned long long rng_next;

    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_OZETTE_FX_ONE, 0);
    rng_next = g_EnemyOzette_RngState[1] * g_EnemyOzette_RngState[0] + g_EnemyOzette_RngState[2];
    g_EnemyOzette_RngState[0] = rng_next;
    state->timer = (OV_U32(((rng_next >> 32) * 41ull) >> 32) + 30) << 12;
    ai_ctrl->next_action = 2;
}
