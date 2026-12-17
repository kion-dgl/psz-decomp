// FUN_overlay_25__02198fe8 - readable. matched: src/ov025/FUN_overlay_25__02198fe8.c
/* Construct the Seal flinch AI state and install its vtable. */
#define OV_SELF_02198FE8
#include "psz_ov025.h"

void *EnemyOzette_SealFlinchStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_SealFlinchVtable;
    return state;
}
