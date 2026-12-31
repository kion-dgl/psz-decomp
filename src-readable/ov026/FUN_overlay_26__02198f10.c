// FUN_overlay_26__02198f10 - readable. matched: src/ov026/FUN_overlay_26__02198f10.c
/* Construct the Reyhound death AI state and install its vtable. */
#define OV_SELF_02198F10
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundDeathStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_ReyhoundDeathVtable;
    return state;
}
