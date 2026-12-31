// FUN_overlay_20__0219ab24 - readable. matched: src/ov020/FUN_overlay_20__0219ab24.c
/* Integrate airborne death gravity fall until ground impact, then start ground death. */
#define OV_SELF_0219AB24
#include "psz_ov020.h"
#pragma opt_propagation off

void BossReyburn_DeathUpdateAirFall(void *self) {
    void *actor = OV_VPTR_AT(self, 4);
    BossReyburnVec3 position;
    int delta = G8EnemyActor_GetSpeed(actor);
    int height, vertical, gravity, time, absolute;
    BossReyburnVec3 *velocity = &OV020_VEC3_AT(self, 0x14);
    int dx, dy, dz;
    unsigned b;
    CurveSpline_ScaleVec3InPlace(velocity, &g_BossReyburn_DeathAirDragFx);
    Fx32_MulToDst(&gravity, &g_BossReyburn_DeathGravityFx, &delta);
    velocity->y -= gravity;
    b = (VecFx32_LengthV5(velocity) > g_BossReyburn_DeathParams[5]);
    if (b) {
        if (velocity->x || velocity->y || velocity->z) StageVec3_NormalizeHw(velocity, velocity);
        CurveSpline_ScaleVec3InPlace(velocity, &g_BossReyburn_DeathFallDragFx);
    }
    position = OV020_VEC3_AT(actor, 0x38);
    dz = (int)(((long long)velocity->z * delta + 2048) >> 12);
    dy = (int)(((long long)velocity->y * delta + 2048) >> 12);
    dx = (int)(((long long)velocity->x * delta + 2048) >> 12);
    position.x += dx;
    position.y += dy;
    position.z += dz;
    height = position.y;
    switch (OV_S32_AT(self, 0x10)) {
    case 0:
        b = ((OV_S32_AT(actor, 0xec) & 8) != 0);
        if (b) {
            vertical = velocity->y;
            b = (vertical < g_BossReyburn_ZeroFx);
            if (b) {
                Fx32_AbsToDst(&absolute, &vertical);
                Fx32_DivPtr(&time, &height, &absolute);
                b = (time <= g_BossReyburn_DeathParams[2]);
                if (b) {
                    StageEvent_StartTrack(actor, 0, 8, 0x1000, 0);
                    OV_S32_AT(self, 0x10) = 1;
                }
            }
        } else {
            b = (height <= g_BossReyburn_DeathInitGuards[2]);
            if (b) OV_S32_AT(actor, 0x94) |= 0x10000;
        }
        break;
    case 1:
        b = (position.y < g_BossReyburn_ZeroFx);
        if (b) position.y = g_BossReyburn_ZeroFx;
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            OV_S32_AT(actor, 0xec) &= ~0x10;
            OV_S32_AT(actor, 0xec) &= ~0x20;
            BossReyburn_DeathBeginGround(self);
            OV_S32_AT(self, 0xc) = 1;
        }
        break;
    }
    OV020_VEC3_AT(actor, 0x38) = position;
}
