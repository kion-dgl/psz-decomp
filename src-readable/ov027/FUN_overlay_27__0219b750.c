// FUN_overlay_27__0219b750 - readable. matched: src/ov027/FUN_overlay_27__0219b750.c
/* Construct the Tiger spawn AI state and install its vtable. */
#define OV_SELF_0219B750
#include "psz_ov027.h"

void *EnemyMakara_TigerSpawnStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_TigerSpawnVtable;
    return state;
}
