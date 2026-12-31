// FUN_overlay_24__0219aa00 - readable. matched: src/ov024/FUN_overlay_24__0219aa00.c
/* Delete the Lizard attack AI state object. */
#define OV_SELF_0219AA00
#include "psz_ov024.h"

void *EnemyGurhacia_LizardAttackState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
