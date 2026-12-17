// FUN_overlay_31__0219bc44 - readable. matched: src/ov031/FUN_overlay_31__0219bc44.c
/* Construct the Mother Core summon AI state with its derived dispatch vtable. */
#define OV_SELF_0219BC44
#include "psz_ov031.h"

void *BossMother_CoreSummonStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreSummonVtable;
    return state;
}
