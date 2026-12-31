// FUN_overlay_26__02198ee8 - readable. matched: src/ov026/FUN_overlay_26__02198ee8.c
/* Construct the Reyhound lunge AI state and install its vtable. */
#define OV_SELF_02198EE8
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundLungeStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_ReyhoundLungeVtable;
    return state;
}
