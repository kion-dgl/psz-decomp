// FUN_overlay_26__0219a770 - readable. matched: src/ov026/FUN_overlay_26__0219a770.c
/* Construct the Stagg death AI state and install its vtable. */
#define OV_SELF_0219A770
#include "psz_ov026.h"

void *EnemyRioh_StaggDeathStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_StaggDeathVtable;
    return state;
}
