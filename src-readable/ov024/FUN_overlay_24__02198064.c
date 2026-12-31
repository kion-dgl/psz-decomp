// FUN_overlay_24__02198064 - readable. matched: src/ov024/FUN_overlay_24__02198064.c
/* Construct the Snake flinch AI state and install its vtable. */
#define OV_SELF_02198064
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeFlinchState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeFlinchStateVtable;
    return state;
}
