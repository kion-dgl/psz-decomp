// FUN_overlay_25__02198680 - readable. matched: src/ov025/FUN_overlay_25__02198680.c
/* Construct the Roc spawn AI state and install its vtable. */
#define OV_SELF_02198680
#include "psz_ov025.h"

void *EnemyOzette_RocSpawnStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_RocSpawnVtable;
    return state;
}
