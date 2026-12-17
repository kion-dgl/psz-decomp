// FUN_overlay_31__02199720 - readable. matched: src/ov031/FUN_overlay_31__02199720.c
/* Dispatch Blade animation event cues (wave volley, floor pillars, SFX, burst fx). */
#define OV_SELF_02199720
#include "psz_ov031.h"

void BossMother_BladeHandleEvent(BossMotherBladeActor *blade, int event_id)
{
    switch (event_id) {
    case 3:
        BossMother_BladeFireWave(blade, 0);
        if (OV031_BOOL_EQ1(blade->phase_flags & 1)) {
            BossMother_BladeFireWave(blade, 0x2000);
            BossMother_BladeFireWave(blade, 0xc000);
        }
        break;
    case 4:
        BossMother_BladeSpawnPillarGrid(blade);
        break;
    case 1:
        StageAudio_PlayCueAtPos(blade, BOSS_MOTHER_SFX_BANK, g_BossMother_BladeEventSfx[blade->blade_slot], &blade->pos, 1);
        break;
    case 0:
        BossMother_BladeSpawnBurstFx(blade);
        break;
    }
}
