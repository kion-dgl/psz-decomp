// FUN_overlay_31__0219a3fc - readable. matched: src/ov031/FUN_overlay_31__0219a3fc.c
/* Construct the Blade combo AI state with its derived dispatch vtable. */
#define OV_SELF_0219A3FC
#include "psz_ov031.h"

void *BossMother_BladeComboStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeComboVtable;
    return state;
}
