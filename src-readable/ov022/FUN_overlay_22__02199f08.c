// FUN_overlay_22__02199f08 - readable. matched: src/ov022/FUN_overlay_22__02199f08.c
/* Advance the split-separation sequence and signal the controller to spawn twin units. */
#define OV_SELF_02199F08
#include "psz_ov022.h"

void BossMech_CoreStateSplitUpdate(int *self) {
    int delay = 30 * (OV_PTR(signed char *, ((int *)self[2])[15]))[1];
    switch (BossMech_SubGetAnimId(self)) {
    case 39:
        if (BossMech_SubIsAnimEnding(self)) {
            BossMech_SubPlayCueSelf(self, 20);
            BossMech_SubSetHitFlags(self, 1);
            BossMech_SubPlayAnim(self, 40);
        }
        break;
    case 40:
        if (self[18] >= delay) {
            BossMech_CoreSetPartHitMask(self, 1, 1);
            BossMech_SubPlayAnim(self, 41);
        }
        break;
    case 41:
        break;
    default:
        BossMech_CoreSetState(self, 3, 0);
        break;
    }
}
