// FUN_overlay_24__0219b78c - readable. matched: src/ov024/FUN_overlay_24__0219b78c.c
/* Construct the Hyena lunge-attack AI state and install its vtable. */
#define OV_SELF_0219B78C
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaLungeState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_HyenaLungeStateVtable;
    return state;
}
