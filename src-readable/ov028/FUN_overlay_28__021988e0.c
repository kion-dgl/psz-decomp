// FUN_overlay_28__021988e0 - readable. matched: src/ov028/FUN_overlay_28__021988e0.c
/* Construct the Pobomma spawn AI state. */
#define OV_SELF_021988E0
#include "psz_ov028.h"

void *EnemyParu_PobommaSpawnStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaSpawnVtable;
    return state;
}
