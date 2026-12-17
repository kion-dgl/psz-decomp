// FUN_overlay_24__0219aca8 - readable. matched: src/ov024/FUN_overlay_24__0219aca8.c
/* Construct the Vulture idle AI state and install its vtable. */
#define OV_SELF_0219ACA8
#include "psz_ov024.h"

void *EnemyGurhacia_VultureIdleState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_VultureIdleStateVtable;
    return state;
}
