// FUN_overlay_31__0219bc6c - readable. matched: src/ov031/FUN_overlay_31__0219bc6c.c
/* Construct the Mother Core swipe AI state with its derived dispatch vtable. */
#define OV_SELF_0219BC6C
#include "psz_ov031.h"

void *BossMother_CoreSwipeStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreSwipeVtable;
    return state;
}
