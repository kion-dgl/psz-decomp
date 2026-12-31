// FUN_overlay_25__021986b8 - readable. matched: src/ov025/FUN_overlay_25__021986b8.c
/* Construct the Roc death AI state and install its vtable. */
#define OV_SELF_021986B8
#include "psz_ov025.h"

void *EnemyOzette_RocDeathStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_RocDeathVtable;
    return state;
}
