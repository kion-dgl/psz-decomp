// FUN_overlay_20__0219a3ec - readable. matched: src/ov020/FUN_overlay_20__0219a3ec.c
/* Evaluate nearby player positions and angles to select a close-quarters attack. */
#define OV_SELF_0219A3EC
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_AiPickProximityAction(void *self, void *command) {
    void *owner = OV_VPTR_AT(self, 4), *stats;
    int threshold, x, z, i;
    unsigned short angle, yaw;
    BossReyburnVec3Union direction;
    BossReyburnRangeQueryCpp query1, query2, query3;

    if (!((OV_S32_AT(owner, 0xec) & 0x40) ? 1 : 0) && OV_S32_AT(self, 0x98) <= 0) {
        OV_S8_AT(command, 0) |= 1;
        OV_S8_AT(command, 1) = 1;
        return;
    }
    stats = EnemyResourceCache_GetHeaderParam(g_BossReyburn_EnemyResCache, OV_S8_AT(OV_VPTR_AT(OV_VPTR_AT(owner, 0x14), 0), 0));
    threshold = (int)(((long long)*OV_PTR(short *, stats) * 0x19a + 2048) >> 12);
    if (OV_S32_AT(self, 0xa8) >= threshold) {
        OV_S8_AT(command, 0) |= 1;
        if ((OV_S32_AT(owner, 0xec) & 0x40) ? 1 : 0) {
            OV_S8_AT(command, 1) = 14;
            OV_S8_AT(command, 0x10) = (signed char)FieldRand_Mod(2);
            OV_S8_AT(command, 0x12) = 1;
            OV_U16_AT(command, 0x22) = 0x222;
            OV_U16_AT(command, 0x20) = 90;
            OV_S32_AT(command, 4) = OV_S32_AT(self, 0xc0);
        } else
            OV_S8_AT(command, 1) = 8;
        x = FieldRand_Mod(0x6000) + 6144;
        z = FieldRand_Mod(0xa000) + 40960;
        {
            BossReyburnVec3Union *pos = (BossReyburnVec3Union *)(OV_CPTR(owner) + 56);
            if (pos->x > 0) x *= -1;
            if (pos->z > 0) z *= -1;
        }
        direction.x = -x;
        direction.y = 0;
        direction.z = -z;
        G8Vec3_NormalizeInPlace(&direction);
        angle = FX_AcosIdx(direction.z);
        if (direction.x < 0) angle = (unsigned short)(0x10000 - angle);
        OV_S32_AT(command, 0x24) = x;
        OV_S32_AT(command, 0x28) = z;
        OV_U16_AT(command, 0x2c) = angle;
        return;
    }
    if (OV_S32_AT(self, 0xac) >= 10) {
        OV_S8_AT(command, 0) |= 1;
        OV_S8_AT(command, 1) = 4;
        return;
    }
    threshold = (int)(((long long)*OV_PTR(short *, (OV_CPTR(owner) + 24)) * 0x333 + 2048) >> 12);
    if (OV_S32_AT(self, 0x9c) >= threshold) {
        OV_S8_AT(command, 0) |= 1;
        OV_U16_AT(command, 0x22) = 0x222;
        OV_U16_AT(command, 0x20) = 90;
        OV_S8_AT(command, 1) = 2;
        if ((OV_S32_AT(owner, 0xec) & 0x40) ? 1 : 0) OV_U16_AT(command, 8) = 240;
        else OV_U16_AT(command, 8) = 150;
        return;
    }
    if (!((OV_S32_AT(owner, 0xec) & 0x80) ? 1 : 0)) {
        for (i = 0; i <= 3; i++) {
            if (FieldActorMgr_FindSlot(g_BossReyburn_FieldActorMgr, i)) {
                yaw = OV_U16_AT(owner, 0x44);
                BossReyburn_RangeQueryInit(&query1);
                query1.pos = OV_PTR_AT(BossReyburnVec3Union, owner, 0x38);
                query1.yaw = yaw;
                query1.half_angle = 0x555;
                query1.flags |= 4;
                BossReyburn_RangeQuerySetMinDist(&query1, 0xc800);
                BossReyburn_RangeQuerySetMaxDist(&query1, 0x11800);
                query1.target_id = OV_S32_AT(self, 0xc0);
                if (TargetQuery_TestRangeCone(&query1)) {
                    OV_S8_AT(command, 0) |= 1;
                    OV_S8_AT(command, 1) = 5;
                    OV_S8_AT(command, 13) = 1;
                    OV_S32_AT(command, 4) = i;
                    return;
                }
            }
        }
        for (i = 0; i <= 3; i++) {
            if (FieldActorMgr_FindSlot(g_BossReyburn_FieldActorMgr, i)) {
                unsigned short yaw2 = OV_U16_AT(owner, 0x44);
                BossReyburn_RangeQueryInit(&query2);
                query2.pos = OV_PTR_AT(BossReyburnVec3Union, owner, 0x38);
                query2.yaw = yaw2;
                query2.half_angle = 0x471;
                query2.flags |= 4;
                BossReyburn_RangeQuerySetMinDist(&query2, 0x8000);
                BossReyburn_RangeQuerySetMaxDist(&query2, 0xa000);
                query2.target_id = OV_S32_AT(self, 0xc0);
                if (TargetQuery_TestRangeCone(&query2)) {
                    OV_S8_AT(command, 0) |= 1;
                    OV_S8_AT(command, 1) = 5;
                    OV_S8_AT(command, 12) = 1;
                    OV_S32_AT(command, 4) = i;
                    return;
                }
            }
        }
    }
    if ((OV_S32_AT(self, 0xbc) <= g_BossReyburn_ZeroFx) ? 1 : 0) {
        for (i = 0; i <= 3; i++) {
            if (FieldActorMgr_FindSlot(g_BossReyburn_FieldActorMgr, i)) {
                unsigned short yaw3 = OV_U16_AT(owner, 0x44);
                BossReyburn_RangeQueryInit(&query3);
                query3.pos = OV_PTR_AT(BossReyburnVec3Union, owner, 0x38);
                query3.yaw = yaw3;
                query3.half_angle = 0x2000;
                query3.flags |= 4;
                BossReyburn_RangeQuerySetMinDist(&query3, 0xf000);
                BossReyburn_RangeQuerySetMaxDist(&query3, 0x32000);
                query3.target_id = OV_S32_AT(self, 0xc0);
                if (TargetQuery_TestRangeCone(&query3)) {
                    OV_S8_AT(command, 0) |= 1;
                    OV_S8_AT(command, 1) = 6;
                    OV_U16_AT(command, 0x22) = 0x222;
                    OV_U16_AT(command, 0x20) = 90;
                    OV_S32_AT(command, 4) = i;
                    if ((OV_S32_AT(owner, 0xec) & 0x40) ? 1 : 0) {
                        if (!FieldRand_Mod(2)) {
                            OV_S8_AT(command, 1) = 15;
                            OV_S8_AT(command, 0x12) = 1;
                            OV_S8_AT(command, 0x13) = 1;
                            OV_S8_AT(command, 0x11) = 1;
                        } else {
                            OV_S8_AT(command, 0x12) = 3;
                            OV_S8_AT(command, 0x10) = 1;
                        }
                    } else if (!FieldRand_Mod(2))
                        OV_S8_AT(command, 0x12) = 1;
                    else {
                        OV_S8_AT(command, 0x10) = 1;
                        OV_S8_AT(command, 0x12) = 1;
                    }
                    return;
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
