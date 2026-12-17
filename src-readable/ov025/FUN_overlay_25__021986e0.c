// FUN_overlay_25__021986e0 - readable. matched: src/ov025/FUN_overlay_25__021986e0.c
/* Construct the Roc circling AI state and install its vtable. */
#define OV_SELF_021986E0
#include "psz_ov025.h"

void *EnemyOzette_RocCircleStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_RocCircleVtable;
    return state;
}
