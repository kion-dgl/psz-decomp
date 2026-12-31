// FUN_overlay_19__0219ae34 - readable. matched: src/ov019/FUN_overlay_19__0219ae34.c
/* Construct Dark Falz's mega-beam AI state handler. */
#define OV_SELF_0219AE34
#include "psz_ov019.h"

void *BossDarkFalz_MegaBeamStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_MegaBeamVtable);
    return state;
}
