// FUN_overlay_28__02198954 - readable. matched: src/ov028/FUN_overlay_28__02198954.c
/* Construct the Pobomma melee AI state. */
#define OV_SELF_02198954
#include "psz_ov028.h"

void *EnemyParu_PobommaMeleeStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_PobommaMeleeVtable;
    return state;
}
