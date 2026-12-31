// FUN_overlay_28__02199a9c - readable. matched: src/ov028/FUN_overlay_28__02199a9c.c
/* Walk Frunaked toward its target until the walk timer expires or stop distance is reached. */
#define OV_SELF_02199A9C
#define OV028_WALK_STOP_FX_CPP
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyParu_FrunakedWalkUpdate(EnemyParuFrunakedWalkStateCpp *state)
{
    int done = 0;
    EnemyParuActorPosCpp *actor = state->actor;
    EnemyParuVec3Cpp tgt_pos;
    if (EnemyParu_FrunakedAiGetTargetPos(state->ai_ctrl, &tgt_pos)) {
        EnemyParuVec3Cpp cur_pos = state->actor->pos;
        EnemyParuVec3Cpp to_tgt;
        vec3_set(&to_tgt, tgt_pos.x - cur_pos.x, tgt_pos.y - cur_pos.y, tgt_pos.z - cur_pos.z);
        int step_speed = ov028_fx_mul(G8EnemyActor_GetSpeed(actor), 205);
        EnemyParuVec3Cpp step_vel;
        EnemyParuVec3Cpp move_dir = to_tgt;
        if (move_dir.x || move_dir.y || move_dir.z)
            StageVec3_NormalizeHw(&move_dir, &move_dir);
        vec3_set(&step_vel, ov028_fx_mul(move_dir.x, step_speed), ov028_fx_mul(move_dir.y, step_speed), ov028_fx_mul(move_dir.z, step_speed));
        EnemyParuVec3Cpp next_pos;
        {
            const EnemyParuVec3Cpp *actor_pos = &actor->pos;
            vec3_set(&next_pos, actor_pos->x + step_vel.x, actor_pos->y + step_vel.y, actor_pos->z + step_vel.z);
        }
        G8EnemyActor_SetPos(actor, &next_pos);
        EnemyParu_FrunakedTurnTowardTarget(actor, &tgt_pos, 0xa000);
        EnemyParuFxCpp dist_sq(ov028_fx_mul(to_tgt.z, to_tgt.z) + (ov028_fx_mul(to_tgt.x, to_tgt.x) + ov028_fx_mul(to_tgt.y, to_tgt.y)));
        if (dist_sq < g_EnemyParu_FrunakedWalkStopDistSq)
            done = 1;
    } else
        done = 1;
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        if (state->elapsed > state->duration || done)
            StageStateMachine_QueueDefault(state->ai_ctrl);
        else
            StageEvent_StartTrack(actor, 0, 3, ENEMY_PARU_FX_ONE, 0);
    }
    state->elapsed += G8EnemyActor_GetSpeed(actor);
}

#ifdef __cplusplus
}
#endif
