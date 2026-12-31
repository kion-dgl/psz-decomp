// FUN_overlay_28__02199d28 - readable. matched: src/ov028/FUN_overlay_28__02199d28.c
/* Delete the Frunaked ranged-breath AI state. */
#define OV_SELF_02199D28
#include "psz_ov028.h"

void *EnemyParu_FrunakedRangedDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
