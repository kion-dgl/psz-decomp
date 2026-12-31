// FUN_overlay_24__02198458 - readable. matched: src/ov024/FUN_overlay_24__02198458.c
/* Delete the Snake idle AI state object. */
#define OV_SELF_02198458
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeIdleState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
