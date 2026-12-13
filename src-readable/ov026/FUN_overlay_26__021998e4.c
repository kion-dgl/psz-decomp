// FUN_overlay_26__021998e4 - readable. matched: src/ov026/FUN_overlay_26__021998e4.c
/* Construct the Hildegigas punch AI state and install its vtable. */
#define OV_SELF_021998E4
#include "psz_ov026.h"

void *EnemyRioh_HildegigasPunchStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasPunchVtable;
    return state;
}
