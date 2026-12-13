// FUN_overlay_26__0219a70c - readable. matched: src/ov026/FUN_overlay_26__0219a70c.c
/* Construct the Stagg evade AI state and install its vtable. */
#define OV_SELF_0219A70C
#include "psz_ov026.h"

void *EnemyRioh_StaggEvadeStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_StaggEvadeVtable;
    return state;
}
