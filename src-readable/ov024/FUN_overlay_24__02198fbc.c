// FUN_overlay_24__02198fbc - readable. matched: src/ov024/FUN_overlay_24__02198fbc.c
/* Turn the Lion toward a target up to a yaw limit and step forward along its facing vector. */
#define OV_SELF_02198FBC
#include "psz_ov024.h"

void EnemyGurhacia_LionActor_SteerAndMove(EnemyGurhaciaLionActor *actor,
                                          const EnemyGurhaciaVec3 *target,
                                          int move_speed,
                                          unsigned int turn_limit)
{
    EnemyGurhaciaVec3 origin;
    EnemyGurhaciaVec3 dir;
    EnemyGurhaciaVec3 vel;
    unsigned int cur_yaw;
    unsigned int desired;
    unsigned int diff;
    unsigned int turn_right;
    unsigned int tbl_idx;
    int scale;

    if (turn_limit) {
        origin = actor->pos;
        cur_yaw = actor->yaw;
        vec3_set(&dir, OV_INT(OV_U32(target->x) - OV_U32(origin.x)),
                 OV_INT(OV_U32(target->y) - OV_U32(origin.y)),
                 OV_INT(OV_U32(target->z) - OV_U32(origin.z)));
        dir.y = 0;
        if (dir.x || dir.y || dir.z)
            StageVec3_NormalizeHw(&dir, &dir);
        desired = FX_AcosIdx(dir.z);
        if (dir.x < 0)
            desired = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - desired);
        diff = OV_U16(cur_yaw - desired);
        turn_right = 0;
        if (diff >= ENEMY_GURHACIA_ANGLE_HALF) {
            diff = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - diff);
            turn_right = 1;
        }
        if (diff >= turn_limit) {
            if (turn_right)
                desired = OV_U16(cur_yaw + turn_limit);
            else
                desired = OV_U16(cur_yaw - turn_limit);
        }
        actor->yaw = OV_U16(desired);
    }
    if (move_speed) {
        tbl_idx = OV_U32(OV024_SINCOS_IDX(actor->yaw));
        vel.x = g_EnemyGurhacia_SinCosTable[tbl_idx];
        vel.y = 0;
        vel.z = g_EnemyGurhacia_SinCosTable[tbl_idx + 1];
        scale = move_speed;
        CurveSpline_ScaleVec3InPlace(&vel, &scale);
        EnemyGurhacia_LionActor_AddPositionDelta(actor, &vel);
    }
}
