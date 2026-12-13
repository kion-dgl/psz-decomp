// FUN_overlay_31__0219bbf4 - readable. matched: src/ov031/FUN_overlay_31__0219bbf4.c
/* Construct the Mother Core flinch AI state with its derived dispatch vtable. */
#define OV_SELF_0219BBF4
#include "psz_ov031.h"

void *BossMother_CoreFlinchStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreFlinchVtable;
    return state;
}
