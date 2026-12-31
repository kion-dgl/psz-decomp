// FUN_overlay_31__0219a3e8 - readable. matched: src/ov031/FUN_overlay_31__0219a3e8.c
/* Construct the Blade turn AI state with its derived dispatch vtable. */
#define OV_SELF_0219A3E8
#include "psz_ov031.h"

void *BossMother_BladeTurnStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeTurnVtable;
    return state;
}
