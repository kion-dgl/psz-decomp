// FUN_overlay_28__0219b244 - readable. matched: src/ov028/FUN_overlay_28__0219b244.c
/* Construct the Izmaela strafe AI state. */
#define OV_SELF_0219B244
#include "psz_ov028.h"

void *EnemyParu_IzmaelaStrafeStateCtor(EnemyParuStateBase *state)
{
    EnemyParu_StateBaseCtor(state);
    state->vtable = g_EnemyParu_IzmaelaStrafeVtable;
    return state;
}
