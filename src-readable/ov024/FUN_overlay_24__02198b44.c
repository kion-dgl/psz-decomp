// FUN_overlay_24__02198b44 - readable. matched: src/ov024/FUN_overlay_24__02198b44.c
/* Delete the Snake burrow AI state object. */
#define OV_SELF_02198B44
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeBurrowState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
