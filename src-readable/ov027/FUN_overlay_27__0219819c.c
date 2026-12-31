// FUN_overlay_27__0219819c - readable. matched: src/ov027/FUN_overlay_27__0219819c.c
/* Construct the Armadillo bounce-roll AI state and install its vtable. */
#define OV_SELF_0219819C
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloBounceRollStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloBounceVtable;
    return state;
}
