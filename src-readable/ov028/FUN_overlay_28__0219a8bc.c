// FUN_overlay_28__0219a8bc - readable. matched: src/ov028/FUN_overlay_28__0219a8bc.c
/* Update Bolix death state until animation finishes and owned handles clear. */
#define OV_SELF_0219A8BC
#include "psz_ov028.h"

void EnemyParu_BolixDeathUpdate(EnemyParuDeathState *state)
{
    EnemyParuBolixActor *actor = OV_PTR(EnemyParuBolixActor *, state->actor);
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
