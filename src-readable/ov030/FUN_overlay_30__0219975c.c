// FUN_overlay_30__0219975c - readable. matched: src/ov030/FUN_overlay_30__0219975c.c
/* Construct the Phobos death AI state. */
#define OV_SELF_0219975C
#include "psz_ov030.h"

void *EnemyShrine_PhobosDeathStateCtor(EnemyShrineStateBase *state)
{
    EnemyShrine_StateBaseCtor(state);
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_PhobosDeathStateVtable);
    return state;
}
