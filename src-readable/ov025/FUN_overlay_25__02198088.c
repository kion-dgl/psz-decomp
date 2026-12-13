// FUN_overlay_25__02198088 - readable. matched: src/ov025/FUN_overlay_25__02198088.c
/* Update the Roc circling state: steer around the target within inner/outer radii, accelerate, and time out. */
#define OV_SELF_02198088
#define OV025_ROC_ORBIT_FIXED
#define OV025_ZERO_FX_FIXED
#include "psz_ov025.h"

#pragma block_assign on
#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void EnemyOzette_RocCircleUpdate(EnemyOzetteRocCircleState *state)
{
    EnemyOzetteRocAi *ai_ctrl = state->ai_ctrl;
    EnemyOzetteRocActor *actor = state->actor;
    EnemyOzetteVec3 target_pos;

    if (EnemyOzette_RocAiGetTargetPos(ai_ctrl, &target_pos) == 1) {
        EnemyOzetteVec3 actor_pos = actor->pos;
        EnemyOzetteFixed dist_sq;
        int dy = OV025_VOLATILE_S32(target_pos.y) - actor_pos.y;
        int dz = OV025_VOLATILE_S32(target_pos.z) - actor_pos.z;
        int dx = target_pos.x - actor_pos.x;
        long long zz = OV_S64(dz) * dz;
        long long xx = OV_S64(dx) * dx;
        long long yy = OV_S64(dy) * dy;
        dist_sq.value = OV025_FX_ROUND_SHIFT(zz) +
                        (OV025_FX_ROUND_SHIFT(xx) + OV025_FX_ROUND_SHIFT(yy));
        EnemyOzetteFixed outer_sq;
        Fx32_MulToDst(&outer_sq, &g_EnemyOzette_RocOrbitOuterRadius, &g_EnemyOzette_RocOrbitOuterRadius);
        if (dist_sq > outer_sq)
            EnemyOzette_RocTurnToward(actor, &target_pos, 0x300, 0);
        else {
            unsigned short turn_offset = 0;
            EnemyOzetteFixed inner_sq;
            Fx32_MulToDst(&inner_sq, &g_EnemyOzette_RocOrbitInnerRadius, &g_EnemyOzette_RocOrbitInnerRadius);
            if (dist_sq > inner_sq) {
                EnemyOzetteFixed dist_len;
                BattleKnockback_ScaleValue(&dist_len, &dist_sq);
                turn_offset += ((dist_len.value - g_EnemyOzette_RocOrbitRadiiArr[1].value) << 14) /
                               (g_EnemyOzette_RocOrbitRadiiArr[0].value - g_EnemyOzette_RocOrbitRadiiArr[1].value);
            }
            unsigned short orbit_angle = 0;
            if (state->orbit_dir == 1)
                orbit_angle += 0x4400 - turn_offset;
            else
                orbit_angle += 0xbc00 + turn_offset;
            EnemyOzette_RocTurnToward(actor, &target_pos, 0x300, orbit_angle);
        }
    }
    EnemyOzette_RocAccelerate(actor);
    if (g_EnemyOzette_ZeroFx >= state->timer) {
        ai_ctrl->next_action = 0;
        StageStateMachine_QueueDefault(ai_ctrl);
    }
    state->timer.value -= G8EnemyActor_GetSpeed(actor);
}

#ifdef __cplusplus
}
#endif
