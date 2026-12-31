// FUN_overlay_28__021996b8 - readable. matched: src/ov028/FUN_overlay_28__021996b8.c
/* Construct the Frunaked flinch AI state. */
#define OV_SELF_021996B8
#include "psz_ov028.h"

void *EnemyParu_FrunakedFlinchStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_FrunakedFlinchVtable;
    return state;
}
