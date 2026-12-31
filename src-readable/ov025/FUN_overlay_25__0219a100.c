// FUN_overlay_25__0219a100 - readable. matched: src/ov025/FUN_overlay_25__0219a100.c
/* Construct the Frog flinch AI state and install its vtable. */
#define OV_SELF_0219A100
#include "psz_ov025.h"

void *EnemyOzette_FrogFlinchStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogFlinchVtable;
    return state;
}
