// FUN_overlay_30__021991c8 - readable. matched: src/ov030/FUN_overlay_30__021991c8.c
/* Construct the Eulad spawn AI state. */
#define OV_SELF_021991C8
#include "psz_ov030.h"

void *EnemyShrine_EuladSpawnStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladSpawnStateVtable);
    return state;
}
