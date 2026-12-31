// FUN_overlay_24__02198674 - readable. matched: src/ov024/FUN_overlay_24__02198674.c
/* Delete the Snake submerge AI state object. */
#define OV_SELF_02198674
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeSubmergeState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
