// FUN_overlay_26__02198054 - readable. matched: src/ov026/FUN_overlay_26__02198054.c
/* Construct the Usanny flinch AI state and install its vtable. */
#define OV_SELF_02198054
#include "psz_ov026.h"

void *EnemyRioh_UsannyFlinchStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_UsannyFlinchVtable;
    return state;
}
