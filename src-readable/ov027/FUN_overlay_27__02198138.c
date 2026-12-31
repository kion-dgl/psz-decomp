// FUN_overlay_27__02198138 - readable. matched: src/ov027/FUN_overlay_27__02198138.c
/* Construct the Armadillo idle AI state and install its vtable. */
#define OV_SELF_02198138
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloIdleStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloIdleVtable;
    return state;
}
