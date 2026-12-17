// FUN_overlay_28__02198e20 - readable. matched: src/ov028/FUN_overlay_28__02198e20.c
/* Delete the Pobomma flinch AI state. */
#define OV_SELF_02198E20
#include "psz_ov028.h"

void *EnemyParu_PobommaFlinchDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
