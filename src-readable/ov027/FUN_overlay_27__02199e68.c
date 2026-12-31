// FUN_overlay_27__02199e68 - readable. matched: src/ov027/FUN_overlay_27__02199e68.c
/* Construct the Mole flinch AI state and install its vtable. */
#define OV_SELF_02199E68
#include "psz_ov027.h"

void *EnemyMakara_MoleFlinchStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleFlinchVtable;
    return state;
}
