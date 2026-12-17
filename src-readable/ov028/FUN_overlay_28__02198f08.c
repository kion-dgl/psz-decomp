// FUN_overlay_28__02198f08 - readable. matched: src/ov028/FUN_overlay_28__02198f08.c
/* Delete the Pobomma melee AI state. */
#define OV_SELF_02198F08
#include "psz_ov028.h"

void *EnemyParu_PobommaMeleeDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
