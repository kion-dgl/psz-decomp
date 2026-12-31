// FUN_overlay_27__0219b778 - readable. matched: src/ov027/FUN_overlay_27__0219b778.c
/* Construct the Tiger strafe AI state and install its vtable. */
#define OV_SELF_0219B778
#include "psz_ov027.h"

void *EnemyMakara_TigerStrafeStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_TigerStrafeVtable;
    return state;
}
