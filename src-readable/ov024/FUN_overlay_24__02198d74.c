// FUN_overlay_24__02198d74 - readable. matched: src/ov024/FUN_overlay_24__02198d74.c
/* Delete the Snake approach AI state object. */
#define OV_SELF_02198D74
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeApproachState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
