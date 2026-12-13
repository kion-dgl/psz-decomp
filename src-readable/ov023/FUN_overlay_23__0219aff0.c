// FUN_overlay_23__0219aff0 - readable. matched: src/ov023/FUN_overlay_23__0219aff0.c
/* Interpolate Mother yaw and forward motion during spiral spin. */
#define OV_SELF_0219AFF0
#include "psz_ov023.h"

#pragma opt_propagation off

static inline int ov023_spin_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL(lhs, rhs);
}

void EnemyTower_MotherSpinStepMove(int *state_obj)
{
    char *actor_obj = OV_PTR(char *, state_obj[1]);
    int lerp_ratio, sin_factor, is_fwd, in_range;
    unsigned short start_yaw, yaw_delta, cur_yaw;

    state_obj[6] += G8EnemyActor_GetSpeed(actor_obj);
    in_range = (state_obj[6] <= g_EnemyTower_MotherSpinSpeed);
    if (in_range) {
        int *ratio_ptr;
        Fx32_DivPtr(&lerp_ratio, state_obj + 6, g_EnemyTower_MotherSpinParamRaw);
        ratio_ptr = &lerp_ratio;
        start_yaw = OV_PTR(unsigned short *, state_obj)[10];
        cur_yaw = OV_U16(ov023_spin_fx_mul(*ratio_ptr, 0x4000));
        sin_factor = g_EnemyTower_SinCosTable[OV023_SINCOS_IDX(cur_yaw)];
        yaw_delta = OV_PTR(unsigned short *, state_obj)[11] - start_yaw;
        is_fwd = 1;
        if (yaw_delta >= 0x8000) {
            yaw_delta = 0x10000 - yaw_delta;
            is_fwd = 0;
        }
        if (is_fwd)
            cur_yaw = start_yaw + OV023_FX_ROUND_SHIFT_LL(OV_S64(sin_factor) * OV_U32(yaw_delta));
        else
            cur_yaw = start_yaw - OV023_FX_ROUND_SHIFT_LL(OV_S64(sin_factor) * OV_U32(yaw_delta));
        OV_U16_AT(actor_obj, 68) = cur_yaw;
    }
}
