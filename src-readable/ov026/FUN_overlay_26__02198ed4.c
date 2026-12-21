// FUN_overlay_26__02198ed4 - readable. matched: src/ov026/FUN_overlay_26__02198ed4.c
/* Construct the Reyhound wait AI state and install its vtable. */
#define OV_SELF_02198ED4
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundWaitStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_ReyhoundWaitVtable;
    return state;
}
