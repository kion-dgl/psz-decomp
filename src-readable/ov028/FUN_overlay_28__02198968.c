// FUN_overlay_28__02198968 - readable. matched: src/ov028/FUN_overlay_28__02198968.c
/* Construct the Pobomma forward-hop AI state. */
#define OV_SELF_02198968
#include "psz_ov028.h"

void *EnemyParu_PobommaHopFwdStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaHopFwdVtable;
    return state;
}
