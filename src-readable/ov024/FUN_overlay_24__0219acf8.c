// FUN_overlay_24__0219acf8 - readable. matched: src/ov024/FUN_overlay_24__0219acf8.c
/* Construct the Vulture wander-orbit AI state and install its vtable. */
#define OV_SELF_0219ACF8
#include "psz_ov024.h"

void *EnemyGurhacia_VultureWanderState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_VultureWanderStateVtable;
    return state;
}
