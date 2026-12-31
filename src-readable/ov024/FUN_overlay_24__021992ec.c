// FUN_overlay_24__021992ec - readable. matched: src/ov024/FUN_overlay_24__021992ec.c
/* Construct the Lion walk AI state and install its vtable. */
#define OV_SELF_021992EC
#include "psz_ov024.h"

void *EnemyGurhacia_LionWalkState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_LionWalkStateVtable;
    return state;
}
