// FUN_overlay_22__0219e9c4 - readable. matched: src/ov022/FUN_overlay_22__0219e9c4.c
/* Run Chaos's defeat descent sequence, playing explosion effects on impact. */
#define OV_SELF_0219E9C4
#include "psz_ov022.h"

void BossMech_ChaosStateDefeatUpdate(int *self)
{
    BossMechDefeatFrame f;
    if (self[18] < 60) {
        int angle = (OV_PTR(unsigned short *, self))[22] - 273;
        if (angle < 0) angle = 0;
        (OV_PTR(unsigned short *, self))[22] = angle;
        self[5] -= 341;
        BossMech_SubSetTransform(self, self + 4, (OV_PTR(unsigned short *, self))[20], (OV_PTR(unsigned short *, self))[21], (OV_PTR(unsigned short *, self))[22]);
    } else if (self[18] == 60)
        BossMech_SubSetVisible(self, 0);
    f.position = *(BossMechVec3 *)(self + 4);
    *OV_PTR(unsigned short *, &f.angle) = 0;
    BossMech_SubGetJointPosYaw(self, 0, &f.position, &f.angle);
    if (self[18] == 60) {
        int handle = BossMech_SubSpawnEffect(self, 20, 0, &f.position);
        BossMech_SubSetEffectBit(self, handle, 16, 1);
        BossMech_PlaySpatialCue(self, 3, 3, &f.position);
    }
    if (self[18] < 60 && self[18] % 15 == 0) {
        int handle = BossMech_SubSpawnEffect(self, 19, 0, &f.position);
        BossMech_SubSetEffectBit(self, handle, 16, 1);
    }
}
