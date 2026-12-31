// FUN_overlay_20__0219b574 - readable. matched: src/ov020/FUN_overlay_20__0219b574.c
/* Drive the ground plunge, impact shockwave, skid deceleration, and recovery. */
#define OV_SELF_0219B574
#include "psz_ov020.h"

void BossReyburn_SwoopDiveUpdatePlunge(void *self)
{
    enum { E0 = 0, E1 = 1 };
    BossReyburnVec3 forward, target, direction, motion, probe, flat, back, end, pos_clamp, trail, tmp0, tmp1, tmp2;
    int delta, difference;
    short screen[2];
    int absolute, amount, end_scaled, end_x, factor;
    void *manager = OV_VPTR_AT(self, 8);
    int positive;
    void *owner = OV_VPTR_AT(self, 4);
    BossReyburnVec3 *live = &OV020_VEC3_AT(owner, 0x38);
    unsigned short oldyaw = OV_U16_AT(owner, 0x44);
    unsigned short yaw, diff, step;
    int index = (oldyaw >> 4) * 2;
    void *effect;

    forward.x = g_BossReyburn_SinCosTable[index];
    forward.y = 0;
    forward.z = g_BossReyburn_SinCosTable[index + 1];
    delta = G8EnemyActor_GetSpeed(owner);

    if (((OV_S32_AT(self, 0x14) == 0 || OV_S32_AT(self, 0x14) == 1) ? 1 : 0) && G10_ActorGetWorldPos(OV_S32_AT(self, 0x20), &target)) {
        G10_Vec3Sub(&direction, &target, live);
        direction.y = g_BossReyburn_ZeroFx;
        G8Vec3_NormalizeInPlace(&direction);
        yaw = FX_AcosIdx(direction.z);
        if OV020_ENUM_RAW(direction.x < g_BossReyburn_ZeroFx)
            yaw = (unsigned short)(0x10000 - yaw);
        positive = 1;
        diff = (unsigned short)(yaw - oldyaw);
        if (diff >= 0x8000) {
            diff = (unsigned short)(0x10000 - diff);
            positive = 0;
        }
        step = (unsigned short)(((long long)delta * 0x1c7 + 2048) >> 12);
        if (diff <= 4096)
            step = (unsigned short)((step * diff) / 4096);
        if (diff >= step) {
            if (positive)
                yaw = (unsigned short)(oldyaw + step);
            else
                yaw = (unsigned short)(oldyaw - step);
        }
        OV_U16_AT(owner, 0x44) = yaw;
    }

    if OV020_ENUM_RAW(OV_S32_AT(self, 0x1c) != OV_S32_AT(self, 0x18)) {
        difference = OV_S32_AT(self, 0x1c) - OV_S32_AT(self, 0x18);
        Fx32_AbsToDst(&absolute, &difference);
        if OV020_ENUM_RAW(absolute <= g_BossReyburn_DiveParams[9])
            OV_S32_AT(self, 0x18) = OV_S32_AT(self, 0x1c);
        else if OV020_ENUM_RAW(difference >= g_BossReyburn_ZeroFx)
            OV_S32_AT(self, 0x18) += g_BossReyburn_DiveParams[9];
        else
            OV_S32_AT(self, 0x18) -= g_BossReyburn_DiveParams[9];
    }

    motion = forward;
    Fx32_MulToDst(&amount, &OV_S32_AT(self, 0x18), &delta);
    G8Vec3_ScaleFixed(&motion, amount);
    BossReyburn_FlightSetVelocity(owner, &motion);
    probe = forward;

    if (OV_S32_AT(self, 0x14) == 0) {
        G8Vec3_ScaleFixed(&probe, g_BossReyburn_DiveParams[8]);
        G10_Vec3Add(&tmp0, &probe, live);
        probe = tmp0;
        if OV020_ENUM_RAW(G10_FloorCheckValid(&probe, 256) == 0) {
            OV020_VEC3_AT(self, 0x2c) = *live;
            OV_S32_AT(self, 0x30) = 0;
            OV_S32_AT(self, 0x14) = 1;
        }
    } else if (OV_S32_AT(self, 0x14) == 1) {
        G8Vec3_ScaleFixed(&probe, g_BossReyburn_DiveParams[7]);
        G10_Vec3Add(&tmp1, &probe, live);
        probe = tmp1;
        if OV020_ENUM_RAW(G10_FloorCheckValid(&probe, 256) == 0) {
            OV_S32_AT(owner, 0xec) &= ~0x10;
            BossReyburn_SetAirborneFlag(owner, 0);
            StageEvent_StartTrack(owner, 0, 21, 4096, 10);
            OV_S32_AT(self, 0x1c) = g_BossReyburn_ZeroFx;
            OV_S32_AT(self, 0x14) = 2;
        }
    } else if (OV_S32_AT(self, 0x14) == 2) {
        if OV020_ENUM_RAW(OV_S32_AT(self, 0x18) == g_BossReyburn_ZeroFx) {
            flat = *live;
            flat.y = 0;
            G10_Vec3Sub(&back, &OV020_VEC3_AT(self, 0x2c), &flat);
            G8Vec3_NormalizeInPlace(&back);
            yaw = FX_AcosIdx(back.z);
            if (back.x < 0)
                yaw = (unsigned short)(0x10000 - yaw);
            if (!(g_BossReyburn_DiveInitGuards[0] & 1)) {
                g_BossReyburn_DiveParams[3] = 0x5000;
                g_BossReyburn_DiveInitGuards[0] |= 1;
            }
            G8Vec3_ScaleFixed(&back, g_BossReyburn_DiveParams[3]);
            G10_Vec3Add(&end, &flat, &back);
            factor = 0xccd;
            end_x = end.x;
            Fx32_MulToDst(&end_scaled, &end_x, &factor);
            end.x = end_scaled;
            BossReyburn_ShockwaveCtrlTrigger(owner, &end, yaw);
            ColliderPool_ReleaseSlot(owner, OV_S32_AT(self, 0x38));
            OV_S32_AT(self, 0x38) = g_BossReyburn_InvalidHandleB;
            BossReyburn_FlightResetState(owner);
            StageStateMachine_QueueDefault(manager);
        }
    } else if (OV_S32_AT(self, 0x14) == 3 && StageEvent_IsTrackEmpty(owner, 0))
        StageStateMachine_QueueDefault(manager);

    pos_clamp = OV020_VEC3_AT(owner, 0x38);
    if (pos_clamp.y < 0) {
        pos_clamp.y = 0;
        OV020_VEC3_AT(owner, 0x38) = pos_clamp;
    }

    if (OV_S32_AT(self, 0x14) == 1) {
        OV_S32_AT(self, 0x3c) -= 4096;
        if OV020_ENUM_RAW(OV_S32_AT(self, 0x3c) <= g_BossReyburn_ZeroFx) {
            OV_S32_AT(self, 0x3c) = g_BossReyburn_DiveParams[6];
            effect = HandleTable_ResolveObject(owner, FieldPropMgr_SpawnActor(owner, 12, 0, 0));
            if (effect) {
                index = (OV_U16_AT(owner, 0x44) >> 4) * 2;
                trail.x = g_BossReyburn_SinCosTable[index];
                trail.y = 0;
                trail.z = g_BossReyburn_SinCosTable[index + 1];
                G8Vec3_ScaleFixed(&trail, 0xa000);
                G10_Vec3Add(&tmp2, &OV020_VEC3_AT(owner, 0x38), &trail);
                OV020_VEC3_AT(effect, 0x5c) = tmp2;
                if (!(g_BossReyburn_DiveInitGuards[3] & 1)) {
                    g_BossReyburn_DiveParams[18] = 8192;
                    g_BossReyburn_DiveParams[19] = 8192;
                    g_BossReyburn_DiveParams[20] = 8192;
                    g_BossReyburn_DiveInitGuards[3] |= 1;
                }
                OV020_VEC3_AT(effect, 0x50) = g_BossReyburn_DiveImpactScaleVec;
            }
        }
    }

    if (OV_U32_AT(self, 0x14) <= 1) {
        SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), live, 1);
        AudioMgr_PlayStreamSlot(25, 5, screen[0], screen[1], 4);
    }
}
