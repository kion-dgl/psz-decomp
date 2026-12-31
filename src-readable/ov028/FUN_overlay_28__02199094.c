// FUN_overlay_28__02199094 - readable. matched: src/ov028/FUN_overlay_28__02199094.c
/* Delete the Frunaked idle AI state. */
#define OV_SELF_02199094
#include "psz_ov028.h"

void *EnemyParu_FrunakedIdleDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
