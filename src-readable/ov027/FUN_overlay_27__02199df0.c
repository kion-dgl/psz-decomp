// FUN_overlay_27__02199df0 - readable. matched: src/ov027/FUN_overlay_27__02199df0.c
/* Construct the Mole burrow-spawn AI state and install its vtable. */
#define OV_SELF_02199DF0
#include "psz_ov027.h"

void *EnemyMakara_MoleBurrowStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleBurrowVtable;
    return state;
}
