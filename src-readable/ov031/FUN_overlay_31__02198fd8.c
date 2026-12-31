// FUN_overlay_31__02198fd8 - readable. matched: src/ov031/FUN_overlay_31__02198fd8.c
/* Compute the next interpolated yaw angle during a Blade turn. */
#define OV_SELF_02198FD8
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
unsigned short BossMother_BladeTurnCalcYaw(BossMotherTurnState *state)
{
    unsigned short heading, delta;
    unsigned int step;
    int reverse, quotient, numerator;

    if (OV031_CPP_BOOL_NZ(g_BossMother_ZeroFx >= state->duration))
        return state->target_yaw;
    reverse = 0;
    heading = OV_PTR(BossMotherBladeActor *, state->actor)->yaw;
    delta = state->target_yaw - heading;
    if (delta > BOSS_MOTHER_ANGLE_HALF) {
        delta = BOSS_MOTHER_ANGLE_FULL - delta;
        reverse = 1;
    }
    numerator = OV_S32(delta) << 12;
    Fx32_DivPtr(&quotient, &numerator, &state->duration);
    step = (OV_U32(quotient) << 4) >> 16;
    if (reverse == 1)
        heading -= step;
    else
        heading += step;
    return heading;
}
#ifdef __cplusplus
}
#endif
