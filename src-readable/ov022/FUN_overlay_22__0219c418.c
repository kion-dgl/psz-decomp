// FUN_overlay_22__0219c418 - readable. matched: src/ov022/FUN_overlay_22__0219c418.c
/* Steer Mobius's swooping dive charge across the arena with trail and bolt bursts. */
#define OV_SELF_0219C418
#include "psz_ov022.h"

void BossMech_MobiusStateDiveUpdate(void *self) {
    int frame, random1, random2;
    BossMechVec3 v1, v2, v3, v5, v4;
    if (!(g_BossMech_MobiusInitFlags[5] & 1)) {
        g_BossMech_MobiusStaticData[3] = 0xd55;
        g_BossMech_MobiusInitFlags[5] |= 1;
    }
    frame = OV_S32_AT(self, 0x48);
    if (frame <= 6)
        OV_U16_AT(self, 0x28) += BossMech_AngleDelta(OV_U16_AT(self, 0x28), 0xf400) / 2; else if (frame >= 7 && frame <= 24) {
        int z = OV_S8_AT(self, 0x5d) * 4096;
        v1.x = OV_S8_AT(self, 0x5c) * 4096;
        v1.y = 6144;
        v1.z = z;
        Vec3U32_SubAssign(&v1, &BOSSMECH_VEC3_AT(self, 0x10));
        G8Vec3_NormalizeInPlace(&v1);
        G8Vec3_ScaleByFx(&v1, &g_BossMech_MobiusDiveTurn);
        G10_Vec3AddInPlace(&BOSSMECH_VEC3_AT(self, 0x10), &v1);
    } else if (frame >= 25 && frame <= 174) {
        v2.x = OV_S8_AT(self, 0x5c) * 4096;
        v2.y = 6144;
        v2.z = OV_S8_AT(self, 0x5d) * 4096;
        BOSSMECH_VEC3_AT(self, 0x10) = v2;
        BossMech_SubSetHitFlags(self, 1);
    } else if (frame >= 175 && frame <= 189) {
        random1 = FieldRand_Mod(2048);
        random2 = FieldRand_Mod(2048);
        OV_U16_AT(self, 0x28) += (unsigned short)(random1 - 1024);
        OV_U16_AT(self, 0x2c) += (unsigned short)(random2 - 1024);
        if (!(g_BossMech_MobiusInitFlags[4] & 1)) {
            g_BossMech_MobiusStaticData[2] = 0x111;
            g_BossMech_MobiusInitFlags[4] |= 1;
        }
        vec3_set(&v3, -OV_S32_AT(self, 0x10), -OV_S32_AT(self, 0x14), -OV_S32_AT(self, 0x18));
        G8Vec3_NormalizeInPlace(&v3);
        G8Vec3_ScaleByFx(&v3, &g_BossMech_MobiusDiveSpeed);
        G10_Vec3AddInPlace(&BOSSMECH_VEC3_AT(self, 0x10), &v3);
        vec3_set(&v4,
            (int)(((long long)v3.x * 8192 + 2048) >> 12),
            (int)(((long long)v3.y * 8192 + 2048) >> 12),
            (int)(((long long)v3.z * 8192 + 2048) >> 12));
        BOSSMECH_VEC3_AT(self, 0x1c) = v4;
    } else if (frame >= 190 && frame <= 219) {
        OV_U16_AT(self, 0x28) += BossMech_AngleDelta(OV_U16_AT(self, 0x28), 0) / 2;
        OV_U16_AT(self, 0x2c) += BossMech_AngleDelta(OV_U16_AT(self, 0x2c), 0) / 2;
        OV_S32_AT(self, 0x20) -= 33;
        G10_Vec3AddInPlace(&BOSSMECH_VEC3_AT(self, 0x10), &BOSSMECH_VEC3_AT(self, 0x1c));
        if (OV_S32_AT(self, 0x14) < 0) {
            OV_S32_AT(self, 0x14) = 0;
            OV_S32_AT(self, 0x20) = (int)(((long long)OV_S32_AT(self, 0x20) * -3072 + 2048) >> 12);
        }
    }
    BossMech_SubSetTransform(self, &BOSSMECH_VEC3_AT(self, 0x10), OV_U16_AT(self, 0x28), OV_U16_AT(self, 0x2a), OV_U16_AT(self, 0x2c));
    if (OV_S32_AT(self, 0x48) == 7)
        BossMech_SubAllocCollider(self, 7, 0);
    else if (OV_S32_AT(self, 0x48) == 24)
        BossMech_SubReleaseCollider(self);
    if (BossMech_SubHasCollider(self) == 1)
        BossMech_SubSetColliderXZ(self, OV_S32_AT(self, 0x10), OV_S32_AT(self, 0x18));
    if (OV_S32_AT(self, 0x48) >= 0 && OV_S32_AT(self, 0x48) <= 24) {
        BossMech_SubPlaySfxSelf(self, 0);
        if (OV_S32_AT(self, 0x48) % 6 == 0)
            BossMech_SubSpawnEffect(self, 0, 0, &BOSSMECH_VEC3_AT(self, 0x10));
    } else if (OV_S32_AT(self, 0x48) == 25)
        BossMech_SubPlayCueSelf(self, 1);
    if (OV_S32_AT(self, 0x48) >= 25 && OV_S32_AT(self, 0x48) <= 174) {
        if (OV_S32_AT(self, 0x68) == g_InvalidPropHandle) {
            v5 = BOSSMECH_VEC3_AT(self, 0x10);
            if (!(g_BossMech_MobiusInitFlags[3] & 1)) {
                g_BossMech_MobiusStaticData[15] = 0;
                g_BossMech_MobiusStaticData[16] = 2048;
                g_BossMech_MobiusStaticData[17] = -2048;
                g_BossMech_MobiusInitFlags[3] |= 1;
            }
            BossMech_SubGetJointOffsetPos(self, 12, &v5, &g_BossMech_MobiusDiveStartPos);
            OV_S32_AT(self, 0x68) = BossMech_SubSpawnEffect(self, 18, 1, &v5);
            BossMech_SubSetEffectBit(self, OV_S32_AT(self, 0x68), 16, 1);
            if (!(g_BossMech_MobiusInitFlags[2] & 1)) {
                g_BossMech_MobiusStaticData[18] = 12288;
                g_BossMech_MobiusStaticData[19] = 12288;
                g_BossMech_MobiusStaticData[20] = 12288;
                g_BossMech_MobiusInitFlags[2] |= 1;
            }
            BossMech_SubSetEffectScale(self, OV_S32_AT(self, 0x68), &g_BossMech_MobiusDiveEndPos);
        }
    } else if (OV_S32_AT(self, 0x68) != g_InvalidPropHandle)
        BossMech_SubReleaseEffect(self, &OV_S32_AT(self, 0x68));
    if (OV_S32_AT(self, 0x48) >= 219) {
        OV_U16_AT(self, 0x28) = 0;
        OV_U16_AT(self, 0x2c) = 0;
        BossMech_MobiusSetState(self, 9, 0);
    }
}
