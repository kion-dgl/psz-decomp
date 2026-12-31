// FUN_overlay_24__0219b750 - readable. matched: src/ov024/FUN_overlay_24__0219b750.c
/* Construct the Hyena approach AI state and install its vtable. */
#define OV_SELF_0219B750
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaApproachState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_HyenaApproachStateVtable;
    return state;
}
