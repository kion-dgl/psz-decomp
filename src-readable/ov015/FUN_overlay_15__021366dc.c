// FUN_overlay_15__021366dc - readable. matched: src/ov015/FUN_overlay_15__021366dc.c
/* Free a non-null heap pointer under IRQ lock and clear the caller slot. */
#define OV_SELF_021366DC
#include "psz_ov015_b.h"

void WifiPlayB_HeapFreeSlot(void **slot) {
    unsigned int mask=OS_DisableIrqMask(1);
    if(*slot) {
        NNS_FndFreeToExpHeap(g_WifiPlayB_ExpHeap, *slot);
        OS_EnableIrqMask(mask);
        *slot=0;
    }
}
