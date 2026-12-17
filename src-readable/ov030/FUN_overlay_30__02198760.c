// FUN_overlay_30__02198760 - readable. matched: src/ov030/FUN_overlay_30__02198760.c
/* Construct the Eulid idle AI state. */
#define OV_SELF_02198760
#include "psz_ov030.h"

void *EnemyShrine_EulidIdleStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidIdleStateVtable);
    return state;
}
