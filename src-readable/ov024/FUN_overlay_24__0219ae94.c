// FUN_overlay_24__0219ae94 - readable. matched: src/ov024/FUN_overlay_24__0219ae94.c
/* Return 1 if the Vulture did not just swoop and the target lies within swoop range. */
#define OV_SELF_0219AE94
#include "psz_ov024.h"

int EnemyGurhacia_VultureAi_CanSwoopTarget(EnemyGurhaciaVultureAi *ai_ctrl, const EnemyGurhaciaVec3 *delta)
{
    int prev_swoop = ai_ctrl->did_swoop;
    long long zz, xx, yy;
    int dz_sq, dx_sq, dy_sq, dist_sq;

    ai_ctrl->did_swoop = 0;
    if (prev_swoop == 1)
        return 0;
    zz = OV_S64(delta->z) * delta->z;
    xx = OV_S64(delta->x) * delta->x;
    yy = OV_S64(delta->y) * delta->y;
    dz_sq = OV_S32((zz + ENEMY_GURHACIA_FX_HALF) >> 12);
    dx_sq = OV_S32((xx + ENEMY_GURHACIA_FX_HALF) >> 12);
    dy_sq = OV_S32((yy + ENEMY_GURHACIA_FX_HALF) >> 12);
    dist_sq = dz_sq + (dx_sq + dy_sq);
    if (OV024_ENUM_BOOL(dist_sq > g_EnemyGurhacia_VultureSwoopRangeSq))
        return 0;
    ai_ctrl->did_swoop = 1;
    return 1;
}
