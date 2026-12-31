// FUN_overlay_24__0219be58 - readable. matched: src/ov024/FUN_overlay_24__0219be58.c
/* Delete the Hyena flinch AI state object. */
#define OV_SELF_0219BE58
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaFlinchState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
