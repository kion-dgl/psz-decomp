// FUN_overlay_27__0219abf4 - readable. matched: src/ov027/FUN_overlay_27__0219abf4.c
/* Construct the Bat flinch AI state and install its vtable. */
#define OV_SELF_0219ABF4
#include "psz_ov027.h"

void *EnemyMakara_BatFlinchStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_BatFlinchVtable;
    return state;
}
