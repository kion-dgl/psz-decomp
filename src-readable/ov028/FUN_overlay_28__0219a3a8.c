// FUN_overlay_28__0219a3a8 - readable. matched: src/ov028/FUN_overlay_28__0219a3a8.c
/* Construct the Bolix charge AI state. */
#define OV_SELF_0219A3A8
#include "psz_ov028.h"

void *EnemyParu_BolixChargeStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_BolixChargeVtable;
    return state;
}
