// FUN_overlay_28__02199654 - readable. matched: src/ov028/FUN_overlay_28__02199654.c
/* Construct the Frunaked walk AI state. */
#define OV_SELF_02199654
#include "psz_ov028.h"

void *EnemyParu_FrunakedWalkStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedWalkVtable;
    return state;
}
