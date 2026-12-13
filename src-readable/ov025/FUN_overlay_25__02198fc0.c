// FUN_overlay_25__02198fc0 - readable. matched: src/ov025/FUN_overlay_25__02198fc0.c
/* Construct the Seal spin-dash AI state and install its vtable. */
#define OV_SELF_02198FC0
#include "psz_ov025.h"

void *EnemyOzette_SealSpinDashStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_SealSpinDashVtable;
    return state;
}
