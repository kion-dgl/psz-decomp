// FUN_overlay_28__0219acb8 - readable. matched: src/ov028/FUN_overlay_28__0219acb8.c
/* Compute a clamped parabolic ease-out envelope in fixed-point over an animation duration. */
#define OV_SELF_0219ACB8
#include "psz_ov028.h"

void EnemyParu_IzmaelaCalcEaseEnvelope(int *out_scale, void *actor, const int *elapsed_ptr, const int *duration_ptr)
{
    int scaled_time, half_dur, base_dt, two_fx, norm_sq, neg_sq, delta_pos, delta_neg, half_sq;

    base_dt = G9AnimSys_GetBaseDelta(actor);
    Fx32_MulToDst(&scaled_time, elapsed_ptr, &base_dt);
    two_fx = ENEMY_PARU_FX_TWO;
    Fx32_DivPtr(&half_dur, duration_ptr, &two_fx);
    delta_neg = half_dur - scaled_time;
    delta_pos = scaled_time - half_dur;
    Fx32_MulToDst(&neg_sq, &delta_pos, &delta_neg);
    Fx32_MulToDst(&half_sq, &half_dur, &half_dur);
    Fx32_DivPtr(&norm_sq, &neg_sq, &half_sq);
    *out_scale = norm_sq + ENEMY_PARU_FX_ONE;
    if (*out_scale < 0)
        *out_scale = 0;
}
