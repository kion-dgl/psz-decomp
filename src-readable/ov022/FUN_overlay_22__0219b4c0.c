// FUN_overlay_22__0219b4c0 - readable. matched: src/ov022/FUN_overlay_22__0219b4c0.c
/* Spawn, update, or release Mobius's paired wing thruster effects. */
#define OV_SELF_0219B4C0
#include "psz_ov022.h"

void BossMech_MobiusSetBoosterFx(int *self, int enabled) {
    if (enabled == 1) {
        BossMechVec3 position = *(BossMechVec3 *)(self + 4);
        int f = g_BossMech_MobiusInitFlags[14];
        if (!(f & 1)) {
            g_BossMech_MobiusStaticData[12] = 0;
            g_BossMech_MobiusStaticData[13] = 2048;
            g_BossMech_MobiusStaticData[14] = -2048;
            g_BossMech_MobiusInitFlags[14] = f | 1;
        }
        BossMech_SubGetJointOffsetPos(self, 12, &position, g_BossMech_MobiusBoosterOffset);
        if (self[25] == g_InvalidPropHandle) {
            self[25] = BossMech_SubSpawnEffect(self, 15, 1, &position);
            BossMech_SubSetEffectBit(self, self[25], 16, 1);
        } else
            BossMech_SubSetEffectPos(self, self[25], &position);
    } else
        BossMech_SubReleaseEffect(self, self + 25);
}
