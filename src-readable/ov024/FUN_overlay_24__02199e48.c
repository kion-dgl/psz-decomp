// FUN_overlay_24__02199e48 - readable. matched: src/ov024/FUN_overlay_24__02199e48.c
/* Delete the Lion roar AI state object. */
#define OV_SELF_02199E48
#include "psz_ov024.h"

void *EnemyGurhacia_LionRoarState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
