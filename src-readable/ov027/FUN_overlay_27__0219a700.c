// FUN_overlay_27__0219a700 - readable. matched: src/ov027/FUN_overlay_27__0219a700.c
/* Enter the Mole death state: disable hit flag, start death track 10, and reset phase. */
#define OV_SELF_0219A700
#include "psz_ov027.h"

void EnemyMakara_MoleDeathEnter(EnemyMakaraTimedState *state)
{
    void *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 10, ENEMY_MAKARA_FX_ONE, 0);
    state->phase = 0;
}
