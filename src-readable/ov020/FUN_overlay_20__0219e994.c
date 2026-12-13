// FUN_overlay_20__0219e994 - readable. matched: src/ov020/FUN_overlay_20__0219e994.c
/* Integrate the parabolic leap-slam jump arc and finish on landing. */
#define OV_SELF_0219E994
#include "psz_ov020.h"

void BossReyburn_LeapSlamUpdate(void *self)
{
    void *actor = OV_VPTR_AT(self, 4);
    BossReyburnVec3 offset, position;
    int horizontal, vertical;
    int scaled_time, delta;

    switch (OV_S32_AT(self, 0xc)) {
    case 0:
        if (OV020_IS_NONZERO(OV020_BIT1_SET(actor))) {
            OV_S32_AT(actor, 0xec) |= 0x20;
            OV_S32_AT(self, 0xc) = 1;
        }
        break;
    case 1:
        OV_U16_AT(self, 0x30) += (unsigned short)(0x8000 / OV_S32_AT(self, 0x34));
        horizontal = -(g_BossReyburn_SinCosTable[((int)OV_U16_AT(self, 0x30) >> 4) * 2 + 1] - 0x1000) / 2;
        vertical = g_BossReyburn_SinCosTable[((int)OV_U16_AT(self, 0x30) >> 4) * 2];
        Fx32_MulInPlace(&horizontal, &OV_S32_AT(self, 0x3c));
        Fx32_MulInPlace(&vertical, &OV_S32_AT(self, 0x38));
        offset = OV020_VEC3_AT(self, 0x1c);
        offset.x = (int)(((long long)offset.x * horizontal + 2048) >> 12);
        offset.y = (int)(((long long)offset.y * horizontal + 2048) >> 12);
        offset.z = (int)(((long long)offset.z * horizontal + 2048) >> 12);
        offset.y = vertical;
        vec3_set(&position, OV_S32_AT(self, 0x10) + offset.x, OV_S32_AT(self, 0x14) + offset.y, OV_S32_AT(self, 0x18) + offset.z);
        if (position.y < 0) position.y = 0;
        OV020_VEC3_AT(actor, 0x38) = position;
        {
            unsigned short yaw = OV_U16_AT(actor, 0x44);
            if (OV_S32_AT(self, 0x2c)) yaw += OV_U16_AT(self, 0x28);
            else yaw -= OV_U16_AT(self, 0x28);
            OV_U16_AT(actor, 0x44) = yaw;
        }
        delta = G8EnemyActor_GetSpeed(actor);
        scaled_time = (int)(((long long)OV_S32_AT(self, 0x34) * delta + 2048) >> 12);
        if (OV_S32_AT(self, 0x40) == 0 && OV_U16_AT(self, 0x30) >= 0x8000 - (0x8000 / scaled_time) * 43) {
            StageEvent_StartTrack(actor, 0, 8, 0x1000, 10);
            OV_S32_AT(self, 0x40) = 1;
        }
        if (OV_U16_AT(self, 0x30) >= 0x8000) {
            OV_S32_AT(actor, 0xec) &= ~0x20;
            OV_S32_AT(self, 0xc) = 2;
        }
        break;
    case 2:
        if (StageEvent_IsTrackEmpty(actor, 0)) StageStateMachine_QueueDefault(OV_VPTR_AT(self, 8));
        break;
    }
}
