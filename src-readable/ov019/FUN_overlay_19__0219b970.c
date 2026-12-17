// FUN_overlay_19__0219b970 - readable. matched: src/ov019/FUN_overlay_19__0219b970.c
/* Update the crystal-summon state: spawn even/odd crystal waves on animation flags and exit when animation ends. */
#define OV_SELF_0219B970
#include "psz_ov019.h"

void BossDarkFalz_CrystalSummonUpdate(int *state)
{
    void *actor = OV_VPTR(state[1]);

    if (BossDarkFalz_ConsumeEvenCrystalFlag(actor))
        BossDarkFalz_CrystalSummonSpawnEven(state);
    if (BossDarkFalz_ConsumeOddCrystalFlag(actor))
        BossDarkFalz_CrystalSummonSpawnOdd(state);
    if (StageEvent_IsTrackComplete(OV_VPTR(state[1]), 0)) {
        state[3] = OV_U32(state[3]) + 1;
        if (state[3] == 1)
            StageStateMachine_QueueDefault(OV_VPTR(state[2]));
    }
    if (OV_U32(state[3]) > 1)
        StageStateMachine_QueueDefault(OV_VPTR(state[2]));
}
