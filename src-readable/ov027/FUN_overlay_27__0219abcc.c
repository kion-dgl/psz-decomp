// FUN_overlay_27__0219abcc - readable. matched: src/ov027/FUN_overlay_27__0219abcc.c
/* Construct the Bat spawn AI state and install its vtable. */
#define OV_SELF_0219ABCC
#include "psz_ov027.h"

void *EnemyMakara_BatSpawnStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_BatSpawnVtable;
    return state;
}
