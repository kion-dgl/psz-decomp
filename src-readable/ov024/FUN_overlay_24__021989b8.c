// FUN_overlay_24__021989b8 - readable. matched: src/ov024/FUN_overlay_24__021989b8.c
/* Delete the Snake emerge AI state object. */
#define OV_SELF_021989B8
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeEmergeState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
