// FUN_overlay_27__02198100 - readable. matched: src/ov027/FUN_overlay_27__02198100.c
/* Construct the Armadillo spawn AI state and install its vtable. */
#define OV_SELF_02198100
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloSpawnStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloSpawnVtable;
    return state;
}
