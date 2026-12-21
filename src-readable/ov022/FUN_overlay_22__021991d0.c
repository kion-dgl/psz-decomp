// FUN_overlay_22__021991d0 - readable. matched: src/ov022/FUN_overlay_22__021991d0.c
/* Rotate toward the target player during turn state and transition into movement. */
#define OV_SELF_021991D0
#include "psz_ov022.h"

void BossMech_CoreStateTurnUpdate(int *self) {
    switch (BossMech_SubGetAnimId(self)) {
    case 17:
        if (BossMech_SubIsAnimEnding(self)) BossMech_SubPlayAnim(self, 18);
        break;
    case 18:
        (OV_PTR(unsigned short *, self))[21] = BossMech_CoreStepYawToPlayer(self, (OV_PTR(signed char *, self))[0x14d]);
        BossMech_SubSetTransform(self, self + 4, (OV_PTR(unsigned short *, self))[20], (OV_PTR(unsigned short *, self))[21], (OV_PTR(unsigned short *, self))[22]);
        BossMech_SubPlaySfxSelf(self, 11);
        BossMech_CoreSpawnStepRipple(self, 0xb33);
        break;
    }
    BossMech_CoreDecideFromTurn(self);
}
