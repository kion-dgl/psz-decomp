// FUN_overlay_27__0219b764 - readable. matched: src/ov027/FUN_overlay_27__0219b764.c
/* Construct the Tiger prowl AI state and install its vtable. */
#define OV_SELF_0219B764
#include "psz_ov027.h"

void *EnemyMakara_TigerProwlStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_TigerProwlVtable;
    return state;
}
