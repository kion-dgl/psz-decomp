// FUN_overlay_31__0219adc4 - readable. matched: src/ov031/FUN_overlay_31__0219adc4.c
/* Enter Mother Core idle state: pick track and cooldown duration by phase-2 bit. */
#define OV_SELF_0219ADC4
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_CoreIdleEnter(BossMotherTimedState *state)
{
    BossMotherCoreActor *core = OV_PTR(BossMotherCoreActor *, state->actor);
    unsigned int delay_frames;

    if (OV031_CPP_BOOL_EQ1(OV031_BOOL_NEZ(core->phase_flags & 2))) {
        StageEvent_StartTrack(core, 0, 1, BOSS_MOTHER_FX_ONE, 0);
        delay_frames = FieldRand_Mod(1) + 40;
    } else {
        StageEvent_StartTrack(core, 0, 0, BOSS_MOTHER_FX_ONE, 0);
        delay_frames = FieldRand_Mod(301) + 900;
    }
    state->timer = delay_frames << 12;
}
#ifdef __cplusplus
}
#endif
