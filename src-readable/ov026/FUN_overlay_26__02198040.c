// FUN_overlay_26__02198040 - readable. matched: src/ov026/FUN_overlay_26__02198040.c
/* Construct the Usanny idle AI state and install its vtable. */
#define OV_SELF_02198040
#include "psz_ov026.h"

void *EnemyRioh_UsannyIdleStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_UsannyIdleVtable;
    return state;
}
