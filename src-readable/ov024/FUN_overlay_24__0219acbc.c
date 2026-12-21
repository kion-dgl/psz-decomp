// FUN_overlay_24__0219acbc - readable. matched: src/ov024/FUN_overlay_24__0219acbc.c
/* Construct the Vulture swoop-attack AI state and install its vtable. */
#define OV_SELF_0219ACBC
#include "psz_ov024.h"

void *EnemyGurhacia_VultureAttackState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_VultureAttackStateVtable;
    return state;
}
