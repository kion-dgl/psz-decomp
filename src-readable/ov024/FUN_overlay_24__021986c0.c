// FUN_overlay_24__021986c0 - readable. matched: src/ov024/FUN_overlay_24__021986c0.c
/* Enter Snake death state: disable part hit flag and start death animation. */
#define OV_SELF_021986C0
#include "psz_ov024.h"

void EnemyGurhacia_SnakeDeathState_Enter(EnemyGurhaciaTimerState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 9, ENEMY_GURHACIA_FX_ONE, 0);
    state->value = 0;
}
