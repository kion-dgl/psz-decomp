// FUN_overlay_31__02198dc8 - readable. matched: src/ov031/FUN_overlay_31__02198dc8.c
/* Enter Blade death state: disable hits, play death anim, destroy orb, release grid. */
#define OV_SELF_02198DC8
#include "psz_ov031.h"

void BossMother_BladeDeathEnter(BossMotherTimedState *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    int channel = blade->anim_channel;

    G9EnemyPart_SetHitFlag(blade, blade->hit_group, 0);
    StageEvent_StartTrack(blade, channel, 6, BOSS_MOTHER_FX_ONE, 0);
    BossMother_OrbPartDestroy(&blade->orb);
    BossMother_BladeReleaseGridCells(blade);
    state->timer = 0;
}
