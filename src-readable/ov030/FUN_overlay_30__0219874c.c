// FUN_overlay_30__0219874c - readable. matched: src/ov030/FUN_overlay_30__0219874c.c
/* Construct the Eulid death AI state. */
#define OV_SELF_0219874C
#include "psz_ov030.h"

void *EnemyShrine_EulidDeathStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidDeathStateVtable);
    return state;
}
