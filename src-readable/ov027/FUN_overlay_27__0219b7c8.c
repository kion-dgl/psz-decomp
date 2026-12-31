// FUN_overlay_27__0219b7c8 - readable. matched: src/ov027/FUN_overlay_27__0219b7c8.c
/* Construct the Tiger death AI state and install its vtable. */
#define OV_SELF_0219B7C8
#include "psz_ov027.h"

void *EnemyMakara_TigerDeathStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_TigerDeathVtable;
    return state;
}
