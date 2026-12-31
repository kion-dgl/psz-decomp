// FUN_overlay_26__0219a720 - readable. matched: src/ov026/FUN_overlay_26__0219a720.c
/* Construct the Stagg circle AI state and install its vtable. */
#define OV_SELF_0219A720
#include "psz_ov026.h"

void *EnemyRioh_StaggCircleStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_StaggCircleVtable;
    return state;
}
