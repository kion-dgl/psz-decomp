// FUN_overlay_28__0219b1e0 - readable. matched: src/ov028/FUN_overlay_28__0219b1e0.c
/* Construct the Izmaela approach AI state. */
#define OV_SELF_0219B1E0
#include "psz_ov028.h"

void *EnemyParu_IzmaelaApproachStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaApproachVtable;
    return state;
}
