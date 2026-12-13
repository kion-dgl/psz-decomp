// FUN_overlay_25__021986a4 - readable. matched: src/ov025/FUN_overlay_25__021986a4.c
/* Construct the Roc flinch AI state and install its vtable. */
#define OV_SELF_021986A4
#include "psz_ov025.h"

void *EnemyOzette_RocFlinchStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_RocFlinchVtable;
    return state;
}
