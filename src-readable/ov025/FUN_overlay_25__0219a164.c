// FUN_overlay_25__0219a164 - readable. matched: src/ov025/FUN_overlay_25__0219a164.c
/* Construct the Frog turn AI state and install its vtable. */
#define OV_SELF_0219A164
#include "psz_ov025.h"

void *EnemyOzette_FrogTurnStateCtor(EnemyOzetteStateBase *state)
{
    EnemyOzette_StateBaseCtor(state);
    state->vtable = g_EnemyOzette_FrogTurnVtable;
    return state;
}
