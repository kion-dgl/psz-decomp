// FUN_overlay_24__0219b764 - readable. matched: src/ov024/FUN_overlay_24__0219b764.c
/* Construct the Hyena strafe AI state and install its vtable. */
#define OV_SELF_0219B764
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaStrafeState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_HyenaStrafeStateVtable;
    return state;
}
