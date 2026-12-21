// FUN_overlay_26__02199920 - readable. matched: src/ov026/FUN_overlay_26__02199920.c
/* Construct the Hildegigas leap AI state and install its vtable. */
#define OV_SELF_02199920
#include "psz_ov026.h"

void *EnemyRioh_HildegigasLeapStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_HildegigasLeapVtable;
    return state;
}
