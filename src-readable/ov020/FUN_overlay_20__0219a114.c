// FUN_overlay_20__0219a114 - readable. matched: src/ov020/FUN_overlay_20__0219a114.c
/* Accumulate front/rear damage counters on hit and broadcast stagger/phase events. */
#define OV_SELF_0219A114
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_AiOnDamage(char *self, short *dmg, signed char *atk) {
    char *owner = *OV_PTR(char **, (self + 4));

    if (atk[9] == 1) {
        if (*OV_PTR(int *, (self + 148)) > 0) {
            *OV_PTR(int *, (self + 148)) += dmg[0];
            if (*OV_PTR(int *, (self + 148)) <= 0)
                BossReyburn_SendHitSyncPacket(owner);
        }
        *OV_PTR(int *, (self + 164)) -= dmg[0];
    }

    if (*OV_PTR(int *, (self + 152)) > 0)
        *OV_PTR(int *, (self + 152)) += dmg[0];

    *OV_PTR(int *, (self + 160)) -= dmg[0];
    *OV_PTR(int *, (self + 156)) -= dmg[0];

    if (*OV_PTR(int *, atk) != *OV_PTR(int *, (owner + 12))) {
        BossReyburnVec3Ctor target_pos;
        if (G10_ActorGetWorldPos(*OV_PTR(int *, atk), &target_pos)) {
            BossReyburnVec3Ctor *owner_pos = (BossReyburnVec3Ctor *)(owner + 56);
            unsigned short owner_ang = *OV_PTR(unsigned short *, (owner + 68));
            BossReyburnVec3Ctor diff(target_pos.x - owner_pos->x, target_pos.y - owner_pos->y, target_pos.z - owner_pos->z);
            unsigned short ang;
            unsigned short delta;

            G8Vec3_NormalizeInPlace(&diff);
            ang = FX_AcosIdx(diff.z);
            if (diff.x < 0)
                ang = (unsigned short)(0x10000 - ang);
            delta = (unsigned short)(ang - owner_ang);
            if (delta >= 0x8000)
                delta = (unsigned short)(0x10000 - delta);
            if (delta >= 0x2aaa) {
                *OV_PTR(int *, (self + 168)) -= dmg[0];
                *OV_PTR(int *, (self + 172)) += 1;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
