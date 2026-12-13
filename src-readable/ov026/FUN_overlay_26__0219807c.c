// FUN_overlay_26__0219807c - readable. matched: src/ov026/FUN_overlay_26__0219807c.c
/* Construct the Usanny attack AI state and install its vtable. */
#define OV_SELF_0219807C
#include "psz_ov026.h"

void *EnemyRioh_UsannyAttackStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_UsannyAttackVtable;
    return state;
}
