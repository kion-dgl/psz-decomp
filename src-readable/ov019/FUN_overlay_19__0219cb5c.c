// FUN_overlay_19__0219cb5c - readable. matched: src/ov019/FUN_overlay_19__0219cb5c.c
/* Update Dark Falz's ground-pillar state, spawning two pillar volleys before playing recovery animation 20. */
#define OV_SELF_0219CB5C
#include "psz_ov019.h"

void BossDarkFalz_GroundPillarStateUpdate(unsigned int *state)
{
    if (StageEvent_IsTrackComplete(OV_VPTR(state[1]), 0)) {
        state[3]++;
        if (state[3] >= 1 && state[3] < 3)
            BossDarkFalz_GroundPillarSpawnVolley(state);
        switch (state[3]) {
        case 3:
            StageEvent_StartTrack(OV_VPTR(state[1]), 0, 20, DF_FX_ONE, 0);
            break;
        case 4:
            StageStateMachine_QueueDefault(OV_VPTR(state[2]));
            break;
        }
    }
    if (state[3] > 4)
        StageStateMachine_QueueDefault(OV_VPTR(state[2]));
}
