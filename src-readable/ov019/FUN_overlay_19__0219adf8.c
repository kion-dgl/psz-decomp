// FUN_overlay_19__0219adf8 - readable. matched: src/ov019/FUN_overlay_19__0219adf8.c
/* Construct Dark Falz's orb-meteor AI state handler. */
#define OV_SELF_0219ADF8
#include "psz_ov019.h"

void *BossDarkFalz_OrbMeteorStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_OrbMeteorVtable);
    return state;
}
