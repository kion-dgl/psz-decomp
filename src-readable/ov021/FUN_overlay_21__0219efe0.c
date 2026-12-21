// FUN_overlay_21__0219efe0 - readable. matched: src/ov021/FUN_overlay_21__0219efe0.c
/* Turn Octo Diablo toward the queried target position until aligned, then queue idle. */
#define OV_SELF_0219EFE0
#include "psz_ov021.h"

void BossOctoDiablo_State04TurnUpdate(unsigned char *state)
{
    unsigned char *ai = OV_PTR_AT(unsigned char *, state, 8);
    void *owner = OV_VPTR_AT(state, 4);
    int target_pos[3];
    int aligned;

    if (BossOctoDiablo_AiQueryTargetPos(ai, target_pos))
        aligned = BossOctoDiablo_TurnTowardTarget(owner, target_pos, 1280, 0);
    else
        aligned = 1;

    if (aligned) {
        OV_S32_AT(ai, 128) = 4;
        StageStateMachine_QueueDefault(OV_VPTR_AT(state, 8));
    }
}
