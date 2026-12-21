// FUN_overlay_24__0219aad0 - readable. matched: src/ov024/FUN_overlay_24__0219aad0.c
/* Delete the Lizard death AI state object. */
#define OV_SELF_0219AAD0
#include "psz_ov024.h"

void *EnemyGurhacia_LizardDeathState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
