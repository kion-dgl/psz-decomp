// FUN_overlay_26__02198eac - readable. matched: src/ov026/FUN_overlay_26__02198eac.c
/* Construct the Reyhound strafe AI state and install its vtable. */
#define OV_SELF_02198EAC
#include "psz_ov026.h"

void *EnemyRioh_ReyhoundStrafeStateCtor(EnemyRiohStateBase *state)
{
    EnemyRioh_StateBaseCtor(state);
    state->vtable = g_EnemyRioh_ReyhoundStrafeVtable;
    return state;
}
