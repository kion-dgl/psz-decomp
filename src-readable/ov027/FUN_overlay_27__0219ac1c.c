// FUN_overlay_27__0219ac1c - readable. matched: src/ov027/FUN_overlay_27__0219ac1c.c
/* Construct the Bat hover-strafe AI state and install its vtable. */
#define OV_SELF_0219AC1C
#include "psz_ov027.h"

void *EnemyMakara_BatHoverStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_BatHoverVtable;
    return state;
}
