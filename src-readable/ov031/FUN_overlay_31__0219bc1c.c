// FUN_overlay_31__0219bc1c - readable. matched: src/ov031/FUN_overlay_31__0219bc1c.c
/* Construct the Mother Core cast AI state with its derived dispatch vtable. */
#define OV_SELF_0219BC1C
#include "psz_ov031.h"

void *BossMother_CoreCastStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreCastVtable;
    return state;
}
