// FUN_overlay_22__0219cff8 - readable. matched: src/ov022/FUN_overlay_22__0219cff8.c
/* Spawn, update, or release Chaos's paired thruster effects. */
#define OV_SELF_0219CFF8
#include "psz_ov022.h"

void BossMech_ChaosSetBoosterFx(int *self, int enabled) {
    if (enabled == 1) {
        BossMechVec3 position = *(BossMechVec3 *)(self + 4);
        int f = g_BossMech_ChaosInitFlags[3];
        if (!(f & 1)) {
            g_BossMech_ChaosStaticData[2] = 0;
            g_BossMech_ChaosStaticData[3] = 3072;
            g_BossMech_ChaosStaticData[4] = -2048;
            g_BossMech_ChaosInitFlags[3] = f | 1;
        }
        BossMech_SubGetJointOffsetPos(self, 0, &position, g_BossMech_ChaosBoosterOffset);
        if (self[52] == g_InvalidPropHandle) {
            self[52] = BossMech_SubSpawnEffect(self, 15, 1, &position);
            BossMech_SubSetEffectBit(self, self[52], 16, 1);
        } else
            BossMech_SubSetEffectPos(self, self[52], &position);
    } else
        BossMech_SubReleaseEffect(self, self + 52);
}
