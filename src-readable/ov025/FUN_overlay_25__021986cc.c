// FUN_overlay_25__021986cc - readable. matched: src/ov025/FUN_overlay_25__021986cc.c
/* Construct the Roc hover AI state and install its vtable. */
#define OV_SELF_021986CC
#include "psz_ov025.h"

void *EnemyOzette_RocHoverStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_RocHoverVtable;
    return state;
}
