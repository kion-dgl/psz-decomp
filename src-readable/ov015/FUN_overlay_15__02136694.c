// FUN_overlay_15__02136694 - readable. matched: src/ov015/FUN_overlay_15__02136694.c
/* Allocate aligned memory from the WFC ExpHeap under IRQ lock, halting on OOM. */
#define OV_SELF_02136694
#include "psz_ov015_b.h"

void *WifiPlayB_HeapAlloc(unsigned int size, int alignment) {
    unsigned int mask=OS_DisableIrqMask(1);
    void *p=NNS_FndAllocFromExpHeapEx(g_WifiPlayB_ExpHeap, size, alignment);
    if(!p)OS_Terminate();
    OS_EnableIrqMask(mask);
    return p;
}
