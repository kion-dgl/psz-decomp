// FUN_overlay_29__02199290 - readable. matched: src/ov029/FUN_overlay_29__02199290.c
/* Update Korse death state: hide model on track end and mark dead once handles clear. */
#define OV_SELF_02199290
#include "psz_ov029.h"

void EnemyArca_KorseDeathUpdate(EnemyArcaStateBase *state)
{
    EnemyArcaKorseActor *actor = OV_PTR(EnemyArcaKorseActor *, state->actor);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        ModelPartList_SetPartVisible(actor, 0, 0);
        StageActor_LockFxBit(actor, 1);
        if (HandleTable_IsEmpty(actor))
            actor->actor_flags |= ENEMY_ARCA_FLAG_DEAD_DONE;
    }
}
