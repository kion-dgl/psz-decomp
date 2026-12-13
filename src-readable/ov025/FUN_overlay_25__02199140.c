// FUN_overlay_25__02199140 - readable. matched: src/ov025/FUN_overlay_25__02199140.c
/* Select the next Seal AI state when idle based on target range, rare variant combo phase, and hit count. */
#define OV_SELF_02199140
#include "psz_ov025.h"

void EnemyOzette_SealAiUpdate(EnemyOzetteSealAi *ai_ctrl)
{
    EnemyOzetteVec3 init_pos, actor_pos, target_pos, delta_vec;
    int dist_rare, dist_norm;
    EnemyOzetteSealActor *actor = OV_PTR(EnemyOzetteSealActor *, ai_ctrl->actor);

    if (OV025_IS_TRUE(ai_ctrl->current_state == ai_ctrl->default_state)) {
        if (ai_ctrl->phase == 0) {
            init_pos = actor->pos;
            ai_ctrl->target_handle = EnemyAI_FindNearestTarget(actor, &init_pos);
            ai_ctrl->phase = 1;
        } else {
            actor_pos = actor->pos;
            ai_ctrl->target_handle = EnemyAI_FindNearestTarget(actor, &actor_pos);
            if (EnemyOzette_SealAiGetTargetPos(ai_ctrl, &target_pos)) {
                delta_vec.x = target_pos.x - actor_pos.x;
                delta_vec.y = target_pos.y - actor_pos.y;
                delta_vec.z = target_pos.z - actor_pos.z;
                if (OV025_IS_TRUE(actor->variant == 1)) {
                    if (ai_ctrl->phase == 1) {
                        G10_Vec3Length(&dist_rare, &delta_vec);
                        if (OV025_IS_TRUE(dist_rare < g_EnemyOzette_SealAttackRange[1])) {
                            ai_ctrl->pending_action = 4;
                            ai_ctrl->phase = 2;
                        } else {
                            ai_ctrl->pending_action = 3;
                            ai_ctrl->phase = 0;
                        }
                    } else {
                        ai_ctrl->pending_action = 5;
                        ai_ctrl->phase = 0;
                    }
                } else {
                    G10_Vec3Length(&dist_norm, &delta_vec);
                    if (OV025_IS_TRUE(dist_norm < g_EnemyOzette_SealAttackRange[1])) {
                        if (ai_ctrl->hit_count >= 5)
                            ai_ctrl->pending_action = 5;
                        else
                            ai_ctrl->pending_action = 4;
                    } else
                        ai_ctrl->pending_action = 3;
                    ai_ctrl->phase = 0;
                }
            } else
                ai_ctrl->pending_action = 2;
        }
        switch (ai_ctrl->pending_action) {
        case 3:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_chase);
            break;
        case 4:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_spin_dash);
            break;
        case 5:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_breath);
            break;
        default:
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_idle);
            break;
        }
        ai_ctrl->pending_action = 0;
    }
}
