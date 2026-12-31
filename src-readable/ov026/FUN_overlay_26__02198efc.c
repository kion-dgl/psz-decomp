// FUN_overlay_26__02198efc - readable. matched: src/ov026/FUN_overlay_26__02198efc.c
/* Construct the Reyhound flinch AI state and install its vtable. */
#define OV_SELF_02198EFC
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundFlinchStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_ReyhoundFlinchVtable;
    return state;
}
