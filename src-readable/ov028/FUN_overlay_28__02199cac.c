// FUN_overlay_28__02199cac - readable. matched: src/ov028/FUN_overlay_28__02199cac.c
/* Delete the Frunaked walk AI state. */
#define OV_SELF_02199CAC
#include "psz_ov028.h"

void *EnemyParu_FrunakedWalkDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
