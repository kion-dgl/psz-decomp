// FUN_overlay_24__021980a0 - readable. matched: src/ov024/FUN_overlay_24__021980a0.c
/* Construct the Snake burrow AI state and install its vtable. */
#define OV_SELF_021980A0
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeBurrowState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeBurrowStateVtable;
    return state;
}
