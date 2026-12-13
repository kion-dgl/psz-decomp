// FUN_overlay_27__02199e54 - readable. matched: src/ov027/FUN_overlay_27__02199e54.c
/* Construct the Mole spin-guard AI state and install its vtable. */
#define OV_SELF_02199E54
#include "psz_ov027.h"

void *EnemyMakara_MoleGuardStateCtor(EnemyMakaraStateBase *state)
{
    EnemyMakara_StateBaseCtor(state);
    state->vtable = g_EnemyMakara_MoleGuardVtable;
    return state;
}
