// FUN_overlay_25__02198f98 - readable. matched: src/ov025/FUN_overlay_25__02198f98.c
/* Construct the Seal idle AI state and install its vtable. */
#define OV_SELF_02198F98
#include "psz_ov025.h"

void *EnemyOzette_SealIdleStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_SealIdleVtable;
    return state;
}
