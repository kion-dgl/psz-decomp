// FUN_overlay_31__02198d78 - readable. matched: src/ov031/FUN_overlay_31__02198d78.c
/* Update Blade combo state: queue idle command 1 and play track 0 once attack ends. */
#define OV_SELF_02198D78
#include "psz_ov031.h"

void BossMother_BladeComboUpdate(BossMotherStateBase *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    int channel = blade->anim_channel;

    if (StageEvent_IsTrackEmpty(blade, channel) && !BossMother_BladeAiQueueCmd(state->ai_ctrl, 1))
        StageEvent_StartTrack(blade, channel, 0, BOSS_MOTHER_FX_ONE, 0);
}
