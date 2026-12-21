// FUN_overlay_28__0219b208 - readable. matched: src/ov028/FUN_overlay_28__0219b208.c
/* Construct the Izmaela death AI state. */
#define OV_SELF_0219B208
#include "psz_ov028.h"

void *EnemyParu_IzmaelaDeathStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaDeathVtable;
    return state;
}
