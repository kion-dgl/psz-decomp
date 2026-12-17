// FUN_overlay_19__0219ae20 - readable. matched: src/ov019/FUN_overlay_19__0219ae20.c
/* Construct Dark Falz's aerial-swoop AI state handler. */
#define OV_SELF_0219AE20
#include "psz_ov019.h"

void *BossDarkFalz_AerialSwoopStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_AerialSwoopVtable);
    return state;
}
