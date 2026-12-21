// FUN_overlay_26__02198ec0 - readable. matched: src/ov026/FUN_overlay_26__02198ec0.c
/* Construct the Reyhound circle AI state and install its vtable. */
#define OV_SELF_02198EC0
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundCircleStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_ReyhoundCircleVtable;
    return state;
}
