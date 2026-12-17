// FUN_overlay_28__02199e80 - readable. matched: src/ov028/FUN_overlay_28__02199e80.c
/* Delete the Frunaked flinch AI state. */
#define OV_SELF_02199E80
#include "psz_ov028.h"

void *EnemyParu_FrunakedFlinchDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
