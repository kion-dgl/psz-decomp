// FUN_overlay_19__0219ccec - readable. matched: src/ov019/FUN_overlay_19__0219ccec.c
/* Turn and move Dark Falz toward its primary target until the target is lost or the animation completes. */
#define OV_SELF_0219CCEC
#include "psz_ov019.h"

void BossDarkFalz_PursueStateUpdate(unsigned char *state)
{
    void *actor = OV_VPTR_AT(state, 4);
    unsigned char *ai_ctrl = OV_PTR_AT(unsigned char *, state, 8);
    BossDarkFalzVec3 target_delta;

    if (!StageActor_GetDeltaToTarget(actor, OV_S32_AT(ai_ctrl, 104), &target_delta))
        StageStateMachine_QueueDefault(ai_ctrl);
    else {
        BossDarkFalz_TurnAndMoveTowardDir(actor, &target_delta);
        if (StageEvent_IsTrackComplete(actor, 0))
            StageStateMachine_QueueDefault(ai_ctrl);
    }
}
