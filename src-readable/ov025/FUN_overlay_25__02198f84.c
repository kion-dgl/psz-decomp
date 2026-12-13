// FUN_overlay_25__02198f84 - readable. matched: src/ov025/FUN_overlay_25__02198f84.c
/* Construct the Seal spawn AI state and install its vtable. */
#define OV_SELF_02198F84
#include "psz_ov025.h"

void *EnemyOzette_SealSpawnStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_SealSpawnVtable;
    return state;
}
