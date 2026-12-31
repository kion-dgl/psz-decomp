// FUN_overlay_24__02198078 - readable. matched: src/ov024/FUN_overlay_24__02198078.c
/* Construct the Snake death AI state and install its vtable. */
#define OV_SELF_02198078
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeDeathState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeDeathStateVtable;
    return state;
}
