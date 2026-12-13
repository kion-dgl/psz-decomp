// FUN_overlay_25__0219a128 - readable. matched: src/ov025/FUN_overlay_25__0219a128.c
/* Construct the Frog spit attack AI state and install its vtable. */
#define OV_SELF_0219A128
#include "psz_ov025.h"

void *EnemyOzette_FrogSpitStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogSpitVtable;
    return state;
}
