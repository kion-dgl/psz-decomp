// FUN_overlay_27__02199e7c - readable. matched: src/ov027/FUN_overlay_27__02199e7c.c
/* Construct the Mole death AI state and install its vtable. */
#define OV_SELF_02199E7C
#include "psz_ov027.h"

void *EnemyMakara_MoleDeathStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleDeathVtable;
    return state;
}
