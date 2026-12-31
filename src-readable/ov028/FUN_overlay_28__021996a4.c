// FUN_overlay_28__021996a4 - readable. matched: src/ov028/FUN_overlay_28__021996a4.c
/* Construct the Frunaked ranged-breath AI state. */
#define OV_SELF_021996A4
#include "psz_ov028.h"

void *EnemyParu_FrunakedRangedStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedRangedVtable;
    return state;
}
