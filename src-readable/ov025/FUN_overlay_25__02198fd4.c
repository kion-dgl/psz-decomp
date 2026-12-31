// FUN_overlay_25__02198fd4 - readable. matched: src/ov025/FUN_overlay_25__02198fd4.c
/* Construct the Seal breath attack AI state and install its vtable. */
#define OV_SELF_02198FD4
#include "psz_ov025.h"

void *EnemyOzette_SealBreathStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_SealBreathVtable;
    return state;
}
