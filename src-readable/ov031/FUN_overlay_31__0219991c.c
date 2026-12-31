// FUN_overlay_31__0219991c - readable. matched: src/ov031/FUN_overlay_31__0219991c.c
/* Resolve the Trinity combo result for this Blade, spawning shockwaves or haste. */
#define OV_SELF_0219991C
#include "psz_ov031.h"

void BossMother_BladeResolveCombo(BossMotherBladeActor *blade, unsigned int combo_result)
{
    if (BossMother_OrbPartIsReady(&blade->orb) == 1) {
        void *ai;
        switch (combo_result) {
        case 0:
            StageActor_SetScaleAndRefresh(blade, 0x14cd);
            blade->haste_timer = g_BossMother_BladeParams[5];
            BossMother_BladeSpawnShockwaveFx(blade, BOSS_MOTHER_HANDLE_NONE);
            break;
        case 1:
            BossMother_BladeSpawnShockwaveFx(blade, 6);
            break;
        case 2:
            BossMother_BladeSpawnShockwaveFx(blade, 7);
            break;
        case 3:
            BossMother_BladeSpawnShockwaveFx(blade, 8);
            break;
        case 4:
            BossMother_BladeSpawnShockwaveFx(blade, 9);
            break;
        case 5:
            break;
        }
        BossMother_OrbPartRecall(&blade->orb);
        ai = blade->ai_ctrl;
        if (combo_result != 5)
            BossMother_BladeAiQueueCmd(ai, 1);
        else
            BossMother_BladeAiQueueCmd(ai, 6);
    } else
        BossMother_OrbPartRecall(&blade->orb);
}
