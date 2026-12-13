// FUN_overlay_31__0219bc30 - readable. matched: src/ov031/FUN_overlay_31__0219bc30.c
/* Construct the Mother Core rage AI state with its derived dispatch vtable. */
#define OV_SELF_0219BC30
#include "psz_ov031.h"

void *BossMother_CoreRageStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreRageVtable;
    return state;
}
