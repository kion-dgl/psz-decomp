// FUN_overlay_31__0219bbcc - readable. matched: src/ov031/FUN_overlay_31__0219bbcc.c
/* Construct the Mother Core intro AI state with its derived dispatch vtable. */
#define OV_SELF_0219BBCC
#include "psz_ov031.h"

void *BossMother_CoreIntroStateCtor(BossMotherStateBase *state)
{
    BossMother_StateBaseCtor(state);
    state->vtable = g_BossMother_CoreIntroVtable;
    return state;
}
