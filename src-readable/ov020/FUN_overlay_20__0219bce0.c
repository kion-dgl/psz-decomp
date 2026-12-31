// FUN_overlay_20__0219bce0 - readable. matched: src/ov020/FUN_overlay_20__0219bce0.c
/* Integrate active fireball trajectories, ground/arena impacts, and collider/effect sync. */
#define OV_SELF_0219BCE0
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_FireballPoolUpdate(char *self)
{
    int i = 0;
    unsigned short difference;
    bool positive;
    unsigned short turn;
    int sentinel = g_BossReyburn_InvalidHandleB;

    for (; i < 6; i++) {
        char *record = *OV_PTR(char **, (self + 216)) + 72 * i;
        if (OV020_IS_NONZERO(OV_BOOL_TEST(OV020_IS_NONZERO(OV020_VOL_S32_PTR_AT(record, 60))))) {
            switch (OV_S32_AT(record, 60)) {
            case 1:
                {
                    int invalid = 0;
                    int hit, low;
                    BossReyburnVec3UnionV position, target, direction, old;
                    BossReyburnMat33 pitch;
                    BossReyburnVec3UnionV dir2, vertical, dir3;
                    BossReyburnMat33 yaw;
                    BossReyburnVec3UnionV dir, delta;
                    short screen[2];

                    
                    if (OV020_IS_NONZERO(OV_S32_AT(record, 52))) {
                        int cond = 1;
                        if (!BossReyburn_FxGt(BossReyburn_FxAbsVal(OV_S32_AT(record, 20)), g_BossReyburn_FireballParams[12] + g_BossReyburn_FireballParams[2])) {
                            if (!BossReyburn_FxGt(BossReyburn_FxAbsVal(OV_S32_AT(record, 12)), g_BossReyburn_FireballParams[11] + g_BossReyburn_FireballParams[2]))
                                cond = 0;
                        }
                        if (cond)
                            invalid = 1;
                    }
                    hit = (OV_S32_AT(record, 52) != 0 && ColliderPool_GetSlotState(self, OV_S32_AT(record, 0)) > 0);
                    low = BossReyburn_FxLt(OV_S32_AT(record, 16), g_BossReyburn_ZeroFx);
                    if (invalid || hit || low) {
                        char *effect;
                        ColliderPool_ReleaseSlot(self, OV_S32_AT(record, 0));
                        OV_S32_AT(record, 0) = sentinel;
                        FieldHandleTable_ReleaseEntry(self, OV_S32_AT(record, 4));
                        OV_S32_AT(record, 4) = FieldPropMgr_SpawnActor(self, 8, 0, 0);
                        effect = OV_CPTR(HandleTable_ResolveObject(self, OV_S32_AT(record, 4)));
                        if (effect) {
                            position = *(BossReyburnVec3UnionV *)(record + 12);
                            position.y = 0;
                            *(BossReyburnVec3UnionV *)(effect + 92) = position;
                        }
                        SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), (BossReyburnVec3UnionV *)(record + 12), 1);
                        StageAudio_PlayCue(25, 10, screen[0], screen[1], 4);
                        OV_S32_AT(record, 60) = 2;
                    } else {
                        int step = G9AnimSys_GetBaseDelta(self);
                        char *effect;
                        if (OV020_IS_NONZERO(OV_S32_AT(record, 52))) {
                            if (G10_ActorGetWorldPos(OV_S32_AT(record, 44), &target)) {
                                OvVu16 *pYaw = OV020_VOL_U16_PTR(OV_U16_AT(record, 36));
                                unsigned short angle;
                                unsigned short threshold;
                                unsigned short cur;
                                G10_Vec3Sub(&direction, &target, (BossReyburnVec3UnionV *)(record + 12));
                                direction.y = 0;
                                G8Vec3_NormalizeInPlace(&direction);
                                angle = FX_AcosIdx(direction.z);
                                if (direction.x < 0)
                                    angle = (unsigned short)(65536 - angle);
                                difference = (unsigned short)(angle - *pYaw);
                                positive = 1;
                                if (difference >= 32768) {
                                    difference = (unsigned short)(65536 - difference);
                                    positive = 0;
                                }
                                turn = (unsigned short)OV020_FX_MUL_ROUND(OV_U16_AT(record, 48), step);
                                threshold = (unsigned short)OV020_FX_MUL_ROUND(step, 910);
                                if (difference < threshold)
                                    turn = (unsigned short)((int)(turn * difference) / 910);
                                if (positive)
                                    *OV_PTR(unsigned short *, pYaw) = (unsigned short)(*OV_PTR(unsigned short *, pYaw) + turn);
                                else
                                    *OV_PTR(unsigned short *, pYaw) = (unsigned short)(*OV_PTR(unsigned short *, pYaw) - turn);
                            }
                            {
                                int j = OV_U16_AT(record, 36) >> 4;
                                int speed;
                                dir.x = g_BossReyburn_SinCosTable[2 * j];
                                dir.y = 0;
                                dir.z = g_BossReyburn_SinCosTable[2 * j + 1];
                                *(BossReyburnVec3UnionV *)(record + 24) = dir;
                                speed = OV_S32_AT(record, 40);
                                OV_S32_AT(record, 24) = OV020_FX_MUL_ROUND(OV_S32_AT(record, 24), speed);
                                OV_S32_AT(record, 28) = OV020_FX_MUL_ROUND(OV_S32_AT(record, 28), speed);
                                OV_S32_AT(record, 32) = OV020_FX_MUL_ROUND(OV_S32_AT(record, 32), speed);
                            }
                        }
                        if (!(g_BossReyburn_FireballInitGuard & 1)) {
                            g_BossReyburn_FireballParams[0] = 8192;
                            g_BossReyburn_FireballInitGuard |= 1;
                        }
                        if (BossReyburn_FxLe(OV_S32_AT(record, 16), g_BossReyburn_FireballParams[0])) {
                            if (OV_S32_AT(record, 0) == sentinel)
                                OV_S32_AT(record, 0) = EffectPool_AllocSlot(self, (OV_S32_AT(record, 64) == 1 ? 1 : 0) ? 3 : 2, 0, 0);
                        } else {
                            ColliderPool_ReleaseSlot(self, OV_S32_AT(record, 0));
                            OV_S32_AT(record, 0) = sentinel;
                        }
                        old = *(BossReyburnVec3UnionV *)(record + 12);
                        vec3_set(&delta, OV020_FX_MUL_ROUND(OV_S32_AT(record, 24), step), OV020_FX_MUL_ROUND(OV_S32_AT(record, 28), step), OV020_FX_MUL_ROUND(OV_S32_AT(record, 32), step));
                        OV_S32_AT(record, 12) += delta.x;
                        OV_S32_AT(record, 16) += delta.y;
                        OV_S32_AT(record, 20) += delta.z;
                        ColliderPool_SetSlotPos(self, OV_S32_AT(record, 0), (BossReyburnVec3UnionV *)(record + 12));
                        effect = OV_CPTR(HandleTable_ResolveObject(self, OV_S32_AT(record, 4)));
                        if (effect)
                            *(BossReyburnVec3UnionV *)(effect + 92) = *(BossReyburnVec3UnionV *)(record + 12);
                        if (effect) {
                            unsigned short angle;
                            int j;
                            G10_Vec3Sub(&dir2, (BossReyburnVec3UnionV *)(record + 12), &old);
                            vertical = OV020_ZERO_VEC3_UNIONV;
                            vertical.y = dir2.y;
                            dir2.y = 0;
                            vertical.z = VecFx32_LengthV5(&dir2);
                            G8Vec3_NormalizeInPlace(&vertical);
                            angle = FX_AcosIdx(vertical.z);
                            if (vertical.y > 0)
                                angle = (unsigned short)(65536 - angle);
                            j = angle >> 4;
                            FbMtx33_RotX(&pitch, g_BossReyburn_SinCosTable[2 * j], g_BossReyburn_SinCosTable[2 * j + 1]);
                            G10_Vec3Sub(&dir3, (BossReyburnVec3UnionV *)(record + 12), &old);
                            dir3.y = 0;
                            G8Vec3_NormalizeInPlace(&dir3);
                            angle = FX_AcosIdx(dir3.z);
                            if (dir3.x < 0)
                                angle = (unsigned short)(65536 - angle);
                            j = angle >> 4;
                            G10_MtxRotY33(&yaw, g_BossReyburn_SinCosTable[2 * j], g_BossReyburn_SinCosTable[2 * j + 1]);
                            FbMtx33_Concat(&pitch, &yaw, &pitch);
                            *(BossReyburnMat33 *)(effect + 112) = pitch;
                        }
                        if (BossReyburn_FxLt(OV_S32_AT(record, 68), g_BossReyburn_FireballParams[5]))
                            OV_S32_AT(record, 68) += g_BossReyburn_FireballParams[6];
                    }
                }
                break;
            case 2:
                if (!HandleTable_ResolveObject(self, OV_S32_AT(record, 4)))
                    BossReyburn_FireballSlotReset(record);
                break;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
