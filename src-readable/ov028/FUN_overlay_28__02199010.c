// FUN_overlay_28__02199010 - readable. matched: src/ov028/FUN_overlay_28__02199010.c
/* Delete the Pobomma turn-hop AI state. */
#define OV_SELF_02199010
#include "psz_ov028.h"

void *EnemyParu_PobommaTurnHopDeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
