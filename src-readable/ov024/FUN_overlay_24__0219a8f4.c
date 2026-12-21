// FUN_overlay_24__0219a8f4 - readable. matched: src/ov024/FUN_overlay_24__0219a8f4.c
/* Delete the Lizard idle AI state object. */
#define OV_SELF_0219A8F4
#include "psz_ov024.h"

void *EnemyGurhacia_LizardIdleState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
