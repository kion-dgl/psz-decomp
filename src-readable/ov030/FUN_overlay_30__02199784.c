// FUN_overlay_30__02199784 - readable. matched: src/ov030/FUN_overlay_30__02199784.c
/* Construct the Phobos close bash AI state. */
#define OV_SELF_02199784
#include "psz_ov030.h"

void *EnemyShrine_PhobosBashStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosBashStateVtable);
    return state;
}
