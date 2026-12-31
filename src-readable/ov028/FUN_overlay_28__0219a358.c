// FUN_overlay_28__0219a358 - readable. matched: src/ov028/FUN_overlay_28__0219a358.c
/* Construct the Bolix uncurl AI state. */
#define OV_SELF_0219A358
#include "psz_ov028.h"

void *EnemyParu_BolixUncurlStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_BolixUncurlVtable;
    return state;
}
