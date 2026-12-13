// FUN_overlay_19__0219b94c - readable. matched: src/ov019/FUN_overlay_19__0219b94c.c
/* Enter the crystal-summon state: reset step counter, start animation 21, and clear crystals-active flag. */
#define OV_SELF_0219B94C
#include "psz_ov019.h"

void BossDarkFalz_CrystalSummonEnter(unsigned int *state)
{
    unsigned int *actor = OV_PTR(unsigned int *, state[1]);

    state[3] = 0;
    StageEvent_StartTrack(actor, 0, 21, DF_FX_ONE, 0);
    actor[97] = 0;
}
