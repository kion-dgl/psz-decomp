// FUN_overlay_28__0219a36c - readable. matched: src/ov028/FUN_overlay_28__0219a36c.c
/* Construct the Bolix melee AI state. */
#define OV_SELF_0219A36C
#include "psz_ov028.h"

void *EnemyParu_BolixMeleeStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_BolixMeleeVtable;
    return state;
}
