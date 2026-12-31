// FUN_overlay_19__0219ada8 - readable. matched: src/ov019/FUN_overlay_19__0219ada8.c
/* Construct Dark Falz's crystal-laser AI state handler. */
#define OV_SELF_0219ADA8
#include "psz_ov019.h"

void *BossDarkFalz_CrystalLaserStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_CrystalLaserVtable);
    return state;
}
