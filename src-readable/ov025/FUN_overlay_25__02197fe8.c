// FUN_overlay_25__02197fe8 - readable. matched: src/ov025/FUN_overlay_25__02197fe8.c
/* Advance the Roc death sequence: hide model after animation, then flag completion when handles clear. */
#define OV_SELF_02197FE8
#include "psz_ov025.h"

void EnemyOzette_RocDeathUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteRocActor *actor = OV_PTR(EnemyOzetteRocActor *, state->actor);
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
            actor->actor_flags |= ENEMY_OZETTE_FLAG_DEAD_DONE;
        break;
    }
}
