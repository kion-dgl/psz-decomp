// FUN_overlay_24__0219a518 - readable. matched: src/ov024/FUN_overlay_24__0219a518.c
/* Construct the Lizard taunt AI state and install its vtable. */
#define OV_SELF_0219A518
#include "psz_ov024.h"

void *EnemyGurhacia_LizardTauntState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LizardTauntStateVtable;
    return state;
}
