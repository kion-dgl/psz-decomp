// FUN_overlay_26__02198068 - readable. matched: src/ov026/FUN_overlay_26__02198068.c
/* Construct the Usanny death AI state and install its vtable. */
#define OV_SELF_02198068
#include "psz_ov026.h"

void *EnemyRioh_UsannyDeathStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_UsannyDeathVtable;
    return state;
}
