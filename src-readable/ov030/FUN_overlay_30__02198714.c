// FUN_overlay_30__02198714 - readable. matched: src/ov030/FUN_overlay_30__02198714.c
/* Construct the Eulid spawn AI state. */
#define OV_SELF_02198714
#include "psz_ov030.h"

void *EnemyShrine_EulidSpawnStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidSpawnStateVtable);
    return state;
}
