// FUN_overlay_26__021995a4 - readable. matched: src/ov026/FUN_overlay_26__021995a4.c
/* Advance Reyhound death sequence: hide model when animation ends, then mark dead done. */
#define OV_SELF_021995A4
#include "psz_ov026.h"

void EnemyRioh_ReyhoundDeathUpdate(EnemyRiohTimedState *state)
{
    EnemyRiohBaseActor *actor = OV_PTR(EnemyRiohBaseActor *, state->actor);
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
            actor->actor_flags |= ENEMY_RIOH_FLAG_DEAD_DONE;
        break;
    }
}
