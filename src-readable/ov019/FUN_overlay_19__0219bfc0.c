// FUN_overlay_19__0219bfc0 - readable. matched: src/ov019/FUN_overlay_19__0219bfc0.c
/* Enter the orb-and-meteor summon state: start animation 17, dismiss prior orbs, and raise beam-hold flag. */
#define OV_SELF_0219BFC0
#include "psz_ov019.h"

void BossDarkFalz_OrbMeteorStateEnter(int *state)
{
    int *actor = OV_PTR(int *, state[1]);

    state[3] = 0;
    StageEvent_StartTrack(actor, 0, 17, DF_FX_ONE, 0);
    BossDarkFalz_SetOrbsActive(actor, 0);
    actor[96] = 1;
}
