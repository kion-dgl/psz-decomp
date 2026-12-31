// FUN_overlay_28__02198ec4 - readable. matched: src/ov028/FUN_overlay_28__02198ec4.c
/* Delete the Pobomma death AI state. */
#define OV_SELF_02198EC4
#include "psz_ov028.h"

void *EnemyParu_PobommaDeathDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
