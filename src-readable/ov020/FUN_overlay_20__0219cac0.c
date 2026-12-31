// FUN_overlay_20__0219cac0 - readable. matched: src/ov020/FUN_overlay_20__0219cac0.c
/* Update lateral path offset tracking relative to the arena center during flyby. */
#define OV_SELF_0219CAC0
#define OV020_FX_OP_FUNCS
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_AerialFlybyUpdateOffset(BossReyburnFlybyState *self) {
    BossReyburnFlybyOwner *owner = self->owner;
    Fx32_MulInPlace_Fx(&self->vel, &g_BossReyburn_FlybyVelScaleSym);
    BossReyburnFx amount = g_BossReyburn_FlybyParams_Fx[1];
    const BossReyburnFlybyVec *owner_pos = &owner->pos;
    unsigned short angle = owner->angle;
    BossReyburnFlybyVec target;
    BossReyburn_AerialFlybyGetCenterPos(self, &target);
    angle = PartyCam_CalcRelativeYaw(owner_pos, angle, &target);
    BossReyburnFx mag;
    BossReyburnFx sine(g_BossReyburn_SinCosTable[2 * (angle >> 4)]);
    Fx32_AbsToDst_Fx(&mag, &sine);
    Fx32_MulInPlace_Fx(&amount, &mag);
    if ((target.z - owner_pos->z) < g_BossReyburn_ZeroFx)
        self->vel -= amount;
    else
        self->vel += amount;
    BossReyburnFx abs_vel;
    Fx32_AbsToDst_Fx(&abs_vel, &self->vel);
    if (abs_vel > self->max_vel)
        self->vel = (self->vel > g_BossReyburn_ZeroFx) ? self->max_vel : -self->max_vel;
    self->offset.z += self->vel;
    BossReyburn_FlightSetPathOffset(owner, &self->offset);
}

#ifdef __cplusplus
}
#endif
