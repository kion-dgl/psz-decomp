// FUN_overlay_24__021980dc - readable. matched: src/ov024/FUN_overlay_24__021980dc.c
/* Construct the Snake emerge AI state and install its vtable. */
#define OV_SELF_021980DC
#include "psz_ov024.h"

void *EnemyGurhacia_SnakeEmergeState_Ctor(EnemyGurhaciaStateBase *state)
{
    EnemyGurhacia_AiStateBase_Ctor(state);
    state->vtable = g_EnemyGurhacia_SnakeEmergeStateVtable;
    return state;
}
