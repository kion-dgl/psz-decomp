// FUN_overlay_19__0219ade4 - readable. matched: src/ov019/FUN_overlay_19__0219ade4.c
/* Construct Dark Falz's death/defeat AI state handler. */
#define OV_SELF_0219ADE4
#include "psz_ov019.h"

void *BossDarkFalz_DeathStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_DeathStateVtable);
    return state;
}
