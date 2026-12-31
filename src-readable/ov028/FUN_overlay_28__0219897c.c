// FUN_overlay_28__0219897c - readable. matched: src/ov028/FUN_overlay_28__0219897c.c
/* Construct the Pobomma turn-hop AI state. */
#define OV_SELF_0219897C
#include "psz_ov028.h"

void *EnemyParu_PobommaTurnHopStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaTurnHopVtable;
    return state;
}
