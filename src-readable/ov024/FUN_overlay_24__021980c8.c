// FUN_overlay_24__021980c8 - readable. matched: src/ov024/FUN_overlay_24__021980c8.c
/* Construct the Snake lunge AI state and install its vtable. */
#define OV_SELF_021980C8
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeLungeState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeLungeStateVtable;
    return state;
}
