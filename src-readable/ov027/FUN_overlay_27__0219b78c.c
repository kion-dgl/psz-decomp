// FUN_overlay_27__0219b78c - readable. matched: src/ov027/FUN_overlay_27__0219b78c.c
/* Construct the Tiger idle AI state and install its vtable. */
#define OV_SELF_0219B78C
#include "psz_ov027.h"

void *EnemyMakara_TigerIdleStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_TigerIdleVtable;
    return state;
}
