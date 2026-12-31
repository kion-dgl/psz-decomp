// FUN_overlay_31__0219a3d4 - readable. matched: src/ov031/FUN_overlay_31__0219a3d4.c
/* Construct the Blade jump AI state with its derived dispatch vtable. */
#define OV_SELF_0219A3D4
#include "psz_ov031.h"

void *BossMother_BladeJumpStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeJumpVtable;
    return state;
}
