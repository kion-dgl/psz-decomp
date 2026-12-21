// FUN_overlay_28__02199690 - readable. matched: src/ov028/FUN_overlay_28__02199690.c
/* Construct the Frunaked charge-attack AI state. */
#define OV_SELF_02199690
#include "psz_ov028.h"

void *EnemyParu_FrunakedChargeStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedChargeVtable;
    return state;
}
