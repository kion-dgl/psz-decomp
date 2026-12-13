// FUN_overlay_26__021980a4 - readable. matched: src/ov026/FUN_overlay_26__021980a4.c
/* Construct the Usanny wander AI state and install its vtable. */
#define OV_SELF_021980A4
#include "psz_ov026.h"

void *EnemyRioh_UsannyWanderStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_UsannyWanderVtable;
    return state;
}
