// FUN_overlay_29__0219823c - readable. matched: src/ov029/FUN_overlay_29__0219823c.c
/* Update Finjer death state: hide model on track end and mark dead once handles clear. */
#define OV_SELF_0219823C
#include "psz_ov029.h"

void EnemyArca_FinjerDeathUpdate(EnemyArcaTimedState *state)
{
    EnemyArcaFinjerActor *actor = OV_PTR(EnemyArcaFinjerActor *, state->actor);
    switch (state->timer) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            ModelPartList_SetPartVisible(actor, 0, 0);
            StageActor_LockFxBit(actor, 1);
            state->timer = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(actor))
            actor->actor_flags |= ENEMY_ARCA_FLAG_DEAD_DONE;
        break;
    }
}
