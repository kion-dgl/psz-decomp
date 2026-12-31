// FUN_overlay_24__02199a08 - readable. matched: src/ov024/FUN_overlay_24__02199a08.c
/* Delete the Lion idle AI state object. */
#define OV_SELF_02199A08
#include "psz_ov024.h"

void *EnemyGurhacia_LionIdleState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
