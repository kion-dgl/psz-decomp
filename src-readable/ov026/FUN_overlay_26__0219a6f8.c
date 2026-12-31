// FUN_overlay_26__0219a6f8 - readable. matched: src/ov026/FUN_overlay_26__0219a6f8.c
/* Construct the Stagg spawn AI state and install its vtable. */
#define OV_SELF_0219A6F8
#include "psz_ov026.h"

void *EnemyRioh_StaggSpawnStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_StaggSpawnVtable;
    return state;
}
