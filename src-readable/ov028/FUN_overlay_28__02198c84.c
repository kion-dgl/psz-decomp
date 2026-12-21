// FUN_overlay_28__02198c84 - readable. matched: src/ov028/FUN_overlay_28__02198c84.c
/* Delete the Pobomma spawn AI state. */
#define OV_SELF_02198C84
#include "psz_ov028.h"

void *EnemyParu_PobommaSpawnDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
