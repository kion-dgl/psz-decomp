// FUN_overlay_27__0219ac08 - readable. matched: src/ov027/FUN_overlay_27__0219ac08.c
/* Construct the Bat death AI state and install its vtable. */
#define OV_SELF_0219AC08
#include "psz_ov027.h"

void *EnemyMakara_BatDeathStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_BatDeathVtable;
    return state;
}
