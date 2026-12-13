// FUN_overlay_29__02199598 - readable. matched: src/ov029/FUN_overlay_29__02199598.c
/* Evaluate clamped parabolic speed easing curve for Korse strafe motion. */
#define OV_SELF_02199598
#include "psz_ov029.h"

void EnemyArca_KorseEvalParabolaEase(int *out_ease, void *actor, const int *elapsed_time, const int *duration)
{
    int scaled_time, half_dur, anim_dt, two_fx, ratio, prod, pos_off, neg_off, half_sq;

    anim_dt = G9AnimSys_GetBaseDelta(actor);
    Fx32_MulToDst(&scaled_time, elapsed_time, &anim_dt);
    two_fx = ENEMY_ARCA_FX_TWO;
    Fx32_DivPtr(&half_dur, duration, &two_fx);
    neg_off = half_dur - scaled_time;
    pos_off = scaled_time - half_dur;
    Fx32_MulToDst(&prod, &pos_off, &neg_off);
    Fx32_MulToDst(&half_sq, &half_dur, &half_dur);
    Fx32_DivPtr(&ratio, &prod, &half_sq);
    *out_ease = ratio + ENEMY_ARCA_FX_ONE;
    if (*out_ease < 0)
        *out_ease = 0;
}
