// FUN_overlay_22__0219ee10 - readable. matched: src/ov022/FUN_overlay_22__0219ee10.c
/* Enter the split phase, initializing Chaos, Mobius, and Core by boss species. */
#define OV_SELF_0219EE10
#include "psz_ov022.h"

void BossMech_PhaseSplitEnter(int *self) {
    int *state = (int *)self[2];
    int *owner = (int *)self[1];
    if (state && owner) {
        switch (**OV_PTR(signed char **, owner[5])) {
        case 63:
            BossMech_ChaosSetState(OV_VPTR(state[14]), 3, 0);
            BossMech_MobiusSetState(OV_VPTR(state[13]), 3, 0);
            BossMech_CoreSetState(OV_VPTR(state[12]), 1, 0);
            break;
        case 65: {
            int *source = (int *)state[12];
            unsigned short angle = *OV_PTR(unsigned short *, (OV_OFF_PTR(source, 0x2a)));
            BossMechVec3 position = *(BossMechVec3 *)(source + 4);
            *OV_PTR(unsigned short *, (state[14] + 42)) = angle;
            *(BossMechVec3 *)(state[14] + 16) = position;
            BossMech_ChaosSetState(OV_VPTR(state[14]), 4, 0);
            *OV_PTR(unsigned short *, (state[13] + 42)) = angle;
            *(BossMechVec3 *)(state[13] + 16) = position;
            BossMech_MobiusSetState(OV_VPTR(state[13]), 4, 0);
            BossMech_CoreSetState(OV_VPTR(state[12]), 1, 0);
            break;
        }
        }
    }
}
