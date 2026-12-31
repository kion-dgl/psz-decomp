// FUN_overlay_19__0219be24 - readable. matched: src/ov019/FUN_overlay_19__0219be24.c
/* Enter the flinch/stagger state: select animation 9/10/11 by threshold tier and dismiss active orbs and crystals. */
#define OV_SELF_0219BE24
#include "psz_ov019.h"

void BossDarkFalz_FlinchStateEnter(int *state)
{
    int *actor = OV_PTR(int *, state[1]);
    int anim_id = 9;
    int flinch_tier = OV_S8_AT(state[2], 100);

    if (flinch_tier == 2)
        anim_id = 10;
    else if (flinch_tier == 3)
        anim_id = 11;
    StageEvent_StartTrack(actor, 0, anim_id, DF_FX_ONE, 0);
    BossDarkFalz_SetOrbsActive(actor, 0);
    actor[97] = 0;
}
