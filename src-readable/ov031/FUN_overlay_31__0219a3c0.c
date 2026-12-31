// FUN_overlay_31__0219a3c0 - readable. matched: src/ov031/FUN_overlay_31__0219a3c0.c
/* Construct the Blade idle AI state with its derived dispatch vtable. */
#define OV_SELF_0219A3C0
#include "psz_ov031.h"

void *BossMother_BladeIdleStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeIdleVtable;
    return state;
}
