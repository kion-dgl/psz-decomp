// FUN_overlay_30__0219a420 - readable. matched: src/ov030/FUN_overlay_30__0219a420.c
/* Enter Phobos death state: disable both hurtboxes and start death track 4. */
#define OV_SELF_0219A420
#include "psz_ov030.h"

void EnemyShrine_PhobosDeathEnter(EnemyShrineStateBase *state)
{
    EnemyShrineActor *actor = state->actor;
    G9EnemyPart_SetHitFlag(actor, 0, 0);
    G9EnemyPart_SetHitFlag(actor, 1, 0);
    StageEvent_StartTrack(actor, 0, 4, ENEMY_SHRINE_FX_ONE, 0);
}
