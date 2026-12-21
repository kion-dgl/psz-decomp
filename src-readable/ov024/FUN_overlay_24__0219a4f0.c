// FUN_overlay_24__0219a4f0 - readable. matched: src/ov024/FUN_overlay_24__0219a4f0.c
/* Construct the Lizard flinch AI state and install its vtable. */
#define OV_SELF_0219A4F0
#include "psz_ov024.h"

void *EnemyGurhacia_LizardFlinchState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LizardFlinchStateVtable;
    return state;
}
