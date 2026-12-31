// FUN_overlay_24__02199ccc - readable. matched: src/ov024/FUN_overlay_24__02199ccc.c
/* Delete the Lion flinch AI state object. */
#define OV_SELF_02199CCC
#include "psz_ov024.h"

void *EnemyGurhacia_LionFlinchState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
