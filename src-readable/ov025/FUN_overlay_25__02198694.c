// FUN_overlay_25__02198694 - readable. matched: src/ov025/FUN_overlay_25__02198694.c
/* Construct the shared Ozette enemy AI state base with its resident vtable and cleared owner links. */
#define OV_SELF_02198694
#include "psz_ov025.h"

void *EnemyOzette_StateBaseCtor(EnemyOzetteStateBase *state)
{
    state->vtable = g_EnemyOzette_StateBaseVtable;
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
