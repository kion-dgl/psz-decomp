// FUN_overlay_24__0219aa74 - readable. matched: src/ov024/FUN_overlay_24__0219aa74.c
/* Hide the Lizard mesh once death finishes, then mark the actor dead once handles drain. */
#define OV_SELF_0219AA74
#include "psz_ov024.h"

void EnemyGurhacia_LizardDeathState_Update(EnemyGurhaciaTimerState *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    switch (state->value) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            ModelPartList_SetPartVisible(actor, 0, 0);
            StageActor_LockFxBit(actor, 1);
            state->value = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(actor))
            actor->actor_flags |= ENEMY_GURHACIA_FLAG_DEAD_DONE;
        break;
    }
}
