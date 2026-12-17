// FUN_overlay_25__0219a150 - readable. matched: src/ov025/FUN_overlay_25__0219a150.c
/* Construct the Frog hop AI state and install its vtable. */
#define OV_SELF_0219A150
#include "psz_ov025.h"

void *EnemyOzette_FrogHopStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogHopVtable;
    return state;
}
