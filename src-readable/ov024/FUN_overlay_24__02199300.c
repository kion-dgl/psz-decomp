// FUN_overlay_24__02199300 - readable. matched: src/ov024/FUN_overlay_24__02199300.c
/* Construct the Lion fireball AI state and install its vtable. */
#define OV_SELF_02199300
#include "psz_ov024.h"

void *EnemyGurhacia_LionFireballState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionFireballStateVtable;
    return state;
}
