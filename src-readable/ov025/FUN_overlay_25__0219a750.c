// FUN_overlay_25__0219a750 - readable. matched: src/ov025/FUN_overlay_25__0219a750.c
/* Enter the Frog death state: disable hit flag, start death animation, and reset phase. */
#define OV_SELF_0219A750
#include "psz_ov025.h"

void EnemyOzette_FrogDeathEnter(EnemyOzetteTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 6, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = 0;
}
