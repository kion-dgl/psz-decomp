// FUN_overlay_30__02198728 - readable. matched: src/ov030/FUN_overlay_30__02198728.c
/* Initialize the base enemy AI state object with its base vtable and null links. */
#define OV_SELF_02198728
#include "psz_ov030.h"

void *EnemyShrine_StateBaseCtor(EnemyShrineStateBase *state)
{
    state->vtable = OV030_PTR_VPTR(g_EnemyShrine_StateBaseVtable);
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
