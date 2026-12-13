// FUN_overlay_28__02199054 - readable. matched: src/ov028/FUN_overlay_28__02199054.c
/* Delete the Pobomma forward-hop AI state. */
#define OV_SELF_02199054
#include "psz_ov028.h"

void *EnemyParu_PobommaHopFwdDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
