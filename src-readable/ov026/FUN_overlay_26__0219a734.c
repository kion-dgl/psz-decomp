// FUN_overlay_26__0219a734 - readable. matched: src/ov026/FUN_overlay_26__0219a734.c
/* Construct the Stagg idle AI state and install its vtable. */
#define OV_SELF_0219A734
#include "psz_ov026.h"

void *EnemyRioh_StaggIdleStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_StaggIdleVtable;
    return state;
}
