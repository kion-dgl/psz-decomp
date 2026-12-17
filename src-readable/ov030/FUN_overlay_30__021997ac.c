// FUN_overlay_30__021997ac - readable. matched: src/ov030/FUN_overlay_30__021997ac.c
/* Construct the Phobos dash/evade AI state. */
#define OV_SELF_021997AC
#include "psz_ov030.h"

void *EnemyShrine_PhobosDashStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosDashStateVtable);
    return state;
}
