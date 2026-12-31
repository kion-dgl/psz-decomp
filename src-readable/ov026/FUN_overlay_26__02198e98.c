// FUN_overlay_26__02198e98 - readable. matched: src/ov026/FUN_overlay_26__02198e98.c
/* Construct the Reyhound spawn AI state and install its vtable. */
#define OV_SELF_02198E98
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundSpawnStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_ReyhoundSpawnVtable;
    return state;
}
