// FUN_overlay_27__021981b0 - readable. matched: src/ov027/FUN_overlay_27__021981b0.c
/* Construct the Armadillo flinch AI state and install its vtable. */
#define OV_SELF_021981B0
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloFlinchStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloFlinchVtable;
    return state;
}
