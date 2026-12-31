// FUN_overlay_24__02198600 - readable. matched: src/ov024/FUN_overlay_24__02198600.c
/* Delete the Snake bite AI state object. */
#define OV_SELF_02198600
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeBiteState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
