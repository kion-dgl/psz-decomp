// FUN_overlay_30__0219a44c - readable. matched: src/ov030/FUN_overlay_30__0219a44c.c
/* Update Phobos death state: mark actor dead once death track finishes. */
#define OV_SELF_0219A44C
#include "psz_ov030.h"

void EnemyShrine_PhobosDeathUpdate(EnemyShrineStateBase *state)
{
    EnemyShrineActor *actor = state->actor;
    if (StageEvent_IsTrackEmpty(actor, 0))
        actor->flags |= ENEMY_SHRINE_FLAG_DEAD_DONE;
}
