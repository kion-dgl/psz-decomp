// FUN_overlay_25__0219a0ec - readable. matched: src/ov025/FUN_overlay_25__0219a0ec.c
/* Construct the Frog decision AI state and install its vtable. */
#define OV_SELF_0219A0EC
#include "psz_ov025.h"

void *EnemyOzette_FrogDecideStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogDecideVtable;
    return state;
}
