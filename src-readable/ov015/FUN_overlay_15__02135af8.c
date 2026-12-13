// FUN_overlay_15__02135af8 - readable. matched: src/ov015/FUN_overlay_15__02135af8.c
/* Pop one OAM buffer from the slot pool and populate it with cell data. */
#define OV_SELF_02135AF8
#include "psz_ov015_b.h"

void *WifiPlayB_AllocSingleCellOam(unsigned int bank, unsigned int index) {
    void *p=WifiPlayB_AllocOamSlot(bank);
    WifiPlayB_CopyCellToOam(bank, index, p);
    return p;
}
