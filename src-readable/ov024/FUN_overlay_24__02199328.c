// FUN_overlay_24__02199328 - readable. matched: src/ov024/FUN_overlay_24__02199328.c
/* Construct the Lion roar AI state and install its vtable. */
#define OV_SELF_02199328
#include "psz_ov024.h"

void *EnemyGurhacia_LionRoarState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionRoarStateVtable;
    return state;
}
