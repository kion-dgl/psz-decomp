// FUN_overlay_28__02199668 - readable. matched: src/ov028/FUN_overlay_28__02199668.c
/* Construct the Frunaked idle AI state. */
#define OV_SELF_02199668
#include "psz_ov028.h"

void *EnemyParu_FrunakedIdleStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedIdleVtable;
    return state;
}
