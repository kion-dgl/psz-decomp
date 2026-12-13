// FUN_overlay_28__0219b21c - readable. matched: src/ov028/FUN_overlay_28__0219b21c.c
/* Construct the Izmaela backstep-orb AI state. */
#define OV_SELF_0219B21C
#include "psz_ov028.h"

void *EnemyParu_IzmaelaBackstepStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaBackstepVtable;
    return state;
}
