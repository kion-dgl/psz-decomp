// FUN_overlay_26__0219990c - readable. matched: src/ov026/FUN_overlay_26__0219990c.c
/* Construct the Hildegigas death AI state and install its vtable. */
#define OV_SELF_0219990C
#include "psz_ov026.h"

void *EnemyRioh_HildegigasDeathStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasDeathVtable;
    return state;
}
