// FUN_overlay_27__02199e04 - readable. matched: src/ov027/FUN_overlay_27__02199e04.c
/* Construct the Mole idle AI state and install its vtable. */
#define OV_SELF_02199E04
#include "psz_ov027.h"

void *EnemyMakara_MoleIdleStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleIdleVtable;
    return state;
}
