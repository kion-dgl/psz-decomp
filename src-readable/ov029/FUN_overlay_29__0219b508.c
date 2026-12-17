// FUN_overlay_29__0219b508 - readable. matched: src/ov029/FUN_overlay_29__0219b508.c
/* Update Arkzein death state: hide model and mark dead once death track finishes. */
#define OV_SELF_0219B508
#include "psz_ov029.h"

void EnemyArca_ArkzeinDeathUpdate(EnemyArcaStateBase *state)
{
    EnemyArcaArkzeinActor *actor = OV_PTR(EnemyArcaArkzeinActor *, state->actor);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        ModelPartList_SetPartVisible(actor, 0, 0);
        StageActor_LockFxBit(actor, 1);
        actor->actor_flags |= ENEMY_ARCA_FLAG_DEAD_DONE;
    }
}
