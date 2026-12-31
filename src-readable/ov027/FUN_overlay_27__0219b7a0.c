// FUN_overlay_27__0219b7a0 - readable. matched: src/ov027/FUN_overlay_27__0219b7a0.c
/* Construct the Tiger lunge-attack AI state and install its vtable. */
#define OV_SELF_0219B7A0
#include "psz_ov027.h"

void *EnemyMakara_TigerLungeStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_TigerLungeVtable;
    return state;
}
