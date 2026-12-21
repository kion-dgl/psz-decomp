// FUN_overlay_24__0219acd0 - readable. matched: src/ov024/FUN_overlay_24__0219acd0.c
/* Construct the Vulture flinch AI state and install its vtable. */
#define OV_SELF_0219ACD0
#include "psz_ov024.h"

void *EnemyGurhacia_VultureFlinchState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_VultureFlinchStateVtable;
    return state;
}
