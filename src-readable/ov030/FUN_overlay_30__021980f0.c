// FUN_overlay_30__021980f0 - readable. matched: src/ov030/FUN_overlay_30__021980f0.c
/* Enter Eulid death state: disable hurtbox, start death track 7, and reset phase. */
#define OV_SELF_021980F0
#include "psz_ov030.h"

void EnemyShrine_EulidDeathEnter(EnemyShrineDeathState *state)
{
    EnemyShrineActor *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    StageEvent_StartTrack(actor, 0, 7, ENEMY_SHRINE_FX_ONE, 0);
    state->phase = 0;
}
