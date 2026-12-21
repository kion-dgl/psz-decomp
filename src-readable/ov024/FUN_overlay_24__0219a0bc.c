// FUN_overlay_24__0219a0bc - readable. matched: src/ov024/FUN_overlay_24__0219a0bc.c
/* Delete the Lion rest AI state object. */
#define OV_SELF_0219A0BC
#include "psz_ov024.h"

void *EnemyGurhacia_LionRestState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
