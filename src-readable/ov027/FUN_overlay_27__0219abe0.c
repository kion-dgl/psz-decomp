// FUN_overlay_27__0219abe0 - readable. matched: src/ov027/FUN_overlay_27__0219abe0.c
/* Construct the Bat swoop-attack AI state and install its vtable. */
#define OV_SELF_0219ABE0
#include "psz_ov027.h"

void *EnemyMakara_BatSwoopStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_BatSwoopVtable;
    return state;
}
