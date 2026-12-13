// FUN_overlay_25__02199afc - readable. matched: src/ov025/FUN_overlay_25__02199afc.c
/* Compute Frog hop velocity toward the target (or with random yaw jitter in mode 2 on normal frogs). */
#define OV_SELF_02199AFC
#include "psz_ov025.h"

void EnemyOzette_FrogStartHop(EnemyOzetteFrogActor *actor, int hop_mode)
{
    EnemyOzetteVec3 target_pos, actor_pos, delta_vec;
    int dt, step_len, speed_ratio, hop_frames, vel_scale;
    void *ai_ctrl = actor->ai_ctrl;
    unsigned short yaw, jitter;

    G8EnemyActor_GetForward(actor, &actor->hop_vel);
    yaw = actor->yaw;
    if (hop_mode == 2 && actor->variant == 0) {
        unsigned long long rng_next = g_EnemyOzette_RngState[1] * g_EnemyOzette_RngState[0] + g_EnemyOzette_RngState[2];
        g_EnemyOzette_RngState[0] = rng_next;
        jitter = OV_U16(((rng_next >> 32) * 0x2aaaULL) >> 32);
        jitter = OV_U16(jitter - 0x1555);
        yaw = OV_U16(yaw + jitter);
        Math_RotateVecY(&actor->hop_vel, jitter);
    } else if (EnemyOzette_FrogAiGetTargetPos(ai_ctrl, &target_pos)) {
        actor_pos = actor->pos;
        G10_Vec3Sub(&delta_vec, &target_pos, &actor_pos);
        actor->hop_vel = delta_vec;
        G8Vec3_NormalizeInPlace(&actor->hop_vel);
        yaw = AT1_FX_Atan2Idx(actor->hop_vel.x, actor->hop_vel.z);
    }
    actor->yaw = yaw;
    dt = G8EnemyActor_GetSpeed(actor);
    hop_frames = g_EnemyOzette_FrogHopStartFrame[5] - g_EnemyOzette_FrogHopStartFrame[0];
    Fx32_DivPtr(&speed_ratio, &g_EnemyOzette_FrogHopDist, &hop_frames);
    Fx32_MulToDst(&step_len, &speed_ratio, &dt);
    vel_scale = step_len;
    actor->hop_vel.x = OV025_FX_MUL_I(actor->hop_vel.x, vel_scale);
    actor->hop_vel.y = OV025_FX_MUL_I(actor->hop_vel.y, vel_scale);
    actor->hop_vel.z = OV025_FX_MUL_I(actor->hop_vel.z, vel_scale);
}
