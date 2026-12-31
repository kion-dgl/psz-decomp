// FUN_overlay_28__02198cd8 - readable. matched: src/ov028/FUN_overlay_28__02198cd8.c
/* Update Pobomma idle timer and pick melee, bomb throw, turn hop, or forward hop. */
#define OV_SELF_02198CD8
#include "psz_ov028.h"

void EnemyParu_PobommaIdleUpdate(EnemyParuPobommaIdleState *state)
{
    EnemyParuPobommaActor *actor;
    EnemyParuPobommaAi *ai;
    EnemyParuVec3 cur_pos, tgt_pos, to_tgt;
    unsigned int yaw_diff;
    int melee_dist, bomb_dist, speed_dt;

    if (state->elapsed > state->wait_limit) {
        actor = OV_PTR(EnemyParuPobommaActor *, state->actor);
        ai = OV_PTR(EnemyParuPobommaAi *, state->ai_ctrl);
        cur_pos = actor->pos;
        if (!EnemyParu_PobommaAiGetTargetPos(ai, &tgt_pos))
            StageStateMachine_QueueDefault(state->ai_ctrl);
        else {
            to_tgt.x = OV028_SUB_U32(tgt_pos.x, cur_pos.x);
            to_tgt.y = OV028_SUB_U32(tgt_pos.y, cur_pos.y);
            to_tgt.z = OV028_SUB_U32(tgt_pos.z, cur_pos.z);
            yaw_diff = EnemyParu_PobommaAngleDiffToDir(actor, &to_tgt);
            if (ai->hop_counter >= 2) {
                G10_Vec3Length(&melee_dist, &to_tgt);
                if (OV028_IS_TRUE(melee_dist < g_EnemyParu_PobommaRanges[0]) && yaw_diff <= ENEMY_PARU_ANGLE_EIGHTH) {
                    ai->next_action = 2;
                    StageStateMachine_QueueDefault(ai);
                    goto tick_timer; /* note: shared tail jump preserves exact block layout */
                }
            }
            if (ai->hop_counter >= 2) {
                G10_Vec3Length(&bomb_dist, &to_tgt);
                if (OV028_IS_TRUE(bomb_dist < g_EnemyParu_PobommaRanges[2]) && OV028_IS_ZERO_NZ(actor->bomb_phase)) {
                    ai->next_action = 1;
                    StageStateMachine_QueueDefault(state->ai_ctrl);
                    goto tick_timer; /* note: shared tail jump preserves exact block layout */
                }
            }
            if (yaw_diff > ENEMY_PARU_ANGLE_EIGHTH) {
                ai->next_action = 4;
                StageStateMachine_QueueDefault(state->ai_ctrl);
            } else {
                ai->next_action = 3;
                StageStateMachine_QueueDefault(ai);
            }
        }
    }
tick_timer: /* note: shared timer epilogue preserves exact branch target */
    speed_dt = G8EnemyActor_GetSpeed(state->actor);
    state->elapsed = OV028_ADD_U32(state->elapsed, speed_dt);
}
