// FUN_overlay_26__0219a8e8 - readable. matched: src/ov026/FUN_overlay_26__0219a8e8.c
/* Update Stagg AI: choose melee, evade, ranged attack, circle, or idle from target squared distance. */
#define OV_SELF_0219A8E8
#include "psz_ov026.h"

void EnemyRioh_StaggAiUpdate(EnemyRiohStaggAi *ai_ctrl)
{
    EnemyRiohVec3 delta;
    int dist_sq;
    long long sq_x, sq_y, sq_z;
    if (EnemyRioh_StaggAiIsBusy(ai_ctrl) == 1)
        return;
    if (StageActor_GetDeltaToTarget(ai_ctrl->actor, ai_ctrl->target_handle, &delta) == 1) {
        sq_z = OV_S64(delta.z) * delta.z;
        sq_x = OV_S64(delta.x) * delta.x;
        sq_y = OV_S64(delta.y) * delta.y;
        dist_sq = OV_S32(OV026_FX_ROUND_SHIFT_U(sq_z) + (OV026_FX_ROUND_SHIFT_U(sq_x) + OV026_FX_ROUND_SHIFT_U(sq_y)));
        if (EnemyRioh_StaggAiShouldMelee(ai_ctrl, &dist_sq) == 1) {
            ai_ctrl->attack_kind = 0;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_attack);
        } else if (EnemyRioh_StaggAiShouldEvade(ai_ctrl, &dist_sq) == 1)
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_evade);
        else if (EnemyRioh_StaggAiShouldRanged(ai_ctrl, &dist_sq) == 1) {
            ai_ctrl->attack_kind = 1;
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_attack);
        } else
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_circle);
    } else {
        EnemyRioh_StaggAiAcquireTarget(ai_ctrl);
        if (OV026_IS_FALSE(ai_ctrl->state_idle == ai_ctrl->current_state))
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_idle);
    }
}
