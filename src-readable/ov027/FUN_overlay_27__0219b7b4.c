// FUN_overlay_27__0219b7b4 - readable. matched: src/ov027/FUN_overlay_27__0219b7b4.c
/* Construct the Tiger flinch AI state and install its vtable. */
#define OV_SELF_0219B7B4
#include "psz_ov027.h"

void *EnemyMakara_TigerFlinchStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_TigerFlinchVtable;
    return state;
}
