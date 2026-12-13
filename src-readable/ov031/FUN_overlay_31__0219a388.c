// FUN_overlay_31__0219a388 - readable. matched: src/ov031/FUN_overlay_31__0219a388.c
/* Initialize the base AI state object with its base vtable and cleared owner links. */
#define OV_SELF_0219A388
#include "psz_ov031.h"

void *BossMother_StateBaseCtor(BossMotherStateBase *state)
{
    state->vtable = g_BossMother_StateBaseVtable;
    state->actor = 0;
    state->ai_ctrl = 0;
    return state;
}
