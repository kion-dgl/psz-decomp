// FUN_overlay_24__0219a260 - readable. matched: src/ov024/FUN_overlay_24__0219a260.c
/* Delete the Lizard move AI state object. */
#define OV_SELF_0219A260
#include "psz_ov024.h"

void *EnemyGurhacia_LizardMoveState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
