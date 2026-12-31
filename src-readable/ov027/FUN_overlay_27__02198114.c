// FUN_overlay_27__02198114 - readable. matched: src/ov027/FUN_overlay_27__02198114.c
/* Construct the shared Makara enemy AI state base with default vtable and null links. */
#define OV_SELF_02198114
#include "psz_ov027.h"

void *EnemyMakara_StateBaseCtor(EnemyMakaraStateBase *state)
{
    state->vtable = g_EnemyMakara_StateBaseVtable;
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
