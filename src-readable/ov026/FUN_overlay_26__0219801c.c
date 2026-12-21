// FUN_overlay_26__0219801c - readable. matched: src/ov026/FUN_overlay_26__0219801c.c
/* Construct the Usanny spawn AI state and install its vtable. */
#define OV_SELF_0219801C
#include "psz_ov026.h"

void *EnemyRioh_UsannySpawnStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_UsannySpawnVtable;
    return state;
}
