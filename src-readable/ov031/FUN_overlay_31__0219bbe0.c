// FUN_overlay_31__0219bbe0 - readable. matched: src/ov031/FUN_overlay_31__0219bbe0.c
/* Construct the Mother Core death AI state with its derived dispatch vtable. */
#define OV_SELF_0219BBE0
#include "psz_ov031.h"

void *BossMother_CoreDeathStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreDeathVtable;
    return state;
}
