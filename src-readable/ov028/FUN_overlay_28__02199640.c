// FUN_overlay_28__02199640 - readable. matched: src/ov028/FUN_overlay_28__02199640.c
/* Construct the Frunaked spawn AI state. */
#define OV_SELF_02199640
#include "psz_ov028.h"

void *EnemyParu_FrunakedSpawnStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedSpawnVtable;
    return state;
}
