// FUN_overlay_28__02199eb4 - readable. matched: src/ov028/FUN_overlay_28__02199eb4.c
/* Update Frunaked death state until animation finishes and all owned handles clear. */
#define OV_SELF_02199EB4
#include "psz_ov028.h"

void EnemyParu_FrunakedDeathUpdate(EnemyParuDeathState *state)
{
    EnemyParuFrunakedActor *actor = OV_PTR(EnemyParuFrunakedActor *, state->actor);
    switch (state->phase) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            ModelPartList_SetPartVisible(actor, 0, 0);
            StageActor_LockFxBit(actor, 1);
            state->phase = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(actor))
            actor->actor_flags |= ENEMY_PARU_FLAG_DEAD_DONE;
        break;
    }
}
