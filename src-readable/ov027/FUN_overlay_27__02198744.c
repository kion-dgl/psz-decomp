// FUN_overlay_27__02198744 - readable. matched: src/ov027/FUN_overlay_27__02198744.c
/* Update the Armadillo death state: hide model and mark dead once finished. */
#define OV_SELF_02198744
#include "psz_ov027.h"

void EnemyMakara_ArmadilloDeathUpdate(EnemyMakaraStateBase *state)
{
    EnemyMakaraActorBase *actor = OV_PTR(EnemyMakaraActorBase *, state->actor);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        ModelPartList_SetPartVisible(actor, 0, 0);
        StageActor_LockFxBit(actor, 1);
        if (HandleTable_IsEmpty(actor))
            actor->actor_flags |= ENEMY_MAKARA_FLAG_DEAD_DONE;
    }
}
