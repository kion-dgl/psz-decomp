// FUN_overlay_25__0219a778 - readable. matched: src/ov025/FUN_overlay_25__0219a778.c
/* Advance the Frog death sequence: hide model, then flag completion once handles and spit clear. */
#define OV_SELF_0219A778
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_FrogDeathUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteFrogActor *actor = OV_PTR(EnemyOzetteFrogActor *, state->actor);
    switch (state->timer) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            ModelPartList_SetPartVisible(actor, 0, 0);
            StageActor_LockFxBit(actor, 1);
            state->timer = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(actor)) {
            int spit_active = OV_BOOL_TEST(actor->spit_state);
            if (!spit_active)
                actor->actor_flags |= ENEMY_OZETTE_FLAG_DEAD_DONE;
        }
        break;
    }
}

#ifdef __cplusplus
}
#endif
