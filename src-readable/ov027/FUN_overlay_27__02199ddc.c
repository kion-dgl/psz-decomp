// FUN_overlay_27__02199ddc - readable. matched: src/ov027/FUN_overlay_27__02199ddc.c
/* Construct the Mole emerge AI state and install its vtable. */
#define OV_SELF_02199DDC
#include "psz_ov027.h"

void *EnemyMakara_MoleEmergeStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleEmergeVtable;
    return state;
}
