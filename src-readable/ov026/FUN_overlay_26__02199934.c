// FUN_overlay_26__02199934 - readable. matched: src/ov026/FUN_overlay_26__02199934.c
/* Construct the Hildegigas rush AI state and install its vtable. */
#define OV_SELF_02199934
#include "psz_ov026.h"

void *EnemyRioh_HildegigasRushStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasRushVtable;
    return state;
}
