// FUN_overlay_24__0219933c - readable. matched: src/ov024/FUN_overlay_24__0219933c.c
/* Construct the Lion rest AI state and install its vtable. */
#define OV_SELF_0219933C
#include "psz_ov024.h"

void *EnemyGurhacia_LionRestState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionRestStateVtable;
    return state;
}
