// FUN_overlay_26__0219907c - readable. matched: src/ov026/FUN_overlay_26__0219907c.c
/* Update Reyhound AI: choose lunge, circle, strafe, or wait based on squared distance to target. */
#define OV_SELF_0219907C
#include "psz_ov026.h"

void EnemyRioh_ReyhoundAiUpdate(EnemyRiohReyhoundAi *ai_ctrl)
{
    EnemyRiohVec3 direction;
    int dist_sq;
    if (EnemyRioh_ReyhoundAiIsBusy(ai_ctrl) == 1)
        return;
    if (StageActor_GetDeltaToTarget(ai_ctrl->actor, ai_ctrl->target_handle, &direction) == 1) {
        int dy = direction.y;
        int dx = direction.x;
        int dz = direction.z;
        long long z2 = OV_S64(dz) * dz;
        long long x2 = OV_S64(dx) * dx;
        long long y2 = OV_S64(dy) * dy;
        int rz = OV026_FX_ROUND_SHIFT(z2);
        int rx = OV026_FX_ROUND_SHIFT(x2);
        int ry = OV026_FX_ROUND_SHIFT(y2);
        dist_sq = rz + (rx + ry);
        if (EnemyRioh_ReyhoundAiShouldLunge(ai_ctrl, &dist_sq) == 1) {
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_lunge);
            return;
        }
        if (EnemyRioh_ReyhoundAiShouldCircle(ai_ctrl, &dist_sq) == 1) {
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_circle);
            return;
        }
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_strafe);
    } else {
        void *wait_state;
        EnemyRioh_ReyhoundAiAcquireTarget(ai_ctrl);
        wait_state = ai_ctrl->state_wait;
        if (OV026_IS_FALSE(wait_state == ai_ctrl->current_state))
            StageStateMachine_QueueNext(ai_ctrl, wait_state);
    }
}
