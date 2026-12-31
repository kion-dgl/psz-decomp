// FUN_overlay_28__02199a44 - readable. matched: src/ov028/FUN_overlay_28__02199a44.c
/* Delete the Frunaked spawn AI state. */
#define OV_SELF_02199A44
#include "psz_ov028.h"

void *EnemyParu_FrunakedSpawnDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
