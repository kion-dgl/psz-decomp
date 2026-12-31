// FUN_overlay_19__0219ae0c - readable. matched: src/ov019/FUN_overlay_19__0219ae0c.c
/* Construct Dark Falz's altitude-shift AI state handler. */
#define OV_SELF_0219AE0C
#include "psz_ov019.h"

void *BossDarkFalz_AltShiftStateCtor(unsigned int *state)
{
    BossDarkFalz_StateBaseCtor(state);
    state[0] = OV_U32(g_BossDarkFalz_AltShiftVtable);
    return state;
}
