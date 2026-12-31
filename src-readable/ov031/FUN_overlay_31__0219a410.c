// FUN_overlay_31__0219a410 - readable. matched: src/ov031/FUN_overlay_31__0219a410.c
/* Construct the Blade flinch AI state with its derived dispatch vtable. */
#define OV_SELF_0219A410
#include "psz_ov031.h"

void *BossMother_BladeFlinchStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeFlinchVtable;
    return state;
}
