// FUN_overlay_31__02198d08 - readable. matched: src/ov031/FUN_overlay_31__02198d08.c
/* Enter Blade combo state: select attack track by blade slot and phase-2 rage bit. */
#define OV_SELF_02198D08
#include "psz_ov031.h"

void BossMother_BladeComboEnter(BossMotherStateBase *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    int channel = blade->anim_channel;

    switch (blade->blade_slot) {
    case 0:
        if (OV031_BOOL_EQ1(blade->phase_flags & 1))
            StageEvent_StartTrack(blade, channel, 8, BOSS_MOTHER_FX_ONE, 0);
        else
            StageEvent_StartTrack(blade, channel, 7, BOSS_MOTHER_FX_ONE, 0);
        break;
    case 1:
        StageEvent_StartTrack(blade, channel, 9, BOSS_MOTHER_FX_ONE, 0);
        break;
    case 2:
        StageEvent_StartTrack(blade, channel, 10, BOSS_MOTHER_FX_ONE, 0);
        break;
    }
}
