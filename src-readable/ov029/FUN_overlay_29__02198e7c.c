// FUN_overlay_29__02198e7c - readable. matched: src/ov029/FUN_overlay_29__02198e7c.c
/* Initialize the shared AI state base vtable and clear actor/controller links. */
#define OV_SELF_02198E7C
#include "psz_ov029.h"

void *EnemyArca_StateBaseCtor(EnemyArcaStateBase *state)
{
    state->vtable = OV029_PTR_VPTR(g_EnemyArca_StateBaseVtable);
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
