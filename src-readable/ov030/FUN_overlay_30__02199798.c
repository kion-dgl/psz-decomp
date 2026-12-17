// FUN_overlay_30__02199798 - readable. matched: src/ov030/FUN_overlay_30__02199798.c
/* Construct the Phobos boomerang blade-throw AI state. */
#define OV_SELF_02199798
#include "psz_ov030.h"

void *EnemyShrine_PhobosThrowStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosThrowStateVtable);
    return state;
}
