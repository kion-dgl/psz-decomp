// FUN_overlay_22__0219dd74 - readable. matched: src/ov022/FUN_overlay_22__0219dd74.c
/* Drive Chaos's curved dash-sweep attack, camera shake, and ground hazard rings. */
#define OV_SELF_0219DD74
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ChaosStateSweepUpdate(BossMechChaosSweepObj *self) {
    int tx = self->target_x << 12;
    int tz = self->target_z << 12;
    int sx = self->saved_pos.x;
    int sz = self->saved_pos.z;

    if (self->timer <= 14) {
        unsigned short yaw = AT1_FX_Atan2Idx(tx - self->pos.x, tz - self->pos.z);
        if (self->timer == 14)
            self->ry = yaw;
        else
            self->ry = BossMech_AngleLerpFx(self->ry, yaw, 2048);
        BossMech_SubPlaySfxSelf(self, 3);
    } else if (self->timer >= 15 && self->timer <= 59) {
        int t = self->timer - 15; int factor = AT1_FX_Div(BOSSMECH_TO_FX(t), 45 << 12);
        BossMechCppVec3 end; end.x = sx; end.y = 0; end.z = sz;
        self->pos = G10_Vec3Add(VecFx32_Scale(factor, G10_Vec3Sub(end, self->saved_pos)), self->saved_pos);
        self->rx += (unsigned short)(BossMech_AngleDelta(self->rx, 0x3800) / 2);
        self->rz = 0;
        BossMech_SubPlaySfxSelf(self, 3);
    } else if (self->timer >= 60 && self->timer <= 104) {
        int t = self->timer - 60; int factor = AT1_FX_Div(BOSSMECH_TO_FX(t), 45 << 12);
        BossMechCppVec3 start; start.x = sx; start.y = 0; start.z = sz;
        BossMechCppVec3 end; end.x = sx; end.y = -40960; end.z = sz;
        self->pos = G10_Vec3Add(VecFx32_Scale(factor, G10_Vec3Sub(end, start)), start);
        self->rx = 0x3800;
        self->rz = 0;
        BossMech_SubPlaySfxSelf(self, 3);
    } else if (self->timer >= 105 && self->timer <= 194) {
        int t = self->timer - 105; int factor = AT1_FX_Div(BOSSMECH_TO_FX(t), 90 << 12);
        BossMechCppVec3 start; start.x = sx; start.y = -40960; start.z = sz;
        BossMechCppVec3 end; end.x = tx; end.y = -40960; end.z = tz;
        self->pos = G10_Vec3Add(VecFx32_Scale(factor, G10_Vec3Sub(end, start)), start);
        self->rx = 0;
        BossMech_SubPlaySfxSelf(self, 3);
    } else if (self->timer >= 195 && self->timer <= 254) {
        int t = self->timer - 195; int factor = AT1_FX_Div(BOSSMECH_TO_FX(t), 60 << 12);
        BossMechCppVec3 start; start.x = tx; start.y = -40960; start.z = tz;
        BossMechCppVec3 end; end.x = tx; end.y = 0; end.z = tz;
        self->pos = G10_Vec3Add(VecFx32_Scale(factor, G10_Vec3Sub(end, start)), start);
        self->rx = 0xc800;
        self->rz = 0;
        BossMech_SubPlaySfxSelf(self, 3);
    } else if (self->timer >= 255 && self->timer <= 299) {
        int t = self->timer - 255; int factor = AT1_FX_Div(BOSSMECH_TO_FX(t), 45 << 12);
        BossMechCppVec3 start; start.x = tx; start.y = 0; start.z = tz;
        BossMechCppVec3 end; end.x = tx; end.y = 8192; end.z = tz;
        self->pos = G10_Vec3Add(VecFx32_Scale(factor, G10_Vec3Sub(end, start)), start);
        self->rx += (unsigned short)(BossMech_AngleDelta(self->rx, 0) / 2);
        self->rz = 0;
        if (self->timer == 255)
            BossMech_SubPlaySfxSelf(self, 4);
    }

    BossMech_SubSetTransform(self, &self->pos, self->rx, self->ry, self->rz);

    if (BossMech_IsLocalPlayerDown() == 1)
        self->vis = 1;
    else if (self->timer >= 15 && self->timer <= 59)
        self->vis = OV_BOOL_TEST(self->timer & 1);
    else if (self->timer >= 60 && self->timer <= 254)
        self->vis = 0;
    else
        self->vis = 1;

    if (self->timer == 255)
        BossMech_SubAllocCollider(self, 0, 0);
    else if (self->timer == 299)
        BossMech_SubReleaseCollider(self);

    if (BossMech_SubHasCollider(self) == 1)
        BossMech_SubSetColliderXZ(self, self->pos.x, self->pos.z);

    if (self->timer == 15 || self->timer == 210) {
        int first = 0, second = 0;
        switch (self->timer) {
        case 15:
            first = 12288;
            second = 15360;
            break;
        case 210:
            first = -4096;
            second = -4096;
            break;
        }
        BossMechCppVec3 position;
        position.x = self->pos.x + (int)(((long long)first * g_SinCosTable[((int)self->ry >> 4) * 2] + 2048) >> 12);
        position.y = 0;
        position.z = self->pos.z + (int)(((long long)first * g_SinCosTable[((int)self->ry >> 4) * 2 + 1] + 2048) >> 12);
        BossMech_SubReleaseEffect(self, &self->fx_id);
        self->fx_pos = position;
        self->fx_id = BossMech_SubSpawnEffect(self, 8, 1, &position);
        int variant = 0;
        if (self->timer == 15)
            variant = 0;
        else if (self->timer == 210)
            variant = 1;
        BossMechCppVec3 impact;
        impact.x = self->pos.x + (int)(((long long)second * g_SinCosTable[((int)self->ry >> 4) * 2] + 2048) >> 12);
        impact.y = 0;
        impact.z = self->pos.z + (int)(((long long)second * g_SinCosTable[((int)self->ry >> 4) * 2 + 1] + 2048) >> 12);
        BossMech_ChaosSpawnRingSlot(self, variant, &impact, 150);
        if (g_StageCameraMgr) {
            if (g_StageCameraMgr->obj)
                g_StageCameraMgr->obj->shake(8192, 30);
        }
    }

    if (self->timer == 90 || self->timer == 255) {
        if (self->timer == 255)
            BossMech_SubSpawnEffect(self, 9, 0, &self->fx_pos);
        BossMech_SubReleaseEffect(self, &self->fx_id);
    }

    if (self->timer >= 299)
        BossMech_ChaosSetState(self, 10, 0);
}

#ifdef __cplusplus
}
#endif
