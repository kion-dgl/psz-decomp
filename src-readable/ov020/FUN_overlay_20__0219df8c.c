// FUN_overlay_20__0219df8c - readable. matched: src/ov020/FUN_overlay_20__0219df8c.c
/* Advance the tracking meteor trail across valid floor tiles and spawn flame pillars. */
#define OV_SELF_0219DF8C
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_MeteorCtrlUpdate(void *actor) {
    void *state = OV_VPTR_AT(actor, 0xe0);
    if (OV_S32_AT(state, 0x1c) == 0) return;
    BossReyburnVec3 lateral, target, direction, velocity, spawn;
    int delta = G8EnemyActor_GetSpeed(actor);
    OV_S32_AT(state, 0x14) -= delta;
    OV_S32_AT(state, 0x18) += delta;
    if ((OV_S32_AT(state, 0x14) <= g_BossReyburn_ZeroFx) ? 1 : 0) {
        OV_S32_AT(state, 0x14) = OV_S32_AT(state, 0x24);
        unsigned short yaw = (unsigned short)(OV_U16_AT(state, 0xc) + 16384);
        int index = (yaw >> 4) * 2;
        lateral.x = g_BossReyburn_SinCosTable[index];
        lateral.y = 0;
        lateral.z = g_BossReyburn_SinCosTable[index + 1];
        int high = OV_S32_AT(state, 0x28) / 2;
        int low = (-OV_S32_AT(state, 0x28)) / 2;
        int offset;
        SaveUtil_RandInRange(&offset, &low, &high);
        CurveSpline_ScaleVec3InPlace(&lateral, &offset);
        vec3_set(&spawn, OV_S32_AT(state, 0) + lateral.x, OV_S32_AT(state, 4) + lateral.y, OV_S32_AT(state, 8) + lateral.z);
        BossReyburn_FlamePillarSpawn(actor, &spawn, OV_S32_AT(state, 0x20));
    }
    if (G10_ActorGetWorldPos(OV_S32_AT(state, 0x10), &target)) {
        G10_Vec3Sub(&direction, &target, &OV020_VEC3_AT(state, 0));
        direction.y = 0;
        if (BossReyburn_Vec3MagSqFx(&direction) > 0) {
            G8Vec3_NormalizeInPlace(&direction);
            unsigned short desired = FX_AcosIdx(direction.z);
            if (direction.x < 0) desired = (unsigned short)(0x10000 - desired);
            unsigned short yaw = OV_U16_AT(state, 0xc);
            unsigned short difference = (unsigned short)(desired - yaw);
            int positive = 1;
            if (difference >= 0x8000) {
                difference = (unsigned short)(0x10000 - difference);
                positive = 0;
            }
            unsigned short step = (unsigned short)(((long long)OV_U16_AT(state, 0x30) * delta + 2048) >> 12);
            if (difference >= step) {
                if (positive) desired = (unsigned short)(yaw + step); else desired = (unsigned short)(yaw - step);
            }
            OV_U16_AT(state, 0xc) = desired;
        }
    }
    int index = (OV_U16_AT(state, 0xc) >> 4) * 2;
    velocity.x = g_BossReyburn_SinCosTable[index];
    velocity.y = 0;
    velocity.z = g_BossReyburn_SinCosTable[index + 1];
    int speed;
    Fx32_MulToDst(&speed, &OV_S32_AT(state, 0x2c), &delta);
    CurveSpline_ScaleVec3InPlace(&velocity, &speed);
    OV_S32_AT(state, 0) += velocity.x;
    OV_S32_AT(state, 4) += velocity.y;
    OV_S32_AT(state, 8) += velocity.z;
    if (((OV_S32_AT(state, 0x18) >= g_BossReyburn_MeteorParams[3]) ? 1 : 0) || !G10_FloorCheckValid(&OV020_VEC3_AT(state, 0), 0x100))
        BossReyburn_MeteorCtrlReset(state);
}

#ifdef __cplusplus
}
#endif
