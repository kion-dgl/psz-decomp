// FUN_overlay_27__0219814c - readable. matched: src/ov027/FUN_overlay_27__0219814c.c
/* Construct the Armadillo wander AI state and install its vtable. */
#define OV_SELF_0219814C
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloWanderStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloWanderVtable;
    return state;
}
