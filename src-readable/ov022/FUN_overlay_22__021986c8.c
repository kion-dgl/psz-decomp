// FUN_overlay_22__021986c8 - readable. matched: src/ov022/FUN_overlay_22__021986c8.c
/* Release the active effect handle and reset a single 3x3 arena floor-grid slot. */
#define OV_SELF_021986C8
#include "psz_ov022.h"

int BossMech_CoreClearGridSlot(unsigned char *p, int index) {
    if (index >= 0 && index < 9) {
        unsigned char *slot = p + 92 + 24 * index;
        if (*(int *)slot) {
            BossMech_SubReleaseEffect(p, (int *)(slot + 12));
            BossMech_GridSlotInit(slot);
        }
        return 1;
    }
    return 0;
}
