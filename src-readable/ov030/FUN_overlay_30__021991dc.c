// FUN_overlay_30__021991dc - readable. matched: src/ov030/FUN_overlay_30__021991dc.c
/* Construct the Eulad flinch AI state. */
#define OV_SELF_021991DC
#include "psz_ov030.h"

void *EnemyShrine_EuladFlinchStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladFlinchStateVtable);
    return state;
}
