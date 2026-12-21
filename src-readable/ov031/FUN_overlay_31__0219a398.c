// FUN_overlay_31__0219a398 - readable. matched: src/ov031/FUN_overlay_31__0219a398.c
/* Construct the Blade death AI state with its derived dispatch vtable. */
#define OV_SELF_0219A398
#include "psz_ov031.h"

void *BossMother_BladeDeathStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeDeathVtable;
    return state;
}
