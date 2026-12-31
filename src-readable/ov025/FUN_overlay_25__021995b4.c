// FUN_overlay_25__021995b4 - readable. matched: src/ov025/FUN_overlay_25__021995b4.c
/* Advance the Seal death sequence: hide model on animation end, then flag completion when handles clear. */
#define OV_SELF_021995B4
#include "psz_ov025.h"

void EnemyOzette_SealDeathUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteSealActor *actor = OV_PTR(EnemyOzetteSealActor *, state->actor);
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
