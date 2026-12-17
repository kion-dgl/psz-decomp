// FUN_overlay_27__0219a728 - readable. matched: src/ov027/FUN_overlay_27__0219a728.c
/* Update the Mole death state: hide model and mark dead once rock attack finishes. */
#define OV_SELF_0219A728
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyMakara_MoleDeathUpdate(EnemyMakaraTimedState *state)
{
    EnemyMakaraMoleActor *actor = OV_PTR(EnemyMakaraMoleActor *, state->actor);
    switch (state->phase) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            ModelPartList_SetPartVisible(actor, 0, 0);
            StageActor_LockFxBit(actor, 1);
            state->phase = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(actor) && OV027_IS_ZERO_TEST(actor->proj_active == 1))
            actor->actor_flags |= ENEMY_MAKARA_FLAG_DEAD_DONE;
        break;
    }
}

#ifdef __cplusplus
}
#endif
