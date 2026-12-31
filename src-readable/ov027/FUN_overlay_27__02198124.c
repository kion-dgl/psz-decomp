// FUN_overlay_27__02198124 - readable. matched: src/ov027/FUN_overlay_27__02198124.c
/* Construct the Armadillo death AI state and install its vtable. */
#define OV_SELF_02198124
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloDeathStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloDeathVtable;
    return state;
}
