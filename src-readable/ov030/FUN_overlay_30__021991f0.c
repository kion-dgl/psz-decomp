// FUN_overlay_30__021991f0 - readable. matched: src/ov030/FUN_overlay_30__021991f0.c
/* Construct the Eulad death AI state. */
#define OV_SELF_021991F0
#include "psz_ov030.h"

void *EnemyShrine_EuladDeathStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladDeathStateVtable);
    return state;
}
