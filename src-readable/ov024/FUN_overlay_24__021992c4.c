// FUN_overlay_24__021992c4 - readable. matched: src/ov024/FUN_overlay_24__021992c4.c
/* Construct the Lion flinch AI state and install its vtable. */
#define OV_SELF_021992C4
#include "psz_ov024.h"

void *EnemyGurhacia_LionFlinchState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionFlinchStateVtable;
    return state;
}
