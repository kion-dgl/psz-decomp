// FUN_overlay_26__0219995c - readable. matched: src/ov026/FUN_overlay_26__0219995c.c
/* Construct the Hildegigas chase AI state and install its vtable. */
#define OV_SELF_0219995C
#include "psz_ov026.h"

void *EnemyRioh_HildegigasChaseStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasChaseVtable;
    return state;
}
