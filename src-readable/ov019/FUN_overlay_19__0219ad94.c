// FUN_overlay_19__0219ad94 - readable. matched: src/ov019/FUN_overlay_19__0219ad94.c
/* Construct Dark Falz's crystal-summon AI state handler. */
#define OV_SELF_0219AD94
#include "psz_ov019.h"

void *BossDarkFalz_CrystalSummonStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_CrystalSummonVtable);
    return state;
}
