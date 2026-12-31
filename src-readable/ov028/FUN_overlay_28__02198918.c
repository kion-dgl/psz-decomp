// FUN_overlay_28__02198918 - readable. matched: src/ov028/FUN_overlay_28__02198918.c
/* Construct the Pobomma flinch AI state. */
#define OV_SELF_02198918
#include "psz_ov028.h"

void *EnemyParu_PobommaFlinchStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaFlinchVtable;
    return state;
}
