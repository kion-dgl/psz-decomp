// FUN_overlay_28__02198f8c - readable. matched: src/ov028/FUN_overlay_28__02198f8c.c
/* Delete the Pobomma bomb-throw AI state. */
#define OV_SELF_02198F8C
#include "psz_ov028.h"

void *EnemyParu_PobommaBombThrowDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
