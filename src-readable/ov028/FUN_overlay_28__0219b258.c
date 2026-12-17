// FUN_overlay_28__0219b258 - readable. matched: src/ov028/FUN_overlay_28__0219b258.c
/* Construct the Izmaela idle AI state. */
#define OV_SELF_0219B258
#include "psz_ov028.h"

void *EnemyParu_IzmaelaIdleStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaIdleVtable;
    return state;
}
