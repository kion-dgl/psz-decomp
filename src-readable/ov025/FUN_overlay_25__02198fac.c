// FUN_overlay_25__02198fac - readable. matched: src/ov025/FUN_overlay_25__02198fac.c
/* Construct the Seal chase AI state and install its vtable. */
#define OV_SELF_02198FAC
#include "psz_ov025.h"

void *EnemyOzette_SealChaseStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_SealChaseVtable;
    return state;
}
