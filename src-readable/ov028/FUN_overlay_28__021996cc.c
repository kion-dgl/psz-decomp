// FUN_overlay_28__021996cc - readable. matched: src/ov028/FUN_overlay_28__021996cc.c
/* Construct the Frunaked death AI state. */
#define OV_SELF_021996CC
#include "psz_ov028.h"

void *EnemyParu_FrunakedDeathStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedDeathVtable;
    return state;
}
