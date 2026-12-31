// FUN_overlay_24__0219b920 - readable. matched: src/ov024/FUN_overlay_24__0219b920.c
/* Select the Hyena's next state: lunge, strafe, approach, or re-acquire target and bark. */
#define OV_SELF_0219B920
#include "psz_ov024.h"

void EnemyGurhacia_HyenaAi_SelectState(EnemyGurhaciaHyenaAi *ai_ctrl)
{
    EnemyGurhaciaVec3 delta;
    int dist_sq;
    if (EnemyGurhacia_HyenaAi_IsBusy(ai_ctrl) == 1)
        return;
    if (StageActor_GetDeltaToTarget(ai_ctrl->actor, ai_ctrl->target_id, &delta) == 1) {
        int dy = delta.y;
        int dx = delta.x;
        int dz = delta.z;
        long long zz = OV_S64(dz) * dz;
        long long xx = OV_S64(dx) * dx;
        long long yy = OV_S64(dy) * dy;
        int rz = OV_S32((zz + ENEMY_GURHACIA_FX_HALF) >> 12);
        int rx = OV_S32((xx + ENEMY_GURHACIA_FX_HALF) >> 12);
        int ry = OV_S32((yy + ENEMY_GURHACIA_FX_HALF) >> 12);
        dist_sq = rz + (rx + ry);
        if (EnemyGurhacia_HyenaAi_CanLungeTarget(ai_ctrl, &dist_sq) == 1) {
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_lunge);
            return;
        }
        if (EnemyGurhacia_HyenaAi_CanStrafeTarget(ai_ctrl, &dist_sq) == 1) {
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_strafe);
            return;
        }
        StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_approach);
    } else {
        void *bark_state;
        EnemyGurhacia_HyenaAi_AcquireTarget(ai_ctrl);
        bark_state = ai_ctrl->state_bark;
        if (OV024_IS_FALSE(bark_state == ai_ctrl->cur_state))
            StageStateMachine_QueueNext(ai_ctrl, bark_state);
    }
}
