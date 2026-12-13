// FUN_overlay_31__0219a374 - readable. matched: src/ov031/FUN_overlay_31__0219a374.c
/* Construct the Blade entry AI state with its derived dispatch vtable. */
#define OV_SELF_0219A374
#include "psz_ov031.h"

void *BossMother_BladeEntryStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeEntryVtable;
    return state;
}
