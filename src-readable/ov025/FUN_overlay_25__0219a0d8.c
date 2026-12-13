// FUN_overlay_25__0219a0d8 - readable. matched: src/ov025/FUN_overlay_25__0219a0d8.c
/* Construct the Frog spawn AI state and install its vtable. */
#define OV_SELF_0219A0D8
#include "psz_ov025.h"

void *EnemyOzette_FrogSpawnStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogSpawnVtable;
    return state;
}
