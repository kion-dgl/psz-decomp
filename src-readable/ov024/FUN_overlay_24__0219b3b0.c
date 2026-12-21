// FUN_overlay_24__0219b3b0 - readable. matched: src/ov024/FUN_overlay_24__0219b3b0.c
/* Delete the Vulture wander AI state object. */
#define OV_SELF_0219B3B0
#include "psz_ov024.h"

void *EnemyGurhacia_VultureWanderState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
