// FUN_overlay_25__021986f4 - readable. matched: src/ov025/FUN_overlay_25__021986f4.c
/* Construct the Roc attack AI state and install its vtable. */
#define OV_SELF_021986F4
#include "psz_ov025.h"

void *EnemyOzette_RocAttackStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_RocAttackVtable;
    return state;
}
