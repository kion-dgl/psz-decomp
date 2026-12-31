// FUN_overlay_23__02198e38 - readable. matched: src/ov023/FUN_overlay_23__02198e38.c
/* Rotate the Booma yaw toward a target position within a turn rate. */
#define OV_SELF_02198E38
#define OV023_ARM_0205CC08
#define OV023_USE_VEC_NORMALIZE_CPP
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned int EnemyTower_BoomaTurnToward(char *actor_obj, const EnemyTowerVec3UnionCpp *target_pos, int turn_rate)
{
    EnemyTowerVec3UnionCpp origin_pos = *OV_PTR(EnemyTowerVec3UnionCpp *, actor_obj + 56);
    EnemyTowerVec3UnionCpp diff_vec(target_pos->x - origin_pos.x, target_pos->y - origin_pos.y, target_pos->z - origin_pos.z);
    unsigned short goal_yaw = FX_AcosIdx(Vec3Fx_CopyNormalize(diff_vec).z_val());
    if (Vec3Fx_CopyNormalize(diff_vec).x_val() < 0)
        goal_yaw = OV_U16(65536 - goal_yaw);
    unsigned short yaw_gap = OV_U16(goal_yaw - OV_U16_AT(actor_obj, 68));
    int is_reverse = 0;
    if (yaw_gap >= 32768) {
        yaw_gap = OV_U16(65536 - yaw_gap);
        is_reverse = 1;
    }
    int scaled_rate = OV023_FX_MUL_I(turn_rate, g_EnemyTower_SinCosTable[OV023_SINCOS_IDX(OV_U32(yaw_gap) >> 1)]);
    unsigned short yaw_step = OV023_FX_MUL_U16(scaled_rate, 182);
    yaw_step = OV023_FX_MUL_U16(yaw_step, G8EnemyActor_GetSpeed(actor_obj));
    if (yaw_step > yaw_gap)
        yaw_step = yaw_gap;
    if (is_reverse)
        goal_yaw = OV_U16(OV_U16_AT(actor_obj, 68) - yaw_step);
    else
        goal_yaw = OV_U16(yaw_step + OV_U16_AT(actor_obj, 68));
    OV_U16_AT(actor_obj, 68) = goal_yaw;
    return yaw_gap;
}

#ifdef __cplusplus
}
#endif
