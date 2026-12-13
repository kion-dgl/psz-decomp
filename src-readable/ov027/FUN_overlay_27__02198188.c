// FUN_overlay_27__02198188 - readable. matched: src/ov027/FUN_overlay_27__02198188.c
/* Construct the Armadillo roll-charge AI state and install its vtable. */
#define OV_SELF_02198188
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloRollChargeStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloRollVtable;
    return state;
}
