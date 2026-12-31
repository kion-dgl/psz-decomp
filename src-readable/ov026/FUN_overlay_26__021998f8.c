// FUN_overlay_26__021998f8 - readable. matched: src/ov026/FUN_overlay_26__021998f8.c
/* Construct the Hildegigas flinch AI state and install its vtable. */
#define OV_SELF_021998F8
#include "psz_ov026.h"

void *EnemyRioh_HildegigasFlinchStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasFlinchVtable;
    return state;
}
