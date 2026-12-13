// FUN_overlay_30__02198788 - readable. matched: src/ov030/FUN_overlay_30__02198788.c
/* Construct the Eulid attack AI state. */
#define OV_SELF_02198788
#include "psz_ov030.h"

void *EnemyShrine_EulidAttackStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_EulidAttackStateVtable);
    return state;
}
