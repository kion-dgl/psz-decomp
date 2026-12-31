// FUN_overlay_24__0219a52c - readable. matched: src/ov024/FUN_overlay_24__0219a52c.c
/* Construct the Lizard move AI state and install its vtable. */
#define OV_SELF_0219A52C
#include "psz_ov024.h"

void *EnemyGurhacia_LizardMoveState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LizardMoveStateVtable;
    return state;
}
