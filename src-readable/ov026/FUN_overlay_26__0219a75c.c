// FUN_overlay_26__0219a75c - readable. matched: src/ov026/FUN_overlay_26__0219a75c.c
/* Construct the Stagg flinch AI state and install its vtable. */
#define OV_SELF_0219A75C
#include "psz_ov026.h"

void *EnemyRioh_StaggFlinchStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_StaggFlinchVtable;
    return state;
}
