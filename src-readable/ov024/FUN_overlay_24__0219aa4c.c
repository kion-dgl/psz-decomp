// FUN_overlay_24__0219aa4c - readable. matched: src/ov024/FUN_overlay_24__0219aa4c.c
/* Enter Lizard death state: disable part hit flag and start death animation. */
#define OV_SELF_0219AA4C
#include "psz_ov024.h"

void EnemyGurhacia_LizardDeathState_Enter(EnemyGurhaciaTimerState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 7, ENEMY_GURHACIA_FX_ONE, 0);
    state->value = 0;
}
