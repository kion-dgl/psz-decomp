// FUN_overlay_22__021a0890 - readable. matched: src/ov022/FUN_overlay_22__021a0890.c
/* Start the Humilias defeat sequence by ejecting Chaos and Mobius from Core. */
#define OV_SELF_021A0890
#include "psz_ov022.h"

void BossMech_DefeatHumiliasEnter(int *self, void *unused, int *controller) {
    int *source = (int *)controller[12];
    unsigned short angle = (OV_PTR(unsigned short *, source))[21];
    BossMechVec3 position = *(BossMechVec3 *)(source + 4);
    int *target;
    self[3] = 0;
    target = (int *)controller[14];
    (OV_PTR(unsigned short *, target))[21] = angle;
    target = (int *)controller[14];
    *(BossMechVec3 *)(target + 4) = position;
    switch (*OV_PTR(signed char *, controller[15])) {
    case 1:
        BossMech_ChaosSetState(OV_VPTR(controller[14]), 16, 0);
        break;
    case 0:
    default:
        BossMech_ChaosSetState(OV_VPTR(controller[14]), 15, 0);
        break;
    }
    target = (int *)controller[13];
    (OV_PTR(unsigned short *, target))[21] = angle;
    target = (int *)controller[13];
    *(BossMechVec3 *)(target + 4) = position;
    BossMech_MobiusSetState(OV_VPTR(controller[13]), 13, 0);
    BossMech_CoreSetState(OV_VPTR(controller[12]), 1, 0);
}
