// FUN_overlay_19__0219ac28 - readable. matched: src/ov019/FUN_overlay_19__0219ac28.c
/* Construct the base Dark Falz AI state handler with the shared engine state vtable. */
#define OV_SELF_0219AC28
#include "psz_ov019.h"

void *BossDarkFalz_StateBaseCtor(unsigned int *state)
{
    state[0] = OV_U32(g_BossDarkFalz_StateBaseVtable);
    state[1] = 0;
    state[2] = 0;
    return state;
}
