// FUN_overlay_28__0219a2b0 - readable. matched: src/ov028/FUN_overlay_28__0219a2b0.c
/* Construct the Bolix idle AI state and clear its four runtime fields. */
#define OV_SELF_0219A2B0
#include "psz_ov028.h"

void *EnemyParu_BolixIdleStateCtor(EnemyParuBolixIdleState *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_BolixIdleVtable;
    state->initialized = 0;
    state->wait_anim = 0;
    state->elapsed = 0;
    state->duration = 0;
    return state;
}
