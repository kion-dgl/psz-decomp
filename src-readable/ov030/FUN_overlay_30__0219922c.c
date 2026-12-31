// FUN_overlay_30__0219922c - readable. matched: src/ov030/FUN_overlay_30__0219922c.c
/* Construct the Eulad attack AI state. */
#define OV_SELF_0219922C
#include "psz_ov030.h"

void *EnemyShrine_EuladAttackStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EuladAttackStateVtable);
    return state;
}
