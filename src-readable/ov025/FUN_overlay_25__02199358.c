// FUN_overlay_25__02199358 - readable. matched: src/ov025/FUN_overlay_25__02199358.c
/* Advance Seal chase movement toward the target until within stop range or chase timeout. */
#define OV_SELF_02199358
#include "psz_ov025.h"

void EnemyOzette_SealChaseUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteVec3 target_pos, origin_pos, delta_vec, step_vel, norm_dir, next_pos;
    EnemyOzetteSealActor *actor = OV_PTR(EnemyOzetteSealActor *, state->actor);
    int done = 0;
    int move_step, dist_sq;

    if (EnemyOzette_SealAiGetTargetPos(state->ai_ctrl, &target_pos)) {
        EnemyOzetteVec3 *cur_pos;
        origin_pos = OV_PTR(EnemyOzetteSealActor *, state->actor)->pos;
        vec3_set(&delta_vec, target_pos.x - origin_pos.x, target_pos.y - origin_pos.y, target_pos.z - origin_pos.z);
        move_step = OV025_FX_MUL(G8EnemyActor_GetSpeed(actor), 205);
        norm_dir = delta_vec;
        if (norm_dir.x || norm_dir.y || norm_dir.z)
            StageVec3_NormalizeHw(&norm_dir, &norm_dir);
        vec3_set(&step_vel,
                 OV025_FX_MUL(norm_dir.x, move_step),
                 OV025_FX_MUL(norm_dir.y, move_step),
                 OV025_FX_MUL(norm_dir.z, move_step));
        cur_pos = &actor->pos;
        vec3_set(&next_pos, cur_pos->x + step_vel.x, cur_pos->y + step_vel.y, cur_pos->z + step_vel.z);
        G8EnemyActor_SetPos(actor, &next_pos);
        EnemyOzette_SealTurnToward(actor, &target_pos);
        dist_sq = OV025_FX_MUL(delta_vec.z, delta_vec.z) +
                  (OV025_FX_MUL(delta_vec.x, delta_vec.x) + OV025_FX_MUL(delta_vec.y, delta_vec.y));
        if (OV025_IS_TRUE(dist_sq < g_EnemyOzette_SealChaseStopRangeSq))
            done = 1;
    } else
        done = 1;
    if (state->timer > 0x5a000 || done)
        StageStateMachine_QueueDefault(state->ai_ctrl);
    state->timer += G8EnemyActor_GetSpeed(actor);
}
