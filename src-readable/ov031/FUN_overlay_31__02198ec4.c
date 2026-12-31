// FUN_overlay_31__02198ec4 - readable. matched: src/ov031/FUN_overlay_31__02198ec4.c
/* Enter Blade flinch state: play stagger track 3, spawn ring fx, reset stagger threshold. */
#define OV_SELF_02198EC4
#include "psz_ov031.h"

void BossMother_BladeFlinchEnter(BossMotherStateBase *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);

    StageEvent_StartTrack(blade, blade->anim_channel, 3, BOSS_MOTHER_FX_ONE, 0);
    BossMother_BladeSpawnRingFx(blade);
    BossMother_BladeAiScaleStagger(state->ai_ctrl, g_BossMother_FlinchStaggerRatio);
}
