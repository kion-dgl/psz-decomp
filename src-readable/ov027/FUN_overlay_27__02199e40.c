// FUN_overlay_27__02199e40 - readable. matched: src/ov027/FUN_overlay_27__02199e40.c
/* Construct the Mole rock-throw AI state and install its vtable. */
#define OV_SELF_02199E40
#include "psz_ov027.h"

void *EnemyMakara_MoleRockStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleRockVtable;
    return state;
}
