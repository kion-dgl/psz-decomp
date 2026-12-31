// FUN_overlay_24__02198040 - readable. matched: src/ov024/FUN_overlay_24__02198040.c
/* Construct the Snake idle AI state and install its vtable. */
#define OV_SELF_02198040
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeIdleState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeIdleStateVtable;
    return state;
}
