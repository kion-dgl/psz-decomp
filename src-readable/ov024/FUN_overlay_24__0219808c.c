// FUN_overlay_24__0219808c - readable. matched: src/ov024/FUN_overlay_24__0219808c.c
/* Construct the Snake approach AI state and install its vtable. */
#define OV_SELF_0219808C
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeApproachState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeApproachStateVtable;
    return state;
}
