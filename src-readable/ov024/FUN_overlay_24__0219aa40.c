// FUN_overlay_24__0219aa40 - readable. matched: src/ov024/FUN_overlay_24__0219aa40.c
/* Delete the Lizard flinch AI state object. */
#define OV_SELF_0219AA40
#include "psz_ov024.h"

void *EnemyGurhacia_LizardFlinchState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
