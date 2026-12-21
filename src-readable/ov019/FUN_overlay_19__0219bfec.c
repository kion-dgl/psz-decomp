// FUN_overlay_19__0219bfec - readable. matched: src/ov019/FUN_overlay_19__0219bfec.c
/* Update the orb-and-meteor summon state, spawning burst fx, 12 meteors, and 4 orbit orbs on animation triggers. */
#define OV_SELF_0219BFEC
#include "psz_ov019.h"

void BossDarkFalz_OrbMeteorStateUpdate(unsigned int *state)
{
    unsigned int *actor = OV_PTR(unsigned int *, state[1]);

    if (StageEvent_IsTrackComplete(actor, 0)) {
        state[3]++;
        switch (state[3]) {
        case 5:
            StageEvent_StartTrack(OV_VPTR(state[1]), 0, 18, DF_FX_ONE, 0);
            break;
        case 7:
            StageStateMachine_QueueDefault(OV_VPTR(state[2]));
            break;
        }
    }
    if (state[3] > 7)
        StageStateMachine_QueueDefault(OV_VPTR(state[2]));
    if (BossDarkFalz_ConsumeBurstFxFlag(actor) == 1)
        BossDarkFalz_OrbMeteorSpawnBurstFx(state);
    if (BossDarkFalz_ConsumeMeteorFlag(actor) == 1)
        BossDarkFalz_OrbMeteorSpawnMeteors(state);
    if (BossDarkFalz_ConsumeOrbitOrbFlag(actor) == 1)
        BossDarkFalz_OrbMeteorSpawnOrbs(state);
    if (BossDarkFalz_HasAudioTriggerFlag(actor) == 1) {
        BossDarkFalzVec3 sfx_pos = OV_PTR_AT(BossDarkFalzVec3, actor, 56);
        StageAudio_PlaySfxAtPos(actor, 29, 5, &sfx_pos, 1);
    }
}
