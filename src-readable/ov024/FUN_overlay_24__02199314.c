// FUN_overlay_24__02199314 - readable. matched: src/ov024/FUN_overlay_24__02199314.c
/* Construct the Lion breath AI state and install its vtable. */
#define OV_SELF_02199314
#include "psz_ov024.h"

void *EnemyGurhacia_LionBreathState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionBreathStateVtable;
    return state;
}
