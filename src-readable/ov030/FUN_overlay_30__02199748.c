// FUN_overlay_30__02199748 - readable. matched: src/ov030/FUN_overlay_30__02199748.c
/* Construct the Phobos spawn AI state. */
#define OV_SELF_02199748
#include "psz_ov030.h"

void *EnemyShrine_PhobosSpawnStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosSpawnStateVtable);
    return state;
}
