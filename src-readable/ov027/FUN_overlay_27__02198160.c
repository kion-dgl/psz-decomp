// FUN_overlay_27__02198160 - readable. matched: src/ov027/FUN_overlay_27__02198160.c
/* Construct the Armadillo curl-up AI state and install its vtable. */
#define OV_SELF_02198160
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloCurlUpStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloCurlUpVtable;
    return state;
}
