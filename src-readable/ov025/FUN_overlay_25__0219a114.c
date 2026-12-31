// FUN_overlay_25__0219a114 - readable. matched: src/ov025/FUN_overlay_25__0219a114.c
/* Construct the Frog death AI state and install its vtable. */
#define OV_SELF_0219A114
#include "psz_ov025.h"

void *EnemyOzette_FrogDeathStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogDeathVtable;
    return state;
}
