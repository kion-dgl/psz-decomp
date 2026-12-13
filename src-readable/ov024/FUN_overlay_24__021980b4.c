// FUN_overlay_24__021980b4 - readable. matched: src/ov024/FUN_overlay_24__021980b4.c
/* Construct the Snake bite AI state and install its vtable. */
#define OV_SELF_021980B4
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeBiteState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeBiteStateVtable;
    return state;
}
