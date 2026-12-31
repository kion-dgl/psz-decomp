// FUN_overlay_30__02199204 - readable. matched: src/ov030/FUN_overlay_30__02199204.c
/* Construct the Eulad idle AI state. */
#define OV_SELF_02199204
#include "psz_ov030.h"

void *EnemyShrine_EuladIdleStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladIdleStateVtable);
    return state;
}
