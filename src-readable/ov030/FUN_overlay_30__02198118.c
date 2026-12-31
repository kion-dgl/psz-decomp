// FUN_overlay_30__02198118 - readable. matched: src/ov030/FUN_overlay_30__02198118.c
/* Update Eulid death state: hide model after death anim and mark dead once handles clear. */
#define OV_SELF_02198118
#include "psz_ov030.h"

void EnemyShrine_EulidDeathUpdate(EnemyShrineDeathState *state)
{
    EnemyShrineActor *actor = state->actor;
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
            actor->flags |= ENEMY_SHRINE_FLAG_DEAD_DONE;
        break;
    }
}
