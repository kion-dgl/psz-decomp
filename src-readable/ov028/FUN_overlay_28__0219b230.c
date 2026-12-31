// FUN_overlay_28__0219b230 - readable. matched: src/ov028/FUN_overlay_28__0219b230.c
/* Construct the Izmaela ranged-shot AI state. */
#define OV_SELF_0219B230
#include "psz_ov028.h"

void *EnemyParu_IzmaelaShotStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaShotVtable;
    return state;
}
