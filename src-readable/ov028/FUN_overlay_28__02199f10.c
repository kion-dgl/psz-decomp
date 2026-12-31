// FUN_overlay_28__02199f10 - readable. matched: src/ov028/FUN_overlay_28__02199f10.c
/* Delete the Frunaked death AI state. */
#define OV_SELF_02199F10
#include "psz_ov028.h"

void *EnemyParu_FrunakedDeathDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
