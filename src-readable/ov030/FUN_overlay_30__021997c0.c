// FUN_overlay_30__021997c0 - readable. matched: src/ov030/FUN_overlay_30__021997c0.c
/* Construct the Phobos approach AI state. */
#define OV_SELF_021997C0
#include "psz_ov030.h"

void *EnemyShrine_PhobosApproachStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosApproachStateVtable);
    return state;
}
