// FUN_overlay_22__02197fd0 - readable. matched: src/ov022/FUN_overlay_22__02197fd0.c
/* Reset a 3x3 arena floor-grid slot timer, mode, and effect handle to idle. */
#define OV_SELF_02197FD0
#include "psz_ov022.h"

void *BossMech_GridSlotInit(unsigned int *p) {
    const BossMechHandleSlot *d = OV_PTR(const BossMechHandleSlot *, &g_InvalidPropHandle);
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    *(BossMechHandleSlot *)(p + 3) = *d;
    p[4] = 0;
    return p;
}
