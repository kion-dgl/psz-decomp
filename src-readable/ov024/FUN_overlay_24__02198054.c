// FUN_overlay_24__02198054 - readable. matched: src/ov024/FUN_overlay_24__02198054.c
/* Construct the shared Gurhacia enemy AI state base object and clear its owner links. */
#define OV_SELF_02198054
#include "psz_ov024.h"

void *EnemyGurhacia_AiStateBase_Ctor(EnemyGurhaciaStateBase *state)
{
    state->vtable = g_EnemyGurhacia_AiStateBaseVtable;
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
