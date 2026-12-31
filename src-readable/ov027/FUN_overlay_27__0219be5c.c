// FUN_overlay_27__0219be5c - readable. matched: src/ov027/FUN_overlay_27__0219be5c.c
/* Update the Tiger death state: hide model on track end and mark dead when handle table empties. */
#define OV_SELF_0219BE5C
#include "psz_ov027.h"

void EnemyMakara_TigerDeathUpdate(EnemyMakaraTimedState *state)
{
    EnemyMakaraActorBase *actor = OV_PTR(EnemyMakaraActorBase *, state->actor);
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
            actor->actor_flags |= ENEMY_MAKARA_FLAG_DEAD_DONE;
        break;
    }
}
