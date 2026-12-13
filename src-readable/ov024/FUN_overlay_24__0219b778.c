// FUN_overlay_24__0219b778 - readable. matched: src/ov024/FUN_overlay_24__0219b778.c
/* Construct the Hyena bark AI state and install its vtable. */
#define OV_SELF_0219B778
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaBarkState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_HyenaBarkStateVtable;
    return state;
}
