// FUN_overlay_24__021980f0 - readable. matched: src/ov024/FUN_overlay_24__021980f0.c
/* Construct the Snake submerge AI state and install its vtable. */
#define OV_SELF_021980F0
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeSubmergeState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeSubmergeStateVtable;
    return state;
}
