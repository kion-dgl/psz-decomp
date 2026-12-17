// FUN_overlay_27__02198174 - readable. matched: src/ov027/FUN_overlay_27__02198174.c
/* Construct the Armadillo uncurl AI state and install its vtable. */
#define OV_SELF_02198174
#include "psz_ov027.h"

void *EnemyMakara_ArmadilloUncurlStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_ArmadilloUncurlVtable;
    return state;
}
