// FUN_overlay_28__0219b1cc - readable. matched: src/ov028/FUN_overlay_28__0219b1cc.c
/* Construct the Izmaela spawn AI state. */
#define OV_SELF_0219B1CC
#include "psz_ov028.h"

void *EnemyParu_IzmaelaSpawnStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaSpawnVtable;
    return state;
}
