// FUN_overlay_28__0219a394 - readable. matched: src/ov028/FUN_overlay_28__0219a394.c
/* Construct the Bolix death AI state. */
#define OV_SELF_0219A394
#include "psz_ov028.h"

void *EnemyParu_BolixDeathStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_BolixDeathVtable;
    return state;
}
