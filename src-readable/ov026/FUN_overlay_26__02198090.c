// FUN_overlay_26__02198090 - readable. matched: src/ov026/FUN_overlay_26__02198090.c
/* Construct the Usanny chase AI state and install its vtable. */
#define OV_SELF_02198090
#include "psz_ov026.h"

void *EnemyRioh_UsannyChaseStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_UsannyChaseVtable;
    return state;
}
