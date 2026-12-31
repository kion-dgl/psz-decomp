// FUN_overlay_19__0219add0 - readable. matched: src/ov019/FUN_overlay_19__0219add0.c
/* Construct Dark Falz's flinch/stagger AI state handler. */
#define OV_SELF_0219ADD0
#include "psz_ov019.h"

void *BossDarkFalz_FlinchStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_FlinchStateVtable);
    return state;
}
