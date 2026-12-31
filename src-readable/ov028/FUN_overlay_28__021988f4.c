// FUN_overlay_28__021988f4 - readable. matched: src/ov028/FUN_overlay_28__021988f4.c
/* Initialize the shared base fields of an EnemyParu AI state object. */
#define OV_SELF_021988F4
#include "psz_ov028.h"

void *EnemyParu_StateBaseCtor(EnemyParuStateBase *state)
{
    state->vtable = g_EnemyParu_StateBaseVtable;
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
