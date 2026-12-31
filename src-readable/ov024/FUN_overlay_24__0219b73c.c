// FUN_overlay_24__0219b73c - readable. matched: src/ov024/FUN_overlay_24__0219b73c.c
/* Construct the Hyena idle AI state and install its vtable. */
#define OV_SELF_0219B73C
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaIdleState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_HyenaIdleStateVtable;
    return state;
}
