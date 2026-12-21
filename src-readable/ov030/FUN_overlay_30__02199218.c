// FUN_overlay_30__02199218 - readable. matched: src/ov030/FUN_overlay_30__02199218.c
/* Construct the Eulad strafe AI state. */
#define OV_SELF_02199218
#include "psz_ov030.h"

void *EnemyShrine_EuladStrafeStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladStrafeStateVtable);
    return state;
}
