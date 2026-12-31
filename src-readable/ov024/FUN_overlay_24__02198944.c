// FUN_overlay_24__02198944 - readable. matched: src/ov024/FUN_overlay_24__02198944.c
/* Delete the Snake lunge AI state object. */
#define OV_SELF_02198944
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeLungeState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
