// FUN_overlay_28__02198940 - readable. matched: src/ov028/FUN_overlay_28__02198940.c
/* Construct the Pobomma bomb-throw AI state. */
#define OV_SELF_02198940
#include "psz_ov028.h"

void *EnemyParu_PobommaBombThrowStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaBombThrowVtable;
    return state;
}
