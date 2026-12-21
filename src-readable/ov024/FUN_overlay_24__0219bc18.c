// FUN_overlay_24__0219bc18 - readable. matched: src/ov024/FUN_overlay_24__0219bc18.c
/* Delete the Hyena idle AI state object. */
#define OV_SELF_0219BC18
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaIdleState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
