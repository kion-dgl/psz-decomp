// FUN_overlay_24__0219ab10 - readable. matched: src/ov024/FUN_overlay_24__0219ab10.c
/* Delete the Lizard taunt AI state object. */
#define OV_SELF_0219AB10
#include "psz_ov024.h"

void *EnemyGurhacia_LizardTauntState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
