// FUN_overlay_24__021992b0 - readable. matched: src/ov024/FUN_overlay_24__021992b0.c
/* Construct the Lion idle AI state and install its vtable. */
#define OV_SELF_021992B0
#include "psz_ov024.h"

void *EnemyGurhacia_LionIdleState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionIdleStateVtable;
    return state;
}
