// FUN_overlay_27__02199e18 - readable. matched: src/ov027/FUN_overlay_27__02199e18.c
/* Construct the Mole chase AI state and install its vtable. */
#define OV_SELF_02199E18
#include "psz_ov027.h"

void *EnemyMakara_MoleChaseStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleChaseVtable;
    return state;
}
