// FUN_overlay_28__02198904 - readable. matched: src/ov028/FUN_overlay_28__02198904.c
/* Construct the Pobomma idle AI state. */
#define OV_SELF_02198904
#include "psz_ov028.h"

void *EnemyParu_PobommaIdleStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaIdleVtable;
    return state;
}
