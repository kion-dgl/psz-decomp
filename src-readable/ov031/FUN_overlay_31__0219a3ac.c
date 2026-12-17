// FUN_overlay_31__0219a3ac - readable. matched: src/ov031/FUN_overlay_31__0219a3ac.c
/* Construct the Blade attack AI state with its derived dispatch vtable. */
#define OV_SELF_0219A3AC
#include "psz_ov031.h"

void *BossMother_BladeAttackStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_BladeAttackVtable;
    return state;
}
