// FUN_overlay_28__0219b1f4 - readable. matched: src/ov028/FUN_overlay_28__0219b1f4.c
/* Construct the Izmaela flinch AI state. */
#define OV_SELF_0219B1F4
#include "psz_ov028.h"

void *EnemyParu_IzmaelaFlinchStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaFlinchVtable;
    return state;
}
