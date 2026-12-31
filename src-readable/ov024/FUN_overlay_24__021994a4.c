// FUN_overlay_24__021994a4 - readable. matched: src/ov024/FUN_overlay_24__021994a4.c
/* Select the Lion's next behavior state using target cone queries, forced reactions, and cooldowns. */
#define OV_SELF_021994A4
#include "psz_ov024.h"

void EnemyGurhacia_LionAi_SelectState(EnemyGurhaciaLionAi *ai_ctrl)
{
    void *cur_state, *rest_state, *walk_state;
    EnemyGurhaciaLionActor *actor;
    EnemyGurhaciaVec3 *pos_ptr;
    unsigned short yaw = 0;
    EnemyGurhaciaConeQuery query;

    EnemyGurhacia_LionAi_UpdateTarget(ai_ctrl);
    cur_state = ai_ctrl->cur_state;
    rest_state = ai_ctrl->state_rest;
    actor = OV_PTR(EnemyGurhaciaLionActor *, ai_ctrl->actor);
    if (OV024_IS_TRUE(rest_state == cur_state)) {
        if (--ai_ctrl->cooldown_frames < 0)
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_walk);
    } else if (OV024_IS_TRUE((walk_state = ai_ctrl->state_walk) == cur_state)) {
        yaw = actor->yaw;
        pos_ptr = &actor->pos;
        G8EnemyActor_GetSpeed(actor);
        if (OV024_IS_TRUE(ai_ctrl->pending_state == 0) &&
            ai_ctrl->forced_action != ENEMY_GURHACIA_HANDLE_NONE) {
            StageStateMachine_QueueNext(
                ai_ctrl,
                OV_VPTR_AT(ai_ctrl, g_EnemyGurhacia_LionForcedStateOffsets[ai_ctrl->forced_action])
            );
            ai_ctrl->forced_action = ENEMY_GURHACIA_HANDLE_NONE;
        }
        if (OV024_IS_TRUE(ai_ctrl->pending_state == 0)) {
            EnemyGurhacia_ConeQuery_Init(&query);
            query.position = *pos_ptr;
            query.yaw = yaw;
            query.span = 0x71cu;
            query.flags |= 4u;
            EnemyGurhacia_ConeQuery_SetMinDist(&query, 0x7000);
            EnemyGurhacia_ConeQuery_SetMaxDist(&query, 0x9000);
            query.target = ai_ctrl->target_id;
            if (TargetQuery_TestRangeCone(&query) || ai_ctrl->rear_hit_count > 5) {
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_roar);
                ai_ctrl->rear_hit_count = 0;
            }
        }
        if (OV024_IS_TRUE(ai_ctrl->pending_state == 0)) {
            EnemyGurhacia_ConeQuery_Init(&query);
            query.position = *pos_ptr;
            query.yaw = yaw;
            query.span = 0x1000u;
            query.flags |= 4u;
            EnemyGurhacia_ConeQuery_SetMaxDist(&query, 0x4800);
            query.target = ai_ctrl->target_id;
            if (TargetQuery_TestRangeCone(&query))
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_breath);
        }
        if (OV024_IS_TRUE(ai_ctrl->pending_state == 0)) {
            EnemyGurhacia_ConeQuery_Init(&query);
            query.position = *pos_ptr;
            query.yaw = yaw;
            query.span = 0x1000u;
            query.flags |= 4u;
            EnemyGurhacia_ConeQuery_SetMinDist(&query, 0x9000);
            EnemyGurhacia_ConeQuery_SetMaxDist(&query, 0xf000);
            query.target = ai_ctrl->target_id;
            if (TargetQuery_TestRangeCone(&query))
                StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_fireball);
        }
    } else if (OV024_IS_TRUE(cur_state == ai_ctrl->default_state)) {
        if (ai_ctrl->cooldown_frames > 0)
            StageStateMachine_QueueNext(ai_ctrl, rest_state);
        else
            StageStateMachine_QueueNext(ai_ctrl, walk_state);
    }
}
