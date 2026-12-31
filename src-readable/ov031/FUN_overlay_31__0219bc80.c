// FUN_overlay_31__0219bc80 - readable. matched: src/ov031/FUN_overlay_31__0219bc80.c
/* Construct the Mother Core beam AI state with its derived dispatch vtable. */
#define OV_SELF_0219BC80
#include "psz_ov031.h"

void *BossMother_CoreBeamStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreBeamVtable;
    return state;
}
