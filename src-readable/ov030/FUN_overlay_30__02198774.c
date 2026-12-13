// FUN_overlay_30__02198774 - readable. matched: src/ov030/FUN_overlay_30__02198774.c
/* Construct the Eulid move AI state. */
#define OV_SELF_02198774
#include "psz_ov030.h"

void *EnemyShrine_EulidMoveStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidMoveStateVtable);
    return state;
}
