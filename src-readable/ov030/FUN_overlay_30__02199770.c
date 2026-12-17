// FUN_overlay_30__02199770 - readable. matched: src/ov030/FUN_overlay_30__02199770.c
/* Construct the Phobos slash attack AI state. */
#define OV_SELF_02199770
#include "psz_ov030.h"

void *EnemyShrine_PhobosSlashStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosSlashStateVtable);
    return state;
}
