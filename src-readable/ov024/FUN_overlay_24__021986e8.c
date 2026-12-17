// FUN_overlay_24__021986e8 - readable. matched: src/ov024/FUN_overlay_24__021986e8.c
/* Hide the Snake mesh once death finishes, then mark the actor dead once handles drain. */
#define OV_SELF_021986E8
#include "psz_ov024.h"

void EnemyGurhacia_SnakeDeathState_Update(EnemyGurhaciaTimerState *state)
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
