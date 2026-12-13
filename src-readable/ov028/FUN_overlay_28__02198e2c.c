// FUN_overlay_28__02198e2c - readable. matched: src/ov028/FUN_overlay_28__02198e2c.c
/* Enter Pobomma death state, disabling hit part 0 and starting death animation 6. */
#define OV_SELF_02198E2C
#include "psz_ov028.h"

void EnemyParu_PobommaDeathEnter(EnemyParuDeathState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 6, ENEMY_PARU_FX_ONE, 0);
    state->phase = 0;
}
