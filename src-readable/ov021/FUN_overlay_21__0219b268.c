// FUN_overlay_21__0219b268 - readable. matched: src/ov021/FUN_overlay_21__0219b268.c
/* Compute the relative target yaw angle from the tentacle base to its target. */
#define OV_SELF_0219B268
#include "psz_ov021.h"

int BossOctoDiablo_TentacleCalcTargetYaw(unsigned char *p, unsigned short *out) {
    BossOctoVec3 origin;
    BossOctoVec3 target;
    BossOctoVec3 delta;
    unsigned short diff; int side; int mode;
    origin = OV021_VEC_AT(OV_PTR_AT(unsigned char *, p, 4), 0xfc);
    target = g_BossOctoDiablo_ZeroVec;
    if (ActorQuery_GetWorldPos(OV_S32_AT(p, 0x7c), &target)) {
        G10_Vec3Sub(&delta, &target, &origin);
        if (delta.x || delta.y || delta.z)
            StageVec3_NormalizeHw(&delta, &delta);
        *out = AT1_FX_Atan2Idx(delta.x, delta.z);
        diff = (unsigned short)((unsigned short)(OV_U16_AT(OV_PTR_AT(unsigned char *, p, 4), 0x108) + OV_U16_AT(p, 0x4e)) - *out); side = 0;
        if (diff >= 0x8000) {
            diff = (unsigned short)(0x10000 - diff);
            side = 1;
        }
        mode = OV_S32_AT(p, 0x20);
        if ((mode == 1 && side) || (mode == 2 && side == 0)) {
            return 0;
        }
        if (diff < (OV_U16_AT(p, 0x54) >> 1)) {
            return 1;
        }
    }
    return 0;
}
