// FUN_overlay_24__02199cd8 - readable. matched: src/ov024/FUN_overlay_24__02199cd8.c
/* Enter Lion death state: disable part hit flag and start death animation. */
#define OV_SELF_02199CD8
#include "psz_ov024.h"

void EnemyGurhacia_LionDeathState_Enter(EnemyGurhaciaTimerState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 8, ENEMY_GURHACIA_FX_ONE, 0);
    state->value = 0;
}
