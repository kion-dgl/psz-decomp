// FUN_overlay_26__02199948 - readable. matched: src/ov026/FUN_overlay_26__02199948.c
/* Construct the Hildegigas idle AI state and install its vtable. */
#define OV_SELF_02199948
#include "psz_ov026.h"

void *EnemyRioh_HildegigasIdleStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasIdleVtable;
    return state;
}
