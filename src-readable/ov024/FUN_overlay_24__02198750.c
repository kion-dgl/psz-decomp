// FUN_overlay_24__02198750 - readable. matched: src/ov024/FUN_overlay_24__02198750.c
/* Enter Snake lunge state: start lunge animation and reset forward lunge speed. */
#define OV_SELF_02198750
#include "psz_ov024.h"

void EnemyGurhacia_SnakeLungeState_Enter(EnemyGurhaciaTimerState *state)
{
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_GURHACIA_FX_ONE, 0);
    state->value = 0;
}
