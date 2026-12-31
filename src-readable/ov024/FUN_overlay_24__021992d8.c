// FUN_overlay_24__021992d8 - readable. matched: src/ov024/FUN_overlay_24__021992d8.c
/* Construct the Lion death AI state and install its vtable. */
#define OV_SELF_021992D8
#include "psz_ov024.h"

void *EnemyGurhacia_LionDeathState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionDeathStateVtable;
    return state;
}
