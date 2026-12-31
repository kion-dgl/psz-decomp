// FUN_overlay_29__021992d0 - readable. matched: src/ov029/FUN_overlay_29__021992d0.c
/* Exit Korse death state: release the self-destruct blast collider if active. */
#define OV_SELF_021992D0
#include "psz_ov029.h"

void EnemyArca_KorseDeathExit(EnemyArcaTimedState *state)
{
    int invalid_handle = g_EnemyArca_InvalidColliderHandle;
    if (state->timer != invalid_handle) {
        ColliderPool_ReleaseSlot(state->actor, state->timer);
        state->timer = invalid_handle;
    }
}
