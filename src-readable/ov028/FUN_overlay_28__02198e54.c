// FUN_overlay_28__02198e54 - readable. matched: src/ov028/FUN_overlay_28__02198e54.c
/* Update Pobomma death state, waiting for death animation, handles, and active bomb to finish. */
#define OV_SELF_02198E54
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_PobommaDeathUpdate(EnemyParuDeathState *state)
{
    EnemyParuPobommaActor *actor = OV_PTR(EnemyParuPobommaActor *, state->actor);
    switch (state->phase) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            ModelPartList_SetPartVisible(actor, 0, 0);
            StageActor_LockFxBit(actor, 1);
            state->phase = 1;
        }
        break;
    case 1:
        if (HandleTable_IsEmpty(actor)) {
            int bomb_active = OV_BOOL_TEST(actor->bomb_phase != 0);
            if (!bomb_active)
                actor->actor_flags |= ENEMY_PARU_FLAG_DEAD_DONE;
        }
        break;
    }
}

#ifdef __cplusplus
}
#endif
