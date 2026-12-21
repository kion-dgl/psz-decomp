// FUN_overlay_25__021996d4 - readable. matched: src/ov025/FUN_overlay_25__021996d4.c
/* Update the Seal spin-dash state: flip yaw after spin windup, dash forward on normal seals, and time out. */
#define OV_SELF_021996D4
#include "psz_ov025.h"

void EnemyOzette_SealSpinDashUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteSealActor *actor = OV_PTR(EnemyOzetteSealActor *, state->actor);

    if (state->timer == 1) {
        int trig_idx = OV025_SINCOS_IDX_SHIFT(actor->yaw);
        int move_step = ov025_fx_mul(G8EnemyActor_GetSpeed(actor), 0x19a);
        EnemyOzetteVec3 step_vec, next_pos;
        const EnemyOzetteVec3 *cur_pos;

        vec3_set(&step_vec,
                 ov025_fx_mul(g_EnemyOzette_SinCosTable[trig_idx], move_step),
                 0,
                 ov025_fx_mul(g_EnemyOzette_SinCosTable[trig_idx + 1], move_step));
        cur_pos = &actor->pos;
        vec3_set(&next_pos, cur_pos->x + step_vec.x, cur_pos->y + step_vec.y, cur_pos->z + step_vec.z);
        G8EnemyActor_SetPos(actor, &next_pos);
    }

    if (StageEvent_IsTrackEmpty(actor, 0)) {
        if (state->timer == 0) {
            actor->yaw += ENEMY_OZETTE_ANGLE_HALF;
            StageEvent_StartTrack(actor, 0, 2, ENEMY_OZETTE_FX_ONE, 0);
            if (OV025_IS_TRUE(actor->variant == 1))
                StageStateMachine_QueueDefault(state->ai_ctrl);
            else {
                state->timer = 1;
                state->extra = 0;
            }
        }
    } else if (state->timer == 1 && state->extra > 0x3c000)
        StageStateMachine_QueueDefault(state->ai_ctrl);

    state->extra += G8EnemyActor_GetSpeed(actor);
}
