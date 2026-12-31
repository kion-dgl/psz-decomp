// FUN_overlay_25__0219a13c - readable. matched: src/ov025/FUN_overlay_25__0219a13c.c
/* Construct the Frog tongue attack AI state and install its vtable. */
#define OV_SELF_0219A13C
#include "psz_ov025.h"

void *EnemyOzette_FrogTongueStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogTongueVtable;
    return state;
}
