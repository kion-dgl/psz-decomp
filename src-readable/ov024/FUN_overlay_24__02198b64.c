// FUN_overlay_24__02198b64 - readable. matched: src/ov024/FUN_overlay_24__02198b64.c
/* Update Snake approach state: slither toward target and queue emerge once within range. */
#define OV_SELF_02198B64
#include "psz_ov024.h"

void EnemyGurhacia_SnakeApproachState_Update(EnemyGurhaciaStateBase *state)
{
    EnemyGurhaciaActorCommon *actor = OV_PTR(EnemyGurhaciaActorCommon *, state->actor);
    EnemyGurhaciaSnakeAi *ai_ctrl = OV_PTR(EnemyGurhaciaSnakeAi *, state->ai_ctrl);
    EnemyGurhaciaVec3 dir, target, cur_pos, diff, scaled, norm, next_pos;
    int frame_dt = G8EnemyActor_GetSpeed(actor);
    int speed, range_sq, tbl_idx, dist_sq;
    unsigned int yaw_diff;
    long long sx, sy, sz, xx, yy, zz;
    EnemyGurhaciaVec3 *pos_ptr;

    Fx32_MulToDst(&speed, &g_EnemyGurhacia_SnakeApproachSpeed, &frame_dt);
    tbl_idx = OV024_SINCOS_IDX(actor->yaw);
    dir.x = g_EnemyGurhacia_SinCosTable[tbl_idx];
    dir.y = 0;
    dir.z = g_EnemyGurhacia_SinCosTable[tbl_idx + 1];
    norm = dir;
    if (norm.x || norm.y || norm.z)
        StageVec3_NormalizeHw(&norm, &norm);
    sx = OV_S64(norm.x) * speed;
    sy = OV_S64(norm.y) * speed;
    sz = OV_S64(norm.z) * speed;
    vec3_set(&scaled, OV_S32((sx + ENEMY_GURHACIA_FX_HALF) >> 12),
             OV_S32((sy + ENEMY_GURHACIA_FX_HALF) >> 12),
             OV_S32((sz + ENEMY_GURHACIA_FX_HALF) >> 12));
    dir = scaled;
    pos_ptr = &actor->pos;
    vec3_set(&next_pos, pos_ptr->x + dir.x, pos_ptr->y + dir.y, pos_ptr->z + dir.z);
    G8EnemyActor_SetPos(actor, &next_pos);
    if (EnemyGurhacia_SnakeAi_GetTargetPos(ai_ctrl, &target) == 1) {
        EnemyGurhacia_SnakeActor_TurnToward(actor, &target, 0x100, 0);
        cur_pos = actor->pos;
        vec3_set(&diff, target.x - cur_pos.x, target.y - cur_pos.y, target.z - cur_pos.z);
        yaw_diff = EnemyGurhacia_SnakeActor_CalcYawDiff(actor, &diff);
        Fx32_MulToDst(&range_sq, &g_EnemyGurhacia_SnakeApproachStopRange,
                      &g_EnemyGurhacia_SnakeApproachStopRange);
        zz = OV_S64(diff.z) * diff.z;
        xx = OV_S64(diff.x) * diff.x;
        yy = OV_S64(diff.y) * diff.y;
        dist_sq = OV_S32((zz + ENEMY_GURHACIA_FX_HALF) >> 12) +
                  (OV_S32((xx + ENEMY_GURHACIA_FX_HALF) >> 12) +
                   OV_S32((yy + ENEMY_GURHACIA_FX_HALF) >> 12));
        {
            unsigned int within_range = (dist_sq < range_sq);
            if (within_range && yaw_diff < 0x2aaau) {
                ai_ctrl->next_action = 4;
                StageStateMachine_QueueDefault(ai_ctrl);
            }
        }
    } else {
        ai_ctrl->next_action = 4;
        StageStateMachine_QueueDefault(ai_ctrl);
    }
}
