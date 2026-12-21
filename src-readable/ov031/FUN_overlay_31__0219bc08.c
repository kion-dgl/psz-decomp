// FUN_overlay_31__0219bc08 - readable. matched: src/ov031/FUN_overlay_31__0219bc08.c
/* Construct the Mother Core idle AI state with its derived dispatch vtable. */
#define OV_SELF_0219BC08
#include "psz_ov031.h"

void *BossMother_CoreIdleStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreIdleVtable;
    return state;
}
