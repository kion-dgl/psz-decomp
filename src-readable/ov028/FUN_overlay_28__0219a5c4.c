// FUN_overlay_28__0219a5c4 - readable. matched: src/ov028/FUN_overlay_28__0219a5c4.c
/* Return whether Bolix's target lies ahead within melee/uncurl squared range. */
#define OV_SELF_0219A5C4
#define OV028_ARM_MATH_PRAGMA
#include "psz_ov028.h"

int EnemyParu_BolixAiInAttackRange(EnemyParuBolixAi *ai, EnemyParuVec3 *to_tgt)
{
    int prev_flag = ai->just_attacked;
    EnemyParuVec3 fwd_vec;
    int dist_sq, out_of_range;
    long long dy, dx, dz;

    ai->just_attacked = 0;
    if (prev_flag == 1)
        return 0;
    G8EnemyActor_GetForward(ai->actor, &fwd_vec);
    if (Arm_VecDotV5(&fwd_vec, to_tgt) < 0)
        return 0;
    dy = to_tgt->y;
    dx = to_tgt->x;
    dz = to_tgt->z;
    dist_sq = OV028_FX_ROUND_SHIFT(dz * dz) + (OV028_FX_ROUND_SHIFT(dx * dx) + OV028_FX_ROUND_SHIFT(dy * dy));
    out_of_range = !(dist_sq <= g_EnemyParu_BolixAttackRangeSq);
    if (OV028_BOOL_NEZ(out_of_range))
        return 0;
    ai->just_attacked = 1;
    return 1;
}
