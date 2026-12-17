// FUN_overlay_26__02198574 - readable. matched: src/ov026/FUN_overlay_26__02198574.c
/* Advance Usanny death sequence: hide model when animation ends, then mark dead done. */
#define OV_SELF_02198574
#include "psz_ov026.h"

void EnemyRioh_UsannyDeathUpdate(EnemyRiohTimedState *state)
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
