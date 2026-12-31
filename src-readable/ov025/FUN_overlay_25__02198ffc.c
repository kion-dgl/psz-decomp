// FUN_overlay_25__02198ffc - readable. matched: src/ov025/FUN_overlay_25__02198ffc.c
/* Construct the Seal death AI state and install its vtable. */
#define OV_SELF_02198FFC
#include "psz_ov025.h"

void *EnemyOzette_SealDeathStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_SealDeathVtable;
    return state;
}
