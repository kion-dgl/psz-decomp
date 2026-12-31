// FUN_overlay_28__0219892c - readable. matched: src/ov028/FUN_overlay_28__0219892c.c
/* Construct the Pobomma death AI state. */
#define OV_SELF_0219892C
#include "psz_ov028.h"

void *EnemyParu_PobommaDeathStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaDeathVtable;
    return state;
}
