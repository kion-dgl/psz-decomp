// FUN_overlay_24__0219b7a0 - readable. matched: src/ov024/FUN_overlay_24__0219b7a0.c
/* Construct the Hyena flinch AI state and install its vtable. */
#define OV_SELF_0219B7A0
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaFlinchState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_HyenaFlinchStateVtable;
    return state;
}
