// FUN_overlay_30__02198738 - readable. matched: src/ov030/FUN_overlay_30__02198738.c
/* Construct the Eulid flinch AI state. */
#define OV_SELF_02198738
#include "psz_ov030.h"

void *EnemyShrine_EulidFlinchStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidFlinchStateVtable);
    return state;
}
