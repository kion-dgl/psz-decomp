// FUN_overlay_24__0219a504 - readable. matched: src/ov024/FUN_overlay_24__0219a504.c
/* Construct the Lizard death AI state and install its vtable. */
#define OV_SELF_0219A504
#include "psz_ov024.h"

void *EnemyGurhacia_LizardDeathState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LizardDeathStateVtable;
    return state;
}
