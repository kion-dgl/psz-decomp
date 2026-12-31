// FUN_overlay_26__021998d0 - readable. matched: src/ov026/FUN_overlay_26__021998d0.c
/* Construct the Hildegigas spawn AI state and install its vtable. */
#define OV_SELF_021998D0
#include "psz_ov026.h"

void *EnemyRioh_HildegigasSpawnStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasSpawnVtable;
    return state;
}
