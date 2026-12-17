// FUN_overlay_24__02199d58 - readable. matched: src/ov024/FUN_overlay_24__02199d58.c
/* Delete the Lion death AI state object. */
#define OV_SELF_02199D58
#include "psz_ov024.h"

void *EnemyGurhacia_LionDeathState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
