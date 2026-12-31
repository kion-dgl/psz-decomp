// FUN_overlay_28__0219b800 - readable. matched: src/ov028/FUN_overlay_28__0219b800.c
/* Hide Izmaela and mark death complete once death animation track 0 empties. */
#define OV_SELF_0219B800
#include "psz_ov028.h"

void EnemyParu_IzmaelaDeathUpdate(EnemyParuStateBase *state)
{
    EnemyParuIzmaelaActor *actor = OV_PTR(EnemyParuIzmaelaActor *, state->actor);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        ModelPartList_SetPartVisible(actor, 0, 0);
        StageActor_LockFxBit(actor, 1);
        actor->actor_flags |= ENEMY_PARU_FLAG_DEAD_DONE;
    }
}
