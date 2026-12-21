// FUN_overlay_22__02198b54 - readable. matched: src/ov022/FUN_overlay_22__02198b54.c
/* Aim and launch a spread of projectile orbs from a core joint toward a target player. */
#define OV_SELF_02198B54
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_CoreFireOrbBarrage(unsigned char *self, int slot, int id) {
    BossMechCppVec3 position;
    unsigned short angle;
    if (BossMech_SubGetJointPosYaw(self, slot, &position, &angle) != 1)
        return;
    BossMechCppVec3 direction = g_ZeroVec3Const;
    unsigned char *target = OV_PTR(unsigned char *, BossMech_FindActivePlayer(OV_S8_AT(self, 333), 1));
    if (target) {
        int tx = 0;
        int tz = 0;
        switch (g_DifficultyState[13]) {
        case 0:
            tx = *(int *)(target + 156);
            tz = *(int *)(target + 164);
            break;
        case 1:
            tx = (*(int *)(target + 156) + *(int *)(target + 180)) / 2;
            tz = (*(int *)(target + 164) + *(int *)(target + 188)) / 2;
            break;
        case 2:
            tx = *(int *)(target + 180);
            tz = *(int *)(target + 188);
            break;
        }
        int jx = FieldRand_Mod(0x4000) - 0x2000;
        int jz = FieldRand_Mod(0x4000) - 0x2000;
        direction.x = jx + (tx - position.x);
        direction.y = -position.y;
        direction.z = jz + (tz - position.z);
        unsigned short aim = AT1_FX_Atan2Idx(direction.x, direction.z);
        int turn = BossMech_AngleDelta(*OV_PTR(unsigned short *, (self + 42)), aim);
        int clamp;
        if (turn < -0x2000)
            clamp = -0x2000;
        else if (turn > 0x2000)
            clamp = 0x2000;
        else
            clamp = 0;
        if (clamp) {
            int length = UiV6_Fx32Sqrt(BossMech_FxMul(direction.x, direction.x) + BossMech_FxMul(direction.z, direction.z));
            int idx = ((unsigned short)(*OV_PTR(unsigned short *, (self + 42)) + clamp) >> 4) * 2;
            direction.x = BossMech_FxMul(length, g_SinCosTable[idx]);
            direction.z = BossMech_FxMul(length, g_SinCosTable[idx + 1]);
        }
    }
    if (VecFx32_LengthV5(&direction) <= 41) {
        int idx = (*OV_PTR(unsigned short *, (self + 42)) >> 4) * 2;
        direction.x = BossMech_FxMul(g_SinCosTable[idx], 0xf000);
        direction.y = -position.y;
        idx = (*OV_PTR(unsigned short *, (self + 42)) >> 4) * 2;
        direction.z = BossMech_FxMul(g_SinCosTable[idx + 1], 0xf000);
    }
    G8Vec3_NormalizeInPlace(&direction);
    int scale = 0x1000;
    CurveSpline_ScaleVec3InPlace(&direction, &scale);
    BossMechOrbRequest request;
    request.kind = 2;
    request.id = -1;
    vec3_set(&request.position, 0, 0, 0);
    vec3_set(&request.direction, 0, 0, 0);
    request.count = 10;
    request.scale = 0;
    if (id != 9 && id == 10)
        request.kind = 0;
    else
        request.kind = 1;
    request.id = id;
    request.position = position;
    request.direction = direction;
    request.scale = 0x3000;
    BossMech_OrbProjSpawn(*OV_PTR(void **, (self + 4)), &request);
}

#ifdef __cplusplus
}
#endif
