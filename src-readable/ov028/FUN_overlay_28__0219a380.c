// FUN_overlay_28__0219a380 - readable. matched: src/ov028/FUN_overlay_28__0219a380.c
/* Construct the Bolix flinch AI state. */
#define OV_SELF_0219A380
#include "psz_ov028.h"

void *EnemyParu_BolixFlinchStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_BolixFlinchVtable;
    return state;
}
