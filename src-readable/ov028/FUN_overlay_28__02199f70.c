// FUN_overlay_28__02199f70 - readable. matched: src/ov028/FUN_overlay_28__02199f70.c
/* Delete the Frunaked turn-wait AI state. */
#define OV_SELF_02199F70
#include "psz_ov028.h"

void *EnemyParu_FrunakedTurnWaitDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
