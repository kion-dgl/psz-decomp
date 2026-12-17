// FUN_overlay_26__02198030 - readable. matched: src/ov026/FUN_overlay_26__02198030.c
/* Construct the shared AI state base with its resident vtable and cleared owner links. */
#define OV_SELF_02198030
#include "psz_ov026.h"

void *EnemyRioh_StateBaseCtor(EnemyRiohStateBase *state)
{
    state->vtable = g_EnemyRioh_StateBaseVtable;
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
