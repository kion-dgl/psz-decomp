// FUN_overlay_26__0219a748 - readable. matched: src/ov026/FUN_overlay_26__0219a748.c
/* Construct the Stagg attack AI state and install its vtable. */
#define OV_SELF_0219A748
#include "psz_ov026.h"

void *EnemyRioh_StaggAttackStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_StaggAttackVtable;
    return state;
}
