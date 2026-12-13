// FUN_overlay_28__02199834 - readable. matched: src/ov028/FUN_overlay_28__02199834.c
/* Advance Frunaked's three-phase AI cycle and queue the selected movement or attack state. */
#define OV_SELF_02199834
#include "psz_ov028.h"

void EnemyParu_FrunakedAiThink(EnemyParuFrunakedAi *ai)
{
    EnemyParuVec3 cur_pos, tgt_pos, to_tgt;
    int far_dist, close_dist, coin_flip;
    EnemyParuFrunakedActor *actor = OV_PTR(EnemyParuFrunakedActor *, ai->actor);

    if (OV028_IS_TRUE(ai->cur_state == ai->default_state)) {
        cur_pos = actor->pos;
        if (ai->keep_target)
            ai->keep_target = 0;
        else
            ai->target_handle = EnemyAI_FindNearestTarget(actor, &cur_pos);
        if (EnemyParu_FrunakedAiGetTargetPos(ai, &tgt_pos)) {
            to_tgt.x = tgt_pos.x - cur_pos.x;
            to_tgt.y = tgt_pos.y - cur_pos.y;
            to_tgt.z = tgt_pos.z - cur_pos.z;
            switch (ai->cycle_phase) {
            case 0:
                coin_flip = 0;
                G10_Vec3Length(&far_dist, &to_tgt);
                if (OV028_IS_TRUE(far_dist > g_EnemyParu_FrunakedRanges[3])) {
                    ai->next_action = 3;
                    g_EnemyParu_GlobalRng.state = OV028_RNG_STEP_STRUCT(g_EnemyParu_GlobalRng);
                    coin_flip = OV028_RNG_SCALE_U32(g_EnemyParu_GlobalRng.state, 2);
                } else
                    ai->next_action = 2;
                if (coin_flip == 0)
                    ai->cycle_phase = 1;
                break;
            case 1:
                ai->next_action = 4;
                ai->cycle_phase = 2;
                break;
            case 2:
                G10_Vec3Length(&close_dist, &to_tgt);
                if (OV028_IS_TRUE(close_dist > g_EnemyParu_FrunakedRanges[1]))
                    ai->next_action = 6;
                else
                    ai->next_action = 5;
                ai->cycle_phase = 0;
                break;
            }
        } else {
            ai->cycle_phase = 0;
            ai->next_action = 2;
        }
        switch (OV_U32(ai->next_action)) {
        case 4:
            StageStateMachine_QueueNext(ai, ai->state_walk);
            break;
        case 3:
            StageStateMachine_QueueNext(ai, ai->state_turn_wait);
            break;
        case 5:
            StageStateMachine_QueueNext(ai, ai->state_charge_attack);
            break;
        case 6:
            StageStateMachine_QueueNext(ai, ai->state_ranged_attack);
            break;
        default:
            StageStateMachine_QueueNext(ai, ai->state_idle);
            break;
        }
        ai->next_action = 0;
    }
}
