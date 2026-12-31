// FUN_overlay_24__02198744 - readable. matched: src/ov024/FUN_overlay_24__02198744.c
/* Delete the Snake death AI state object. */
#define OV_SELF_02198744
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeDeathState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
