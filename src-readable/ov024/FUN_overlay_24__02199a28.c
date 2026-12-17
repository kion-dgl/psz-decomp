// FUN_overlay_24__02199a28 - readable. matched: src/ov024/FUN_overlay_24__02199a28.c
/* Update Lion walk state: modulate turn rate and walk speed by distance to target. */
#define OV_SELF_02199A28
#include "psz_ov024.h"

void EnemyGurhacia_LionWalkState_Update(EnemyGurhaciaStateBase *state)
{
    EnemyGurhaciaVec3 target, diff, norm;
    EnemyGurhaciaLionActor *actor = OV_PTR(EnemyGurhaciaLionActor *, state->actor);
    int move_speed, dist_sq, ratio, scaled, frame_dt;
    unsigned short turn_rate;

    if (!EnemyGurhacia_LionAi_GetTargetPos(state->ai_ctrl, &target))
        return;
    {
        const EnemyGurhaciaVec3 *cur_pos = &actor->pos;
        int dx = target.x - actor->pos.x;
        int dy = target.y - cur_pos->y;
        int dz = target.z - cur_pos->z;
        diff.x = dx;
        diff.y = dy;
        diff.z = dz;
        dist_sq = OV024_FX_SQ(dz) + (OV024_FX_SQ(dx) + OV024_FX_SQ(dy));
    }
    norm = diff;
    if (norm.x || norm.y || norm.z)
        StageVec3_NormalizeHw(&norm, &norm);
    FX_AcosIdx(norm.z);
    move_speed = 205;
    turn_rate = 63;
    if (!(g_EnemyGurhacia_LionWalkInitGuard[1] & 1u)) {
        g_EnemyGurhacia_LionWalkRangeThresholds[1] = 0x64000;
        g_EnemyGurhacia_LionWalkInitGuard[1] |= 1u;
    }
    if (dist_sq < g_EnemyGurhacia_LionWalkRangeThresholds[1]) {
        ratio = AT1_FX_Div(g_EnemyGurhacia_LionWalkRangeThresholds[1] - dist_sq,
                           g_EnemyGurhacia_LionWalkRangeThresholds[1]);
        scaled = OV024_FX_MUL(ratio, 0x4000) + ENEMY_GURHACIA_FX_ONE;
        turn_rate = OV024_FX_MUL_U16(scaled, 63);
    }
    if (!(g_EnemyGurhacia_LionWalkInitGuard[0] & 1u)) {
        g_EnemyGurhacia_LionWalkRangeThresholds[0] = 0x10000;
        g_EnemyGurhacia_LionWalkInitGuard[0] |= 1u;
    }
    if (dist_sq < g_EnemyGurhacia_LionWalkRangeThresholds[0]) {
        ratio = AT1_FX_Div(g_EnemyGurhacia_LionWalkRangeThresholds[0] - dist_sq,
                           g_EnemyGurhacia_LionWalkRangeThresholds[0]);
        scaled = ENEMY_GURHACIA_FX_ONE - OV024_FX_MUL(ratio, 0x555);
        move_speed = OV024_FX_MUL(scaled, 205);
    }
    frame_dt = G8EnemyActor_GetSpeed(actor);
    EnemyGurhacia_LionActor_SteerAndMove(actor, &target,
                                         OV024_FX_MUL(move_speed, frame_dt),
                                         OV024_FX_MUL_U16(turn_rate, frame_dt));
}
