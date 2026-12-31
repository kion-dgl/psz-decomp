// FUN_overlay_27__02199e2c - readable. matched: src/ov027/FUN_overlay_27__02199e2c.c
/* Construct the Mole claw-slash AI state and install its vtable. */
#define OV_SELF_02199E2C
#include "psz_ov027.h"

void *EnemyMakara_MoleClawStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleClawVtable;
    return state;
}
