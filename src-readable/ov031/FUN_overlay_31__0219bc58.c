// FUN_overlay_31__0219bc58 - readable. matched: src/ov031/FUN_overlay_31__0219bc58.c
/* Construct the Mother Core meteor AI state with its derived dispatch vtable. */
#define OV_SELF_0219BC58
#include "psz_ov031.h"

void *BossMother_CoreMeteorStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreMeteorVtable;
    return state;
}
