// FUN_overlay_24__0219ace4 - readable. matched: src/ov024/FUN_overlay_24__0219ace4.c
/* Construct the Vulture death-retreat AI state and install its vtable. */
#define OV_SELF_0219ACE4
#include "psz_ov024.h"

void *EnemyGurhacia_VultureRetreatState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_VultureRetreatStateVtable;
    return state;
}
