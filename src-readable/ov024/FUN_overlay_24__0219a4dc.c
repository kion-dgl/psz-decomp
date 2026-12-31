// FUN_overlay_24__0219a4dc - readable. matched: src/ov024/FUN_overlay_24__0219a4dc.c
/* Construct the Lizard attack AI state and install its vtable. */
#define OV_SELF_0219A4DC
#include "psz_ov024.h"

void *EnemyGurhacia_LizardAttackState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LizardAttackStateVtable;
    return state;
}
