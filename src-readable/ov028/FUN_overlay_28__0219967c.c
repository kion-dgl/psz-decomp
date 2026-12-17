// FUN_overlay_28__0219967c - readable. matched: src/ov028/FUN_overlay_28__0219967c.c
/* Construct the Frunaked turn-wait AI state. */
#define OV_SELF_0219967C
#include "psz_ov028.h"

void *EnemyParu_FrunakedTurnWaitStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedTurnWaitVtable;
    return state;
}
