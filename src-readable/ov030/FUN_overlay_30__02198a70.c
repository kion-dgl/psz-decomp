// FUN_overlay_30__02198a70 - readable. matched: src/ov030/FUN_overlay_30__02198a70.c
/* Enter Eulad death state: disable hurtbox, start death track 5, and reset phase. */
#define OV_SELF_02198A70
#include "psz_ov030.h"

void EnemyShrine_EuladDeathEnter(EnemyShrineDeathState *state)
{
    EnemyShrineActor *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 5, ENEMY_SHRINE_FX_ONE, 0);
    state->phase = 0;
}
